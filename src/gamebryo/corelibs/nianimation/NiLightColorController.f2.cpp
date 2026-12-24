// Functions of gamebryo/corelibs/nianimation/NiLightColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c3c470
namespace ns_NiLightColorController_Update {
// Source: FNV nimaterialcolorcontroller.cpp, adapted to current target fields and two color slots.
struct Color {float r,g,b; void Clamp(){if(r<0)r=0;else if(r>1)r=1;if(g<0)g=0;else if(g>1)g=1;if(b<0)b=0;else if(b>1)b=1;}};
extern const float NiInterpController_INVALID_TIME;
extern const Color NiColor_BLACK;
struct Material {char fields[0x120];Color a,b;};
struct Target {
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
virtual Material* GetMaterial();};
struct Interpolator {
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
virtual bool Update(float,Target*,Color&);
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
virtual bool AlwaysUpdate() const;
};
struct UpdateData {float time;};
struct Controller {virtual void slot0();int references,padC;unsigned short flags,pad12;float frequency,phase,lo,hi,start,last,weight,time;int pad34;Target* target;void* next;Interpolator* interp;unsigned short channel;
 bool GetManagerControlled() const {return (bool)((flags>>5)&1);}
 bool NiTimeController_DontDoUpdate(float);
 void NiLightColorController_Update(UpdateData&);
};
void Controller::NiLightColorController_Update(UpdateData& data){
 if(GetManagerControlled())time=NiInterpController_INVALID_TIME;
 else if(NiTimeController_DontDoUpdate(data.time)&&(!interp||!interp->AlwaysUpdate()))return;
 if(interp){Color value;if(interp->Update(time,target,value)){
 Color color; color.r=value.r;color.g=value.g;color.b=value.b;color.Clamp();
 if(target){Material* material=target->GetMaterial();if(channel&1){material->a=color;material->b=NiColor_BLACK;}else{material->a=NiColor_BLACK;material->b=color;}}
 }}
}
}   // namespace ns_NiLightColorController_Update

// @f4 0x142af18a0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLightColorController {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLightColorController;

void init_ISQRT_ADDITIVE_CONSTANT_NiLightColorController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLightColorController = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLightColorController

// @f4 0x142af18c0
namespace ns_init_ISQRT_FACTOR_NiLightColorController {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLightColorController;

void init_ISQRT_FACTOR_NiLightColorController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLightColorController = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiLightColorController
