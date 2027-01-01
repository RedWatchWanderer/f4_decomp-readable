// Functions of bsmain/BSPSysArrayEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cc2070  bsmain/BSPSysArrayEmitter.cpp:493
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3& operator=(const NiPoint3& v) {
        x = v.x; y = v.y; z = v.z;
        return *this;
    }
    NiPoint3& operator*=(float k) {
        x *= k; y *= k; z *= k;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
};
struct NiMatrix3 {
    float m_pEntry[3][4];
    NiPoint3 rotate(const NiPoint3& v) const {
        return NiPoint3(v.x * m_pEntry[0][0] + v.y * m_pEntry[1][0] + v.z * m_pEntry[2][0],
                        v.x * m_pEntry[0][1] + v.y * m_pEntry[1][1] + v.z * m_pEntry[2][1],
                        v.x * m_pEntry[0][2] + v.y * m_pEntry[1][2] + v.z * m_pEntry[2][2]);
    }
};
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiAVObject {
    char objectNet[0x28];
    NiAVObject* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
};
struct BSPSysArrayEmitter {
    char modifier[0x20];
    NiAVObject* target;
    char emitterSettings[0x50];
    unsigned mode;
};
extern float BSRandom_Float0To1();
extern const NiPoint3 NiPoint3_ZERO;

// src: RTTI identifies BSPSysArrayEmitter on the calling path.
void BSPSysArrayEmitter_GetPointFromObject(const BSPSysArrayEmitter& emitter, NiAVObject* pObject,
                             NiPoint3& arPos, NiPoint3& arVel)
{
    if (pObject) {
        const NiAVObject* pparent = pObject->m_pkParent;
        if (emitter.mode != 1 && pparent) {
            arPos = pObject->m_kWorld.m_Translate - pparent->m_kWorld.m_Translate;
            arPos = arPos * BSRandom_Float0To1() + pparent->m_kWorld.m_Translate;
            if (emitter.target) {
                float fscale = emitter.target->m_kWorld.m_fScale;
                if (fscale != 1.0f && fscale != 0.0f)
                    arPos *= 1.0f / fscale;
            }
        } else {
            arPos = pObject->m_kWorld.m_Translate;
            if (emitter.mode == 1)
                arVel = pObject->m_kWorld.m_Rotate.rotate(arVel);
        }
    } else {
        arPos = NiPoint3_ZERO;
    }
}
