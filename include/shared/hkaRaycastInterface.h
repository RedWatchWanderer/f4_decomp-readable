#pragma once
#include "f4_common.h"

class hkBool;
class hkVector4f;
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
};
