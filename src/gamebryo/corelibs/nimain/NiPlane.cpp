// Functions of gamebryo/corelibs/nimain/NiPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141baac60
namespace ns_NiPlane_ctor_void {
// src: PC_PDB_2019 0x141baac60
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Point
{
    float x;          // 0x00
    float y;          // 0x04
    float z;          // 0x08
    volatile int w;   // 0x0c

    Point* init();
};

Point* Point::init()
{
    x = NiPoint3_ZERO_2;
    y = NiPoint3_ZERO_y;
    z = NiPoint3_ZERO_z;
    w = 0;
    return this;
}
}   // namespace ns_NiPlane_ctor_void

// @f4 0x141baaca0
namespace ns_NiPlane_ctor_NiPoint3_float {
struct Vector3 { float x,y,z; }; struct Plane { Vector3 normal; float constant; Plane(const Vector3& n,float c); };
Plane::Plane(const Vector3& n,float c):normal(n),constant(c) {}
}   // namespace ns_NiPlane_ctor_NiPoint3_float

// @f4 0x141baacc0
namespace ns_NiPlane_ctor_NiPoint3_NiPoint3 {
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

Vec4* NiPlane_ctor_NiPoint3_NiPoint3(Vec4* result, const Vec4* a, const Vec4* b)
{
    result->x = a->x;
    result->y = a->y;
    result->z = a->z;
    result->w = a->x * b->x + a->y * b->y + a->z * b->z;
    return result;
}
}   // namespace ns_NiPlane_ctor_NiPoint3_NiPoint3

// @f4 0x141baae50
namespace ns_NiPlane_LoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiPlane_LoadBinary(File* file);
};

void NiPoint3_LoadBinary_NiStream(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPlane_LoadBinary(File* file)
{
    NiPoint3_LoadBinary_NiStream(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiPlane_LoadBinary

// @f4 0x141baaea0
namespace ns_NiPlane_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiPlane_SaveBinary(File* file);
};

void NiPoint3_SaveBinary_NiStream(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPlane_SaveBinary(File* file)
{
    NiPoint3_SaveBinary_NiStream(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiPlane_SaveBinary
