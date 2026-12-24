// Functions of Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14198bf70
namespace ns_hkbCharacterControllerDriver_ctor {
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};
class hkbCharacterController;
template <class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
class hkVector4f { public: __m128 m_quad; hkVector4f() {} hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {} };
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
    hkbCharacterControllerDriver();
    virtual ~hkbCharacterControllerDriver();
    hkRefPtr<hkbCharacterController> m_controller;
    hkVector4f m_expectedPosition;
    hkVector4f m_horizontalDisplacement;
    float m_verticalDisplacement;
    bool m_isSupported;
    hkVector4f m_supportingNormal;
    hkVector4f m_storedPosition;
    hkVector4f m_storedLinearVelocity;
    bool m_isEnabled;
};

// src: PC_PDB_2019 0x14198bf70
hkbCharacterControllerDriver::hkbCharacterControllerDriver()
    : m_expectedPosition(g_vectorfConstants_2_m128_f32_0), m_horizontalDisplacement(g_vectorfConstants_2_m128_f32_0),
      m_verticalDisplacement(0.0f), m_isSupported(true), m_supportingNormal(g_vectorfConstants_2_m128_f32_0),
      m_storedPosition(g_vectorfConstants_2_m128_f32_0), m_storedLinearVelocity(g_vectorfConstants_2_m128_f32_0), m_isEnabled(true)
{}
}   // namespace ns_hkbCharacterControllerDriver_ctor

// @f4 0x14198bfe0
namespace ns_hkbCharacterControllerDriver_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbCharacterControllerDriver_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbCharacterControllerDriver_dtor(Object* apArg1)
{
    apArg1->m0 = hkbCharacterControllerDriver_vftable;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCharacterControllerDriver_dtor
