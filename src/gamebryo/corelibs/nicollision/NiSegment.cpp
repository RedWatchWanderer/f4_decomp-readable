// Functions of gamebryo/corelibs/nicollision/NiSegment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07660
namespace ns_NiSegment_GetPoint {
struct Point3 { float x,y,z; };
struct Segment { Point3 origin,direction; Point3 NiSegment_GetPoint(float distance); };
// Evaluates origin plus a scaled direction.
Point3 Segment::NiSegment_GetPoint(float distance) {
 Point3 scaled,point;
 scaled.x=distance*direction.x; scaled.y=distance*direction.y; scaled.z=distance*direction.z;
 point.x=origin.x+scaled.x; point.y=origin.y+scaled.y; point.z=origin.z+scaled.z;
 return point;
}
}   // namespace ns_NiSegment_GetPoint

// @f4 0x141c07750
namespace ns_NiSegment_LoadBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void NiSegment_LoadBinary(Arg* arg);
};

void NiPoint3_LoadBinary_NiStream(Owner* owner, Arg* arg);
void NiPoint3_LoadBinary_NiStream(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiSegment_LoadBinary(Arg* arg)
{
    NiPoint3_LoadBinary_NiStream(this, arg);
    NiPoint3_LoadBinary_NiStream(&member, arg);
}
}   // namespace ns_NiSegment_LoadBinary

// @f4 0x141c07790
namespace ns_NiSegment_SaveBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void NiSegment_SaveBinary(Arg* arg);
};

void NiPoint3_SaveBinary_NiStream(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary_NiStream(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiSegment_SaveBinary(Arg* arg)
{
    NiPoint3_SaveBinary_NiStream(this, arg);
    NiPoint3_SaveBinary_NiStream(&member, arg);
}
}   // namespace ns_NiSegment_SaveBinary
