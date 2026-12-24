// Functions of shared/ai/BGSAIWorldLocationPointRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007d40
namespace ns_BGSAIWorldLocationPointRadius_ctor {
// src: PC_PDB_2019 0x140007d40 (class layout from the same build)
class TESObjectCELL;
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_INFINITY_POINT3;

class BGSAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>
{
public:
    BGSAIWorldLocationPointRadius();

    NiPoint3 Point;                // 08
    TESObjectCELL* pParentCell;    // 18
    TESWorldSpace* pWorldSpace;    // 20
    float fRadius;                 // 28
    float fOrientation;            // 2C
    bool bShouldOrient;            // 30
    bool bPreferSoftPathing;       // 31
};

BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius()
    : Point(NiPoint3_INFINITY_POINT3), pParentCell(0), pWorldSpace(0), fRadius(0.0f), fOrientation(0.0f), bShouldOrient(false),
      bPreferSoftPathing(true)
{
}
}   // namespace ns_BGSAIWorldLocationPointRadius_ctor

// @f4 0x140007d90
namespace ns_BGSAIWorldLocationPointRadius_Clone {
struct BGSAIWorldLocationPointRadius;

struct BGSAIWorldLocationPointRadius
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pParentCell; // +0x18
    void* pWorldSpace; // +0x20
    float fRadius; // +0x28
};

extern __declspec(thread) int etMemContextS_2;
void BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float(void*, void*, void*, float);

void BGSAIWorldLocationPointRadius_Clone(BGSAIWorldLocationPointRadius* apThis)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x70;
    BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float(&apThis->m8, apThis->pParentCell, apThis->pWorldSpace, apThis->fRadius);
    etMemContextS_2 = value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Clone

// @f4 0x140007e00
namespace ns_BGSAIWorldLocationPointRadius_GetRefDistanceSqFrom {
class IAIWorldLocation;
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR {
public:
    char precedingFields[0xc0];
    struct OBJ_REFR {
        __declspec(align(16)) NiPoint3 angle;
        __declspec(align(16)) NiPoint3 location;
    } data;
};

class BGSAIWorldLocationPointRadius {
public:
    virtual ~BGSAIWorldLocationPointRadius();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const;

    NiPoint3 Point;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
    float fRadius, fOrientation;
    bool bShouldOrient, bPreferSoftPathing;
};

// src: PC_PDB_2019 0x140007e00
float BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const {
    float distance = FLT_MAX;
    if (IsInSameWorld(apThatRef)) {
        const NiPoint3& location = apThatRef->data.location;
        NiPoint3 delta = Point;
        delta.x -= location.x;
        delta.y -= location.y;
        delta.z -= location.z;
        distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    }
    return distance;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetRefDistanceSqFrom

// @f4 0x140007e80
namespace ns_BGSAIWorldLocationPointRadius_IsRefAt {
// BGSAIWorldLocationPointRadius_IsRefAt: BGSAIWorldLocationPointRadius, virtual function slot 5 (point within radius test).

struct Actor
{
    char pad[0xd0];
    float x;
    float y;
    float z;
};

class BGSAIWorldLocationPointRadius_140007e80
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual bool IsValid();
    virtual void V4();
    bool BGSAIWorldLocationPointRadius_IsRefAt(Actor* ref);

    float x;
    float y;
    float z;
    char pad[0x14];
    float radius;
};

bool BGSAIWorldLocationPointRadius_140007e80::BGSAIWorldLocationPointRadius_IsRefAt(Actor* ref)
{
    bool result = false;
    if (IsValid()) {
        float dz = ref->z - z;
        if (!((dz < 0.0f ? -dz : dz) > radius)) {
            float dx = ref->x - x;
            float dy = ref->y - y;
            result = dx * dx + dy * dy <= radius * radius;
        }
    }
    return result;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_IsRefAt

// @f4 0x140007f10
namespace ns_BGSAIWorldLocationPointRadius_GetOrientation {
// BGSAIWorldLocationPointRadius, virtual function slot 6 (src: RTTI):
// returns the float member at offset 0x2c.
class BGSAIWorldLocationPointRadius
{
public:
    virtual float GetOrientation(void);

    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    float unk2c;
};

static_assert(offsetof(BGSAIWorldLocationPointRadius, unk2c) == 0x2c, "");

float BGSAIWorldLocationPointRadius::GetOrientation(void)
{
    return unk2c;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetOrientation

// @f4 0x140007f20
namespace ns_BGSAIWorldLocationPointRadius_GetLocationCoord {
struct Object
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BGSAIWorldLocationPointRadius_GetLocationCoord(Object* object)
{
    return &object->value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetLocationCoord

// @f4 0x140007f30
namespace ns_BGSAIWorldLocationPointRadius_GetParentCell {
struct Object
{
    uint8_t unk00[0x18];
    uint64_t value; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t BGSAIWorldLocationPointRadius_GetParentCell(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetParentCell

// @f4 0x140007f40
namespace ns_BGSAIWorldLocationPointRadius_GetWorldSpace {
struct Object
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t BGSAIWorldLocationPointRadius_GetWorldSpace(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetWorldSpace

// @f4 0x140007f50
namespace ns_BGSAIWorldLocationPointRadius_IsMobile {
// Always answers false.
bool BGSAIWorldLocationPointRadius_IsMobile()
{
    return false;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_IsMobile

// @f4 0x140007f60
namespace ns_BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd

// @f4 0x140007f70
namespace ns_BGSAIWorldLocationPointRadius_GetPathingOrientAtEndTolerance {
extern float fDefaultAngleTolerance_uValue_str;
extern const float DEG_TO_RAD_BGSAIWorldLocationPointRadius;

float BGSAIWorldLocationPointRadius_GetPathingOrientAtEndTolerance()
{
    return DEG_TO_RAD_BGSAIWorldLocationPointRadius * fDefaultAngleTolerance_uValue_str;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetPathingOrientAtEndTolerance

// @f4 0x140007f90
namespace ns_BGSAIWorldLocationPointRadius_GetWorldLocation {
struct WorldLocationPosition {
  WorldLocationPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  float x;
  float y;
  float z;
};
struct WorldLocationOutput {
  WorldLocationPosition position;
  void *space;
};
struct PointRadiusLocation {
  void **vtable;
  WorldLocationPosition position;
  float radius;
  void *cell;
  void *world;
};

// src: RTTI BGSAIWorldLocationPointRadius; reasoned position and space output.
bool CopyPointRadiusLocation(const PointRadiusLocation *location,
                              WorldLocationOutput *output) {
  void *space = location->cell;
  if (!space)
    space = location->world;
  WorldLocationPosition position(location->position.x, location->position.y,
                                  location->position.z);
  output->space = space;
  output->position = position;
  return space != 0;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetWorldLocation

// @f4 0x140007fd0
namespace ns_BGSAIWorldLocationPointRadius_GetPreferSoftPathing {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

unsigned int BGSAIWorldLocationPointRadius_GetPreferSoftPathing(UnkObject* self) {
    return self->unk31;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetPreferSoftPathing

// @f4 0x140007fe0
namespace ns_BGSAIWorldLocationPointRadius_SetRadius {
// BGSAIWorldLocationPointRadius_SetRadius: float setter at offset 0x28.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
void BGSAIWorldLocationPointRadius_SetRadius(Self* self, float v) { self->value = v; }
}   // namespace ns_BGSAIWorldLocationPointRadius_SetRadius

// @f4 0x140007ff0
namespace ns_BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float {
struct TESObjectREFR {
    bool IsActor() const { return (flags & 1) != 0; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* parent;
};

struct Point3 {
    __forceinline Point3& operator=(const Point3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    int32_t x;
    int32_t y;
    int32_t z;
};

struct ImpactEvent {
    uint64_t unk00;
    Point3 position;
    uint32_t unk14;
    TESObjectREFR* ref;
    void* owner;
    float strength;
    float radius;
    bool active;
    bool clamped;
};

class EventPool {
public:
    virtual void Unk00();
    virtual ImpactEvent* Create();
};

extern EventPool* BGSAIWorldLocationPointRadius_LocFactory;
extern const float fAIDistanceRadiusForceToMinLocation_uValue_str;
extern const float fAIDistanceRadiusMinLocation_uValue_str;

// Queues an impact event.
void BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float(const Point3* position, TESObjectREFR* ref, void* owner, float strength, float radius) {
    ImpactEvent* event = BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool clamped = strength < fAIDistanceRadiusForceToMinLocation_uValue_str;
    event->position = *position;
    event->ref = ref;
    event->owner = owner;
    if (clamped) {
        strength = fAIDistanceRadiusMinLocation_uValue_str;
    }
    event->strength = strength;
    event->active = true;
    event->clamped = clamped;
    event->radius = radius;
    if (ref) {
        if (!owner) {
            owner = ref->IsActor() ? 0 : ref->parent;
        }
        event->owner = owner;
        event->ref = ref->IsActor() ? ref : 0;
    }
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float

// @f4 0x14299fe60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius

// @f4 0x14299fe70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2

// @f4 0x14299fe80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3

// @f4 0x14299fe90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4

// @f4 0x14299fea0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius

// @f4 0x14299fec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPointRadius {
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationPointRadius[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPointRadius()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAIWorldLocationPointRadius, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPointRadius

// @f4 0x142b51630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius

// @f4 0x142b51640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_2

// @f4 0x142b51650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_3

// @f4 0x142b51660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPointRadius_4

// @f4 0x142b51670
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius {
void BSFixedString_dtor(void* object);
extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius()
{
    BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPointRadius
