// Functions of shared/regions/TESRegionPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140296780
namespace ns_TESRegionPoint_ctor_void {
struct Record
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record* ClearRecordFields(Record* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace ns_TESRegionPoint_ctor_void

// @f4 0x140296790
namespace ns_TESRegionPoint_ctor_TESRegionPoint {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_ctor_TESRegionPoint

// @f4 0x1402967b0
namespace ns_TESRegionPoint_ctor_NiPoint2 {
struct Object
{
    Object& TESRegionPoint_ctor_NiPoint2(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::TESRegionPoint_ctor_NiPoint2(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_TESRegionPoint_ctor_NiPoint2

// @f4 0x1402967c0
namespace ns_TESRegionPoint_ctor_NiPoint3 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_ctor_NiPoint3

// @f4 0x1402967e0
namespace ns_TESRegionPoint_ctor_float_float {
struct FloatPair {
    float x;
    float y;
};

FloatPair* TESRegionPoint_ctor_float_float(FloatPair* point, float x, float y)
{
    point->x = x;
    point->y = y;
    return point;
}
}   // namespace ns_TESRegionPoint_ctor_float_float

// @f4 0x140296800
namespace ns_TESRegionPoint_GetAsNiPoint3 {
struct S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

S* TESRegionPoint_GetAsNiPoint3(const S* src, S* dst)
{
    uint32_t a = src->a;
    dst->c = 0;
    dst->a = a;
    dst->b = src->b;
    return dst;
}
}   // namespace ns_TESRegionPoint_GetAsNiPoint3

// @f4 0x140296820
namespace ns_TESRegionPoint_operator_assign_TESRegionPoint {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_operator_assign_TESRegionPoint

// @f4 0x140296840
namespace ns_TESRegionPoint_operator_assign_NiPoint2 {
struct Object
{
    Object& TESRegionPoint_operator_assign(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::TESRegionPoint_operator_assign(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_TESRegionPoint_operator_assign_NiPoint2

// @f4 0x140296850
namespace ns_TESRegionPoint_operator_assign_NiPoint3 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_operator_assign_NiPoint3

// @f4 0x140296870
namespace ns_TESRegionPoint_operator_eq_TESRegionPoint {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq_TESRegionPoint(V2* a, V2* b)
{
    float bx = b->x;
    float ax = a->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float by = b->y;
        float ay = a->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq_TESRegionPoint

// @f4 0x1402968d0
namespace ns_TESRegionPoint_operator_eq_NiPoint2 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq_NiPoint2(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq_NiPoint2

// @f4 0x140296930
namespace ns_TESRegionPoint_operator_eq_NiPoint3 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq_NiPoint3(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq_NiPoint3

// @f4 0x140296990
namespace ns_TESRegionPoint_operator_ne_TESRegionPoint {
// Two-component float vector (NiPoint2 layout).
struct Point2
{
    float x;
    float y;
};

// Tolerance for treating two coordinates as the same.
const float CoordinateTolerance = 0.001f;

// True when a and b differ by less than the tolerance.
inline bool NearlyEqual(float a, float b)
{
    bool close;
    if (a > b)
        close = !(a - b >= CoordinateTolerance);
    else
        close = !(b - a >= CoordinateTolerance);
    return close;
}

// Inequality with tolerance: true unless both coordinates match.
bool TESRegionPoint_operator_ne_TESRegionPoint(const Point2* point, const Point2* other)
{
    return !(NearlyEqual(point->x, other->x) && NearlyEqual(point->y, other->y));
}
}   // namespace ns_TESRegionPoint_operator_ne_TESRegionPoint

// @f4 0x1402969f0
namespace ns_TESRegionPoint_operator_ne_NiPoint2 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_ne_NiPoint2(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace ns_TESRegionPoint_operator_ne_NiPoint2

// @f4 0x140296a50
namespace ns_TESRegionPoint_operator_ne_NiPoint3 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_ne_NiPoint3(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace ns_TESRegionPoint_operator_ne_NiPoint3

// @f4 0x140296ab0
namespace ns_TESRegionPoint_Copy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct IdPair {
    uint32_t first;
    uint32_t second;
    IdPair() : first(0), second(0) {}
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};

IdPair* TESRegionPoint_Copy(const IdPair* source, IdPair* dest)
{
    IdPair* target = dest ? dest : new IdPair();
    target->first = source->first;
    target->second = source->second;
    return target;
}
}   // namespace ns_TESRegionPoint_Copy

// @f4 0x140296b70
namespace ns_TESRegionPoint_GetDistanceSquared {
extern float real_bf800000;

struct V2 {
    float x;
    float y;
};

float TESRegionPoint_GetDistanceSquared(const V2* a, const V2* b)
{
    if (!b)
        return real_bf800000;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dy * dy + dx * dx;
}
}   // namespace ns_TESRegionPoint_GetDistanceSquared

// @f4 0x140296c10
namespace ns_TESRegionPoint_XIntercept {
struct V2 {
    float x;
    float y;
};

float TESRegionPoint_XIntercept(const V2* a, const V2* b, float t)
{
    if (!a || !b)
        return 0.0f;
    float bx = b->x;
    float by = b->y;
    float ax = a->x;
    float ay = a->y;
    float dx = ax - bx;
    float dy = ay - by;
    float dt = by - t;
    return bx - dx / dy * dt;
}
}   // namespace ns_TESRegionPoint_XIntercept
