// Functions of Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141dea690
namespace ns_finishLoadedObjecthkbAuxiliaryNodeInfo {
// src: REASONED 0x141dea690

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbAuxiliaryNodeInfo
{
public:
    virtual ~hkbAuxiliaryNodeInfo();

    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbAuxiliaryNodeInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace ns_finishLoadedObjecthkbAuxiliaryNodeInfo

// @f4 0x141deaaa0
namespace ns_finishLoadedObjecthkbEventRaisedInfo {
// src: REASONED 0x141deaaa0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbEventRaisedInfo
{
public:
    virtual ~hkbEventRaisedInfo();

    hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbEventRaisedInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbEventRaisedInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace ns_finishLoadedObjecthkbEventRaisedInfo
