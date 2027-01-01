// Functions of gamebryo/corelibs/nianimation/NiStepColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c50840  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:46

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiColorA
{
public:
    float r; float g; float b; float a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;
    NiColorKey() : NiAnimationKey(), m_Color() {}
};

class NiStepColorKey : public NiColorKey
{
public:
    // no user-provided ctor: implicit default ctor calls base
    static void* operator new[](size_t uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c50840
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
};

NiAnimationKey* NiStepColorKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepColorKey[uiNumKeys];
}
