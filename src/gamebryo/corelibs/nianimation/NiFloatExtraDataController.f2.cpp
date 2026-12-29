// Functions of gamebryo/corelibs/nianimation/NiFloatExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <float.h>
#include "NiObjectNET.h"

// @f4 0x141c25c70
namespace ns_NiTimeController_DontDoUpdate {

class NiObject {
public:
    virtual ~NiObject();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45();
    virtual float ComputeScaledTime(float fTime);

    uint64_t pad08;
};

class NiTimeController : public NiObject {
public:
    bool DontDoUpdate(float fTime);

    uint16_t m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

// src: PC_PDB_2019 0x141c25c70
bool NiTimeController::DontDoUpdate(float fTime) {
    if ((uint8_t)(m_uFlags >> 3) & 1) {
        if (fTime != m_fLastTime || ((uint8_t)(m_uFlags >> 7) & 1)) {
            if ((uint8_t)(m_uFlags >> 6) & 1) {
                float fScaledTime = ComputeScaledTime(fTime);
                if (fScaledTime == m_fScaledTime && !((uint8_t)(m_uFlags >> 7) & 1)) {
                    return true;
                }
                m_fScaledTime = fScaledTime;
            }
            m_uFlags &= static_cast<uint16_t>(~0x0080);
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiTimeController_DontDoUpdate
