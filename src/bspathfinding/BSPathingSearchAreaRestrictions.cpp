// Functions of bspathfinding/BSPathingSearchAreaRestrictions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bc60
namespace ns_BSPathingSearchAreaRestrictions_Write {
struct Cls {
    float f00;
    float f04;
    float f08;
    float f0c;
};

struct Vtbl {
    void* unk00;
    void (__fastcall* fn08)(void* self, float value);
};

extern "C" void BSPathingSearchAreaRestrictions_Write(Cls* self, void* obj)
{
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj);
    vtbl->fn08(obj, self->f00);
    vtbl = *reinterpret_cast<Vtbl**>(obj);
    vtbl->fn08(obj, self->f04);
    vtbl = *reinterpret_cast<Vtbl**>(obj);
    vtbl->fn08(obj, self->f08);
    vtbl = *reinterpret_cast<Vtbl**>(obj);
    vtbl->fn08(obj, self->f0c);
}
}   // namespace ns_BSPathingSearchAreaRestrictions_Write

// @f4 0x14256bcc0
namespace ns_BSPathingSearchAreaRestrictions_Read {
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSPathingSearchAreaRestrictions_Read(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface_33*>(arg2)->Invoke(arg1 + 0x8);
    return reinterpret_cast<DispatchInterface_4a*>(arg2)->Invoke(arg1 + 0xc);
}
}   // namespace ns_BSPathingSearchAreaRestrictions_Read
