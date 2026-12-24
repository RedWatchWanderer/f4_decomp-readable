// Functions of gamebryo/corelibs/niparticle/NiPSysPlanarCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiRefObject.h"

// @f4 0x141c751a0
namespace ns_NiPSysPlanarCollider_CreateClone {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    float x;
    float y;
    float z;
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w; // field names are guesses
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The points (1, 0, 0) and (0, 1, 0) in .data; likely the unit X and Y axis constants (guess).
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name

    long uiRefCount;
};

class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;
class NiAVObject;
class NiPSysSpawnModifier;

// Layout from the NiPSysCollider constructor (0x141c812b0) and CopyMembers (0x141c80c40); field names unknown.
class NiPSysCollider : public NiObject
{
public:
    void CopyMembers(NiPSysCollider* pkDest, NiCloningProcess& kCloning);

protected:
    float fUnknown10;                   // meaning unknown
    bool bUnknown14;                    // meaning unknown
    bool bUnknown15;                    // meaning unknown
    NiPSysSpawnModifier* pUnknown18;    // meaning unknown
    float fUnknown20;                   // meaning unknown
    float fUnknown24;                   // meaning unknown
    float fUnknown28;                   // meaning unknown
    unsigned int uiUnknown2C;           // meaning unknown
    void* pUnknown30;                   // meaning unknown
    NiPSysCollider* pUnknown38;         // meaning unknown (a reference-counted pointer)
};

class NiPSysPlanarCollider : public NiPSysCollider
{
public:
    NiPSysPlanarCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide,
        NiPSysSpawnModifier* pkSpawnModifier, NiAVObject* pkColliderObj, float fWidth, float fHeight,
        NiPoint3 kXAxis, NiPoint3 kYAxis);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // Holds 16-byte aligned transforms, so it is allocated aligned.
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    float m_fHalfSqScaledWidth;
    float m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
};

// src: PC_PDB_2019 0x141c751a0
NiObject* NiPSysPlanarCollider::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3e), false, 0, 0);
    NiPSysPlanarCollider* pkClone =
        new NiPSysPlanarCollider(1.0f, false, false, 0, 0, 1.0f, 1.0f, NiPoint3_UNIT_X, NiPoint3_UNIT_Y);
    CopyMembers(pkClone, kCloning);
    pkClone->m_fWidth = m_fWidth;
    pkClone->m_fHeight = m_fHeight;
    pkClone->m_kXAxis = m_kXAxis;
    pkClone->m_kYAxis = m_kYAxis;
    return pkClone;
}
}   // namespace ns_NiPSysPlanarCollider_CreateClone

// @f4 0x141c755e0
namespace ns_NiPSysPlanarCollider_CreateObject {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kParticleSystemContext = 0x3e };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_UNIT_X; // NiPoint3::UNIT_X
extern const NiPoint3 NiPoint3_UNIT_Y; // NiPoint3::UNIT_Y

class NiPSysSpawnModifier;
class NiAVObject;

class NiPSysCollider : public NiObject {
private:
    unsigned char colliderState[0x30];
};

class __declspec(align(16)) NiPSysPlanarCollider : public NiPSysCollider {
public:
    NiPSysPlanarCollider(float bounce, bool spawnOnCollide, bool dieOnCollide, NiPSysSpawnModifier* spawnModifier,
        NiAVObject* colliderObject, float width, float height, NiPoint3 xAxis, NiPoint3 yAxis);

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 16, true);
    }
    static void operator delete(void* storage);

    static NiObject* CreateObject();

private:
    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    unsigned char resolveState[0xd8];
};

static_assert(sizeof(NiPSysPlanarCollider) == 0x140, "NiPSysPlanarCollider layout");

// src: PC_PDB_2019 0x141c755e0
NiObject* NiPSysPlanarCollider::CreateObject()
{
    AutoMemContext context(kParticleSystemContext, false, __FILE__, __LINE__);
    return new NiPSysPlanarCollider(1.0f, false, false, nullptr, nullptr, 1.0f, 1.0f,
        NiPoint3_UNIT_X, NiPoint3_UNIT_Y);
}
}   // namespace ns_NiPSysPlanarCollider_CreateObject
