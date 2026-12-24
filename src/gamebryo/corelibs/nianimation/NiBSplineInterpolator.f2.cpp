// Functions of gamebryo/corelibs/nianimation/NiBSplineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c55b80
namespace ns_NiBSplineInterpolator_IsEqual {
class NiObject {
public:
    virtual ~NiObject();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual bool IsEqual(NiObject* other);
};

class NiInterpolator : public NiObject {
public:
    bool NiInterpolator_IsEqual(NiObject* other);
    char pad[0x18 - 8];
};

class NiBSplineData : public NiObject {
};

class NiBSplineInterpolator : public NiInterpolator {
public:
    virtual bool IsEqual(NiObject* other);

    float startTime;        // 0x18
    float endTime;          // 0x1c
    NiObject* data;         // 0x20
    NiObject* basis;        // 0x28
};

bool NiBSplineInterpolator::IsEqual(NiObject* other)
{
    if (!NiInterpolator_IsEqual(other))
        return false;
    NiBSplineInterpolator* o = (NiBSplineInterpolator*)other;
    if (startTime == o->startTime && endTime == o->endTime)
        return true;
    if ((data && !o->data) || (!data && o->data))
        return false;
    if (data && !data->IsEqual(o->data))
        return false;
    if ((basis && !o->basis) || (!basis && o->basis))
        return false;
    if (basis && !basis->IsEqual(o->basis))
        return false;
    return false;
}
}   // namespace ns_NiBSplineInterpolator_IsEqual
