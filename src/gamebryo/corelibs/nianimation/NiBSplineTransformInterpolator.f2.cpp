// Functions of gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c397d0
namespace ns_NiBSplineTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform {
struct SplineVector
{
    float x, y, z;
    SplineVector& operator=(const SplineVector& v) { x=v.x; y=v.y; z=v.z; return *this; }
    SplineVector(float a, float b, float c) : x(a), y(b), z(c)
    {}
};
struct SplineQuaternion
{
    float w, x, y, z;
    SplineQuaternion(float a, float b, float c, float d)
    {
        NiQuaternion_ctor(a, b, c, d);
    }
    void NiQuaternion_ctor(float, float, float, float);
    void NiQuaternion_FastNormalize();
};
struct SplineTransform
{
    SplineVector translation;
    SplineQuaternion rotation;
    float scale;
    bool Valid() const
    {
        return scale != -3.4028234663852886e+38f || rotation.x != -3.4028234663852886e+38f ||
               translation.x != -3.4028234663852886e+38f;
    }
};
struct SplineData
{
    void NiBSplineData_GetValueDegree3(float, float*, unsigned, void*, unsigned);
};
struct SplineWork
{
    unsigned char prefix[0x10];
    float lastTime, reserved, startTime, endTime;
    SplineData* data;
    void* basis;
    SplineTransform transform;
    unsigned translationHandle, rotationHandle, scaleHandle;
    bool NiBSplineTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform(float, void*, SplineTransform&);
};
bool SplineWork::NiBSplineTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform(float time, void*, SplineTransform& output)

{

    if (lastTime == time)

    {

        output = transform;

        if (!transform.Valid())

            return false;

        return true;

    }

    float ratio = (time - startTime) / (endTime - startTime);

    float values[4];

    if (translationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 3, basis, translationHandle);

        transform.translation = SplineVector(values[0], values[1], values[2]);

    }

    if (rotationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 4, basis, rotationHandle);

        SplineQuaternion quat(values[0], values[1], values[2], values[3]);

        quat.NiQuaternion_FastNormalize();

        transform.rotation = quat;

    }

    if (scaleHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 1, basis, scaleHandle);

        transform.scale = values[0];

    }

    output = transform;

    if (!transform.Valid())

        return false;

    lastTime = time;

    return true;

}
}   // namespace ns_NiBSplineTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c39ba0
namespace ns_NiBSplineTransformInterpolator_GetChannelPosed {
struct TransformInterpolator {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual unsigned GetNumCPs(unsigned short);
 unsigned char reserved[0x28];float x;unsigned char gap[12];float y;unsigned char gap2[8];float z;
 bool NiBSplineTransformInterpolator_GetChannelPosed(unsigned short);
};
bool TransformInterpolator::NiBSplineTransformInterpolator_GetChannelPosed(unsigned short channel) {
 switch(channel){
 case 0:if(GetNumCPs(channel)>0)return false;return x != -3.4028234663852886e+38f;
 case 1:if(GetNumCPs(channel)>0)return false;return y != -3.4028234663852886e+38f;
 case 2:if(GetNumCPs(channel)>0)return false;return z != -3.4028234663852886e+38f;
 default:return false;
 }
}
}   // namespace ns_NiBSplineTransformInterpolator_GetChannelPosed

// @f4 0x142af1760
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator

// @f4 0x142af1780
namespace ns_init_ISQRT_FACTOR_NiBSplineTransformInterpolator {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBSplineTransformInterpolator;

void init_ISQRT_FACTOR_NiBSplineTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBSplineTransformInterpolator = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiBSplineTransformInterpolator
