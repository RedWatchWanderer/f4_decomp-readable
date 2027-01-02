// Functions of Havok/behavior/custom/modifier/bstweener/BSTweenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkbNodeInfo.h"
#include "fields/BSTweenerModifier.h"

// @f4 0x141f76470  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:97
class BSTweenerModifier;

// src: RTTI (slot 25 of BSTweenerModifier's vtable). Takes the tween duration
// (+0x80) from the modifier's own value (+0x5C) when it overrides it (+0x5A), else from the context when set there.
void BSTweenerModifier_modifySyncInfo(BSTweenerModifier* object, void* context, const char* syncInfo)
{
    char* bytes = reinterpret_cast<char*>(object);
    fields::BSTweenerModifier* pBSTweenerModifier = reinterpret_cast<fields::BSTweenerModifier*>(bytes);
    if (bytes[0x5A]) {
        reinterpret_cast<uint32_t&>(pBSTweenerModifier->m_duration) = reinterpret_cast<uint32_t&>(pBSTweenerModifier->m_tweenDuration);
        return;
    }
    float duration = *reinterpret_cast<const float*>(syncInfo + 0x80);
    if (duration != 0.0f) {
        pBSTweenerModifier->m_duration = duration;
    }
}

// @f4 0x141f764b0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:115
namespace ns_BSTweenerModifier_modify {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinus16) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorOutput
{
public:
    hkQsTransformf& getWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders.m_dataOffset);
    }

private:
    struct MasterHeader {
        int m_numBytes;
        int m_numTracks;
    };
    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSize;
        float m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };
    struct Tracks {
        __declspec(align(16)) MasterHeader m_masterHeader;
        __declspec(align(16)) TrackHeader m_trackHeaders;
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbModifier : public hkbNode
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

private:
    hkBool m_enable;
    hkUint8 m_pad[7];
};

class BSTweenerModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

protected:
    void InterpolateRotation(const hkQuaternionf& start, const hkQuaternionf& end, float fraction, hkQuaternionf& result);

private:
    hkBool m_tweenPosition;
    hkBool m_tweenRotation;
    hkBool m_useTweenDuration;
    float m_tweenDuration;
    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    float m_duration;
    hkQsTransformf m_startTransform;
    float m_time;
};

// src: PC_PDB_2019 0x141f764b0
void BSTweenerModifier::modify(const hkbContext&, hkbGeneratorOutput& inOut)
{
    hkMonitorStream::getInstance().addTimerCommand("TtBSTweenerModifier");

    const float fraction = m_duration == 0.0f ? 0.0f : hkMath::clamp(m_time / m_duration, 0.0f, 1.0f);
    if (m_tweenPosition) {
        hkSimdFloat32 positionFraction;
        positionFraction.m_real = _mm_set1_ps(fraction);
        hkVector4f position;
        position.setInterpolate(m_startTransform.getTranslation(), m_targetPosition, positionFraction);
        inOut.getWorldFromModel().setTranslation(position);
    }
    if (m_tweenRotation) {
        hkQuaternionf currentRotation;
        InterpolateRotation(m_startTransform.getRotation(), m_targetRotation, fraction, currentRotation);
        inOut.getWorldFromModel().setRotation(currentRotation);
    }

    hkMonitorStream::getInstance().addTimerCommand("Et");
}
}   // namespace ns_BSTweenerModifier_modify
