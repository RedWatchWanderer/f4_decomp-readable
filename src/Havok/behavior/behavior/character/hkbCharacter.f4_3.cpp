// Functions of Havok/behavior/behavior/character/hkbCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14187fb50
namespace ns_hkbCharacter_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned long long m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    void* m_setup;
    void* m_behaviorGraph;
    void* m_projectData;
    void* m_animationBindingSet;
    void* m_spatialQueryInterface;
    void* m_world;
    hkArray<void*> m_boneAttachments;
    void* m_eventQueue;
    void* m_characterLuaState;
    void* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 0x14187fb50
hkbCharacter::hkbCharacter(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    m_ragdollInterface = nullptr;
    m_aiControlDriver = nullptr;
    m_animationBindingSet = nullptr;
    if (flag.m_finishing)
    {
        if (m_capabilities == -1)
        {
            setCapabilities(0x7f);
        }
        else if (m_effectiveCapabilities == -1)
        {
            setCapabilities(m_capabilities);
        }
    }
}
}   // namespace ns_hkbCharacter_ctor_hkFinishLoadedObjectFlag

// @f4 0x141880380
namespace ns_hkaBoneAttachment_dtor {
class hkStringPtr
{
public:
    ~hkStringPtr();     // hkStringPtr::~hkStringPtr
    const char* m_stringAndFlag;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkRefVariant
{
public:
    ~hkRefVariant()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkReferencedObject* m_pntr;
};

struct __declspec(align(16)) hkMatrix4f
{
    float m_col[16];
};

class __declspec(novtable) hkaBoneAttachment : public hkReferencedObject
{
public:
    virtual ~hkaBoneAttachment();

    hkStringPtr m_originalSkeletonName;     // 0x10
    hkMatrix4f m_boneFromAttachment;        // 0x20
    hkRefVariant m_attachment;              // 0x60
    hkStringPtr m_name;                     // 0x68
    short m_boneIndex;                      // 0x70
};

// src: PC_PDB_2019 0x141880380
hkaBoneAttachment::~hkaBoneAttachment()
{
}
}   // namespace ns_hkaBoneAttachment_dtor
