// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"

// @f4 0x14163ab20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_SaveVariablesFunctor_operator_call {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace BSContainer {
enum ForEachResult : int { kStop = 0, kContinue = 1 };
}

struct hkbRoleAttribute {
    enum Role : int;
    enum RoleFlags : int;
    hkEnum<Role, hkInt16> m_role;
    hkFlags<RoleFlags, hkInt16> m_flags;
};

class hkbVariableInfo {
public:
    enum VariableType { VARIABLE_TYPE_POINTER = 5 };
    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

class hkbVariableValue {
public:
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;

    // The signed word index stays pointer-sized through both array reads.
    hkInt32 getWord(hkLong index) const {
        return m_wordVariableValues.begin()[index].m_value;
    }

    const hkVector4f& getQuad(hkLong index) const {
        return m_quadVariableValues[getWord(index)];
    }
};

class hkbEventInfo;
class hkbVariableBounds;
class hkbBehaviorGraphData : public hkReferencedObject {
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkbVariableValueSet* m_variableInitialValues;
};

class hkbBehaviorGraph {
public:
    char generatorState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    char nodeAndSymbolMaps[0x40];
    hkbVariableValueSet* m_variableValueSet;
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite();
    // The first three stream operations are unused here.
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool WriteImpl(const char* const& value) = 0;
    virtual bool WriteImpl(const hkUint64& value) = 0;
    virtual bool WriteImpl(const hkUint32& value) = 0;
    virtual bool WriteImpl(const hkInt32& value) = 0;
    virtual bool WriteImpl(const hkUint16& value) = 0;
    virtual bool WriteImpl(const hkInt16& value) = 0;
    virtual bool WriteImpl(const hkUint8& value) = 0;
    virtual bool WriteImpl(const bool& value) = 0;
    virtual bool WriteImpl(const float& value) = 0;
    virtual bool WriteImpl(const hkQuaternionf& value) = 0;
    virtual bool WriteImpl(const hkVector4f& value) = 0;

    template<class T> bool Write(T value) { return WriteImpl(value); }
    bool Write(const BSFixedString& name) { return Write(name.QString()); }
};

extern bool bAlwaysSaveAllInfoS_uValue_str;
extern const __m128 xmm_3a83126f3a83126f3a83126f3a83126f;

namespace {
struct SaveVariablesFunctor {
    hkbBehaviorGraph* pGraph;
    IAnimationStreamWrite* pStream;
    BSContainer::ForEachResult operator()(const BSFixedString& arVariableName, int aiVariableIndex) const;
};
}

// src: PC_PDB_2019 0x14163ab20
BSContainer::ForEachResult SaveVariablesFunctor::operator()(
    const BSFixedString& arVariableName, int aiVariableIndex) const {
    hkbBehaviorGraph* graph = pGraph;
    hkbBehaviorGraphData* data = graph->m_data;
    const hkLong index = aiVariableIndex;

    // Q14: Keep the record position in 16-bit words across the name write.
    const hkLong wordsPerInfo = sizeof(hkbVariableInfo) / sizeof(hkInt16);
    const hkLong infoWord = index * wordsPerInfo;
    const hkbVariableInfo& info = *hkAddByteOffsetConst(
        data->m_variableInfos.begin(), infoWord * sizeof(hkInt16));
    if (info.m_type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        if (graph->m_variableValueSet->getWord(index) ==
                data->m_variableInitialValues->getWord(index) && !bAlwaysSaveAllInfoS_uValue_str)
            return BSContainer::kContinue;
    } else if (info.m_type > hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        const hkVector4f& initial = data->m_variableInitialValues->getQuad(index);
        const hkbVariableValueSet* current = graph->m_variableValueSet;
        if (!current->getQuad(index).allEqual<4>(initial,
                hkSimdFloat32::convert(xmm_3a83126f3a83126f3a83126f3a83126f)) && !bAlwaysSaveAllInfoS_uValue_str)
            return BSContainer::kContinue;
    } else {
        return BSContainer::kContinue;
    }

    pStream->Write(arVariableName);
    const hkbVariableInfo& savedInfo = *hkAddByteOffsetConst(
        pGraph->m_data->m_variableInfos.begin(), infoWord * sizeof(hkInt16));
    if (savedInfo.m_type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        pStream->Write(true);
        pStream->Write(pGraph->m_variableValueSet->getWord(aiVariableIndex));
    } else {
        pStream->Write(false);
        pStream->WriteImpl(pGraph->m_variableValueSet->getQuad(aiVariableIndex));
    }
    return BSContainer::kContinue;
}
}   // namespace ns_SaveVariablesFunctor_operator_call
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
