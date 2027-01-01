// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14082ca70  bsmain/bsspring.h:30
extern "C" float expf(float);

struct NiPoint2 {
    float x, y;
    NiPoint2 operator+(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x += rhs.x;
        p.y += rhs.y;
        return p;
    }
    NiPoint2 operator-(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x -= rhs.x;
        p.y -= rhs.y;
        return p;
    }
    NiPoint2 operator*(float scale) const {
        NiPoint2 p = *this;
        p.x *= scale;
        p.y *= scale;
        return p;
    }
};
struct DampedSpring2D {
    NiPoint2 Position, Velocity;
    float fSpringConstant;
    void Update(float elapsed, const NiPoint2& target);
};

// src: reasoned from the critically damped spring solution
void DampedSpring2D::Update(float afTimeDeltaSec, const NiPoint2& arTarget) {
    const float omega = sqrtf(fSpringConstant);
    const NiPoint2 initialPos = Position - arTarget;
    const float decay = expf(-(omega * afTimeDeltaSec));
    NiPoint2 newPos = (initialPos + (Velocity + initialPos * omega) * afTimeDeltaSec) * decay;
    Velocity = (Velocity - (Velocity * omega + initialPos * fSpringConstant) * afTimeDeltaSec) * decay;
    Position = arTarget + newPos;
}
