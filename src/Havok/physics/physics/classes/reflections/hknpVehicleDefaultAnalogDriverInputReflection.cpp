// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141e07ef0
namespace ns_finishLoadedObjecthknpVehicleDefaultAnalogDriverInput {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultAnalogDriverInput_vftable;

void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultAnalogDriverInput_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultAnalogDriverInput

// @f4 0x141e07f10
namespace ns_cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput

// @f4 0x141e07f20
namespace ns_getVtablehknpVehicleDefaultAnalogDriverInput {
extern unsigned char hknpVehicleDefaultAnalogDriverInput_vftable[];

void* getVtablehknpVehicleDefaultAnalogDriverInput()
{
    return hknpVehicleDefaultAnalogDriverInput_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultAnalogDriverInput

// @f4 0x141e07f30
namespace ns_finishLoadedObjecthknpVehicleDriverInputAnalogStatus {
extern uint8_t hknpVehicleDriverInputAnalogStatus_vftable;

void finishLoadedObjecthknpVehicleDriverInputAnalogStatus(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDriverInputAnalogStatus_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDriverInputAnalogStatus

// @f4 0x141e07f50
namespace ns_cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus

// @f4 0x141e07f60
namespace ns_getVtablehknpVehicleDriverInputAnalogStatus {
extern unsigned char hknpVehicleDriverInputAnalogStatus_vftable[];

void* getVtablehknpVehicleDriverInputAnalogStatus()
{
    return hknpVehicleDriverInputAnalogStatus_vftable;
}
}   // namespace ns_getVtablehknpVehicleDriverInputAnalogStatus

// @f4 0x141e07f70
namespace ns_hknpVehicleDefaultAnalogDriverInput_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultAnalogDriverInput_vftable[];

Object* hknpVehicleDefaultAnalogDriverInput_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultAnalogDriverInput_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_ctor

// @f4 0x141e07f80
namespace ns_hknpVehicleDriverInput_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInput_vftable[];

Object* hknpVehicleDriverInput_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInput_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInput_ctor

// @f4 0x141e07f90
namespace ns_hknpVehicleDriverInputAnalogStatus_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInputAnalogStatus_vftable[];

Object* hknpVehicleDriverInputAnalogStatus_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInputAnalogStatus_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_ctor

// @f4 0x141e07fa0
namespace ns_hknpVehicleDriverInputStatus_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInputStatus_vftable[];

Object* hknpVehicleDriverInputStatus_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInputStatus_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInputStatus_ctor

// @f4 0x141e07fb0
namespace ns_hknpVehicleDefaultAnalogDriverInput_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultAnalogDriverInput_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_dtor

// @f4 0x141e07fc0
namespace ns_hknpVehicleDriverInput_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInput_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInput_dtor

// @f4 0x141e07fd0
namespace ns_hknpVehicleDriverInputAnalogStatus_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInputAnalogStatus_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_dtor

// @f4 0x141e07fe0
namespace ns_hknpVehicleDriverInputStatus_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInputStatus_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInputStatus_dtor

// @f4 0x141e07ff0
namespace ns_hknpVehicleDefaultAnalogDriverInput_operator_new {
// src: PC_PDB_2019 0x141e07ff0
class hknpVehicleDriverInputAnalogStatus {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDriverInputAnalogStatus::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_operator_new
