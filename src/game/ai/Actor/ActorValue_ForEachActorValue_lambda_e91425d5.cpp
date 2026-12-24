#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"

class ActorValueInfo;

namespace BSContainer
{
    enum ForEachResult
    {
        STOP = 0,
        CONTINUE = 1
    };
}

class ActorValue
{
public:
    enum AVType
    {
        AVTYPE_SKILL = 5,
        AVTYPE_ANY = 10
    };

    unsigned char pNamedActorValues[0x420];
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> kHardcodedActorValuesA;
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;
};

ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

class ActorValueInfo
{
public:
    unsigned char pFormData[0x16c];
    unsigned int uFlags;
    ActorValue::AVType eAVType;
};

class TESDataHandler
{
public:
    unsigned char pFormArrays[0x998];
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ActorValueInfoA;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

struct RestoreNegativeModifiers
{
    float& rfValue;
    Actor* pActor;

    BSContainer::ForEachResult lambda_e91425d5_operator_call(ActorValueInfo* apInfo) const
    {
        rfValue = pActor->GetModifier(ACTOR_VALUE_MODIFIER(2), *apInfo);
        if (rfValue >= 0.0f)
            return BSContainer::CONTINUE;
        pActor->RestoreActorValue(*apInfo, 1.0f - rfValue);
        return BSContainer::CONTINUE;
    }
};

// src: PC_PDB_2019 0x140dd4a20
void ActorValue_ForEachActorValue_lambda_e91425d5(const RestoreNegativeModifiers& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVTYPE_SKILL)
    {
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& values = BSTSingletonImplicit_ActorValue_QInstance().ConditionActorValuesA;
        ActorValueInfo** first = 0;
        if (values.size)
            first = (ActorValueInfo**)values.data;
        ActorValueInfo** last;
        if (!values.size)
            last = 0;
        else
            last = (ActorValueInfo**)values.data + values.size;
        for (ActorValueInfo** it = first; it != last; ++it)
        {
            if (*it && arFunctor.lambda_e91425d5_operator_call(*it) == BSContainer::STOP)
                return;
        }
    }
    else
    {
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& values = BSTSingletonSDMBase_pinstanceS_17->ActorValueInfoA;
        ActorValueInfo** first = 0;
        if (values.size)
            first = (ActorValueInfo**)values.data;
        ActorValueInfo** last;
        if (!values.size)
            last = 0;
        else
            last = (ActorValueInfo**)values.data + values.size;
        for (ActorValueInfo** it = first; it != last; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == ActorValue::AVTYPE_ANY || info->eAVType == aeType) && !((unsigned char)(info->uFlags >> 1) & 1))
            {
                if (arFunctor.lambda_e91425d5_operator_call(info) == BSContainer::STOP)
                    return;
            }
        }
    }
}
