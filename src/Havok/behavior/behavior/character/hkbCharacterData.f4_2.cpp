// Functions of Havok/behavior/behavior/character/hkbCharacterData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14198e1a0
namespace ns_hkbCharacterControllerSetup_dtor {
// src: PC_PDB_2019 0x14198e1a0

// Havok string pointer: the destructor is out of line in the engine.
class hkStringPtr
{
public:
    ~hkStringPtr();

    void* m_stringAndFlag;
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The rigid body half of the controller setup; only its string member needs
// destroying.
class hkbRigidBodySetup
{
public:
    unsigned int m_type;             // 0x00
    unsigned char m_ragdollBodies;   // 0x04
    unsigned short m_flags;          // 0x06
    float m_mass;                    // 0x08
    float m_friction;                // 0x0c
    hkStringPtr m_collisionFilter;   // 0x10
    unsigned char m_simulationType;  // 0x18
};

class hkbCharacterControllerSetup
{
public:
    ~hkbCharacterControllerSetup();

    hkbRigidBodySetup m_rigidBodySetup;                 // 0x00
    hkRefPtr<hkReferencedObject> m_controllerCinfo;     // 0x20
};

hkbCharacterControllerSetup::~hkbCharacterControllerSetup()
{
}
}   // namespace ns_hkbCharacterControllerSetup_dtor
