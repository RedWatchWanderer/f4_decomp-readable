// Functions of Havok/behavior/behavior/utils/hkbSceneModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <Windows.h>

// @f4 0x1419b7f90
namespace ns_hkbAttachmentSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbAttachmentSceneModifier_vftable[];

Object* hkbAttachmentSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbAttachmentSceneModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbAttachmentSceneModifier_ctor

// @f4 0x1419b7fc0
namespace ns_hkbAttachmentSceneModifier_modify {
// src: PC_PDB_2019 0x1419b7fc0

template<class T>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

private:
    T *m_data;       // 0x00
    int m_size;      // 0x08
    int m_capacity;  // 0x0c
};

struct hkbSceneCharacters
{
public:
    int getNumCharacters() const
    {
        return m_characterInfos.getSize();
    }

private:
    __int64 m_characterOutputsKey;    // 0x00
    __int64 m_characterOutputsValue;  // 0x08
    hkArray<void *> m_characterInfos; // 0x10
};

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters &sceneCharacters, bool bSomething);
};

class hkbAttachmentSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters &sceneCharacters, float timestep);

private:
    __int64 m_unknown08;                       // 0x08
    hkbAttachmentManager *m_attachmentManager; // 0x10
};

void hkbAttachmentSceneModifier::modify(hkbSceneCharacters &sceneCharacters, float timestep)
{
    if (m_attachmentManager && timestep > 0.0f && sceneCharacters.getNumCharacters() > 0)
        return m_attachmentManager->update(timestep, sceneCharacters, false);
}
}   // namespace ns_hkbAttachmentSceneModifier_modify

// @f4 0x1419b7ff0
namespace ns_hkbAttachmentFixupSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbAttachmentFixupSceneModifier_vftable[];

Object* hkbAttachmentFixupSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbAttachmentFixupSceneModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_ctor
