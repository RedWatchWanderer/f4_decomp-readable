// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1410a6580
namespace ns_CombatThreat_GetThreatHeading {
extern "C" float sinf_2(float x);
extern "C" float cosf_2(float x);
extern "C" void NiPoint3_Unitize(void* self);
extern "C" float NiPoint3_ZERO_2;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Cls {
    uint8_t unk00[0x2c];
    float unk2c;
    uint8_t unk30[8];
    float unk38;
    uint8_t unk3c[0x20];
    float unk5c;
    float unk60;
};

extern "C" void CombatThreat_GetThreatHeading(Cls* self, float* out)
{
    out[0] = NiPoint3_ZERO_2;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
    if (0.0f < self->unk38) {
        float angle = self->unk2c;
        out[0] = sinf_2(angle);
        out[1] = cosf_2(angle);
        return;
    }
    out[0] = self->unk5c;
    out[1] = self->unk60;
    out[2] = 0.0f;
    NiPoint3_Unitize(out);
}
}   // namespace ns_CombatThreat_GetThreatHeading

// @f4 0x1410a7580
namespace ns_CombatThreat_CheckValid {
extern float AITimer_fTimer;

struct Inner
{
    uint8_t unknown000[0x44];
    uint8_t unknown044;
};

struct Object
{
    uint8_t unknown000[0xb8];
    Inner* unknown0b8;
};

struct Target
{
    uint8_t unknown000[0x4c];
    float unknown04c;
};

bool CombatThreat_CheckValid(Target* target, Object* object)
{
    if (object != nullptr)
    {
        Inner* inner = object->unknown0b8;
        if (inner != nullptr && inner->unknown044 == 8)
        {
            if (AITimer_fTimer < target->unknown04c)
                return true;
        }
    }
    return false;
}
}   // namespace ns_CombatThreat_CheckValid

// @f4 0x1410a75d0
namespace ns_CombatThreat_CheckDetection {
float GetAngleDelta_float_float(float a, float b);
float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const* v);

extern float fCombatThreatViewCone_uValue_str;
extern float DEG_1_CombatThreatMap;
extern float real_3f000000;

class CombatThreat
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const;

    char pad10[0x10];
    NiPoint3 ThreatLocation;
};

// src: PC_PDB_2019 0x1410a75d0
bool CombatThreat::CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const
{
    NiPoint3 vec;
    vec.x = ThreatLocation.x - arActorLocation.x;
    vec.y = ThreatLocation.y - arActorLocation.y;
    vec.z = ThreatLocation.z - arActorLocation.z;

    float angle;
    if (vec.x != 0.0f || vec.y != 0.0f)
        angle = NiPoint3_GetUnclampedZAngleFromVector(&vec);
    else
        angle = afActorHeading;

    float delta = GetAngleDelta_float_float(afActorHeading, angle);
    float limit = DEG_1_CombatThreatMap * fCombatThreatViewCone_uValue_str * real_3f000000;
    return limit > (delta >= 0.0f ? delta : -delta);
}
}   // namespace ns_CombatThreat_CheckDetection

// @f4 0x1410a7a20
namespace ns_CombatThreatMelee_CheckValid {
// The float threshold.  src: reasoned name
extern "C" float AITimer_fTimer;

// Runs the final test on the object.  src: reasoned name
extern "C" bool Actor_IsStartingMeleeAttack(void* aObject);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x4c];
    float m_f4c;  // 0x4c
};

// The sub-record.  src: reasoned name
struct Sub
{
    char pad000[0x44];
    unsigned char m_b44;  // 0x44
};

// The candidate object.  src: reasoned name
struct Obj
{
    char pad000[0x1a];
    unsigned char m_b1a;  // 0x1a
    char pad01b[0x9d];
    void* m_pB8;          // 0xb8
};

// Reports whether the object qualifies.
// src: reasoned name
bool CombatThreatMelee_CheckValid(Self* self, Obj* a2)
{
    if (a2 != NULL)
    {
        Sub* sub = (Sub*)a2->m_pB8;
        if (sub != NULL)
        {
            if (sub->m_b44 == 8)
            {
                if (AITimer_fTimer < self->m_f4c)
                    return Actor_IsStartingMeleeAttack(a2->m_b1a == 0x41 ? a2 : NULL);
            }
        }
    }
    return false;
}
}   // namespace ns_CombatThreatMelee_CheckValid

// @f4 0x1410aae30
namespace ns_FindFirstGreaterEqualSorted_CombatThreatMap_2 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

// Only the field this function reads; its offset is real, the other members are unknown.
class CombatThreat {
public:
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    float fThreatValue;   // name inferred: the value threats are sorted by
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct SortThreatFunctor {
    int operator()(const NiPointer<CombatThreat>& akLeft, const NiPointer<CombatThreat>& akRight) const {
        return akLeft.m_pObject->fThreatValue > akRight.m_pObject->fThreatValue ? -1 : 1;
    }
};

// src: PC_PDB_2019 0x1410aae30
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatThreat>, SortThreatFunctor, BSScrapArrayAllocator,
    NiPointer<CombatThreat> >(const BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>&,
    const NiPointer<CombatThreat>&, const SortThreatFunctor&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_CombatThreatMap_2
