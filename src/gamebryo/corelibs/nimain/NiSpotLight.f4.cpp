// Functions of gamebryo/corelibs/nimain/NiSpotLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141bd45f0
namespace ns_NiSpotLight_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

enum MEM_CONTEXT { kLightContext = 0x3B };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiNode;
class NiCloningProcess;

template <class T> class NiPointer { T* m_pObject; };

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 entry[3]; };
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class __declspec(align(16)) NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiColor { float r, g, b; };
class __declspec(align(16)) NiPoint3A { float x, y, z; };

class NiLight : public NiAVObject {
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiPoint3A m_kWorldPosition;
    uint64_t lightingState;
};

class NiPointLight : public NiLight {
public:
    void CopyMembers(NiPointLight* clone, NiCloningProcess& process);

private:
    float m_fConstantAttenuation;
    float m_fLinearAttenuation;
    float m_fQuadraticAttenuation;
    unsigned char pointLightData[0x14];
};

class NiSpotLight : public NiPointLight {
public:
    NiSpotLight();
    virtual NiObject* CreateClone(NiCloningProcess& process);

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 16, true);
    }
    static void operator delete(void* storage);

private:
    void CopyMembers(NiSpotLight* clone, NiCloningProcess& process) {
        NiPointLight::CopyMembers(clone, process);
        clone->m_kWorldDirection = m_kWorldDirection;
        clone->m_fSpotAngle = m_fSpotAngle;
        clone->m_fInnerSpotAngle = m_fInnerSpotAngle;
        clone->m_fSpotExponent = m_fSpotExponent;
    }

    NiPoint3 m_kWorldDirection;
    float m_fSpotAngle;
    float m_fInnerSpotAngle;
    float m_fSpotExponent;
};

// src: PC_PDB_2019 0x141bd45f0
NiObject* NiSpotLight::CreateClone(NiCloningProcess& process) {
    static_assert(sizeof(NiPointLight) == 0x190, "NiPointLight layout");
    static_assert(sizeof(NiSpotLight) == 0x1B0, "NiSpotLight layout");
    AutoMemContext context(kLightContext);
    NiSpotLight* clone = new NiSpotLight;
    CopyMembers(clone, process);
    return clone;
}
}   // namespace ns_NiSpotLight_CreateClone
