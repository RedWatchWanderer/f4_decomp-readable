// Functions of gamebryo/corelibs/nianimation/NiTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c1ffb0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTransformInterpolator_CreateObject {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c1ffb0

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const float NiQuatTransform_INVALID_TRANSLATE;
extern const float NiQuatTransform_INVALID_TRANSLATE_y;
extern const float NiQuatTransform_INVALID_TRANSLATE_z;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;

class NiQuatTransform
{
public:
    __forceinline NiQuatTransform() { m_kTranslate.x = NiQuatTransform_INVALID_TRANSLATE; m_kTranslate.y = NiQuatTransform_INVALID_TRANSLATE_y; m_kTranslate.z = NiQuatTransform_INVALID_TRANSLATE_z; m_kRotate = NiQuatTransform_INVALID_ROTATE; }
    void SetTranslateValid(bool abValid) { if (!abValid) m_kTranslate.x = -3.402823466e+38F; }
    void SetRotateValid(bool abValid) { if (!abValid) m_kRotate.m_fX = -3.402823466e+38F; }
    void SetScaleValid(bool abValid) { if (!abValid) m_fScale = -3.402823466e+38F; }
    void MakeInvalid() { SetTranslateValid(false); SetRotateValid(false); SetScaleValid(false); }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiTransformData;

template<class T> class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;
    uint32_t m_uiPad14;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline NiTransformInterpolator() : m_spData(0), m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) { m_kTransformValue.SetTranslateValid(false); m_kTransformValue.SetRotateValid(false); m_kTransformValue.SetScaleValid(false); }
    virtual ~NiTransformInterpolator();
    static NiObject* CreateObject();

    NiQuatTransform m_kTransformValue;
    NiPointer<NiTransformData> m_spData;
    unsigned short m_usLastTransIdx;
    unsigned short m_usLastRotIdx;
    unsigned short m_usLastScaleIdx;
    bool bPose;
};

NiObject* NiTransformInterpolator::CreateObject()
{
    MemoryContextScope kScope(0x74);
    return new NiTransformInterpolator;
}
}   // namespace ns_NiTransformInterpolator_CreateObject
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
