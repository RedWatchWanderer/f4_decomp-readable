// Functions of shared/misc/BGSAttachTechniques in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSLight.h"

// @f4 0x140171b80
namespace ns_BGSAttachTechniques_lambda_588fdbb5_operator_call {
// <lambda_588fdbb5bb064797202acd47243c5d9e>::operator()
// src: PC_PDB_2019 0x140171b80
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI NiPointLight_ms_RTTI; // RTTI the light must derive from

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiLight
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x170];
    float fValue; // +0x178
};

class NiAVObject
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Fn03(); virtual void Fn04(); virtual void Fn05(); virtual void Fn06(); virtual void Fn07();
    virtual void Fn08(); virtual void Fn09(); virtual void Fn10(); virtual void Fn11(); virtual void Fn12();
    virtual void Fn13(); virtual void Fn14(); virtual void Fn15(); virtual void Fn16(); virtual void Fn17();
    virtual void Fn18(); virtual void Fn19();
    virtual NiLight* IsLight(); // slot 20
};

class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abFlag);
};

struct Lambda
{
    ShadowSceneNode*& rpNode;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisit::BSVisitControl Lambda::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {
        NiLight* light = apObject->IsLight();
        if (light && !rpNode->GetLight(light))
        {
            for (const NiRTTI* rtti = light->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
            {
                if (rtti == &NiPointLight_ms_RTTI)
                {
                    if (light->fValue == 0.0f)
                        light->fValue = 2.0f;
                    break;
                }
            }
            rpNode->AddLight(light, true);
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_BGSAttachTechniques_lambda_588fdbb5_operator_call
