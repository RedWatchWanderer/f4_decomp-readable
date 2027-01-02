// MovementVector: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiPoint3A.h"

class NiPoint3;
class NiPoint3A;

class __declspec(align(16)) MovementVector
{
public:
    enum TYPE
    {
        EULER_ANGLES = 0,
        DIRECTION_VECTOR = 1,
    };
    MovementVector(const MovementVector &);
    MovementVector(MovementVector::TYPE, const NiPoint3 &, float);
    MovementVector();
    ~MovementVector();
    const MovementVector & operator=(const MovementVector &);
    void GetDirection(NiPoint3 &) const;
    const NiPoint3A & QEulerAngles() const;
    float QSpeed() const;
    void SetEulerAngles(float, float, float);
    void SetEulerAngles(const NiPoint3 &);
    void SetDirection(const NiPoint3 &);
    void SetSpeed(float);
    void SetDirectionAndSpeed(const NiPoint3 &);
    void SetDirectionAndSpeed(const NiPoint3 &, float);
    void SetEulerAnglesAndSpeed(float, float, float, float);
    void SetEulerAnglesAndSpeed(const NiPoint3 &, float);
    void MakeVector(NiPoint3 &) const;
    NiPoint3A EulerAngles;   // 0x0
    float fSpeed;   // 0x10
};   // size 0x20

static_assert(sizeof(MovementVector) == 0x20, "sizeof(MovementVector)");
static_assert(offsetof(MovementVector, EulerAngles) == 0x0, "offsetof(MovementVector, EulerAngles)");
static_assert(offsetof(MovementVector, fSpeed) == 0x10, "offsetof(MovementVector, fSpeed)");
