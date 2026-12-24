// Functions of gamebryo/corelibs/nianimation/NiPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c428b0
namespace ns_NiPoint3Interpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

    void AssignFrom(const NiPointer& other)
    {
        T* old = m_ptr;
        T* fresh = other.m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
    }

private:
    T* m_ptr;
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_padding[24 - 16];
};

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x, y, z;
};

class NiPosData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = NiInterpolator_INVALID_POINT3;
        m_kPoint3Value.y = NiInterpolator_INVALID_POINT3_y;
        m_kPoint3Value.z = NiInterpolator_INVALID_POINT3_z;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c428b0
NiObject* NiPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiPoint3Interpolator* clone = new NiPoint3Interpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kPoint3Value = m_kPoint3Value;
    clone->m_spPoint3Data.AssignFrom(m_spPoint3Data);
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace ns_NiPoint3Interpolator_CreateClone

// @f4 0x141c43170
namespace ns_NiPoint3Interpolator_GetSequenceInterpolator {
// src: PC_PDB_2019 0x141c43170 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member); the assignment takes the new object, stores it, then releases the old one, as the game
// does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base, GetSequenceData and its parameters)
class NiPosData : public NiRefObject
{
public:
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiPosData>& aspPosData);
};

// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetPoint3Data, GetSequenceInterpolator and its parameters, the local)
class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    void SetPoint3Data(NiPosData* pkPoint3Data) { m_spPoint3Data = pkPoint3Data; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x10];
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the position keys in
// that range.
NiInterpolator* NiPoint3Interpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiPoint3Interpolator* sequenceInterpolator =
        static_cast<NiPoint3Interpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spPoint3Data && sequenceInterpolator)
    {
        NiPointer<NiPosData> spnewPoint3Data;
        m_spPoint3Data->GetSequenceData(aStartTime, aEndTime, spnewPoint3Data);
        sequenceInterpolator->SetPoint3Data(spnewPoint3Data);
        sequenceInterpolator->m_uiLastIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace ns_NiPoint3Interpolator_GetSequenceInterpolator
