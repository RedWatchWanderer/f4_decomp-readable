// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141da54c0
namespace ns_hknpWorld_clearAllPropertiesFromBody {
// src: PC_PDB_2019 0x141da54c0

struct hknpBodyIdBaseDiscriminant;

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hknpBodyManager
{
public:
    unsigned char m_pad[0xc8];
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

class hknpThreadSafetyCheck
{
public:
    unsigned char m_pad[0x40];
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }
    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

void hknpWorld::clearAllPropertiesFromBody(hknpBodyId bodyId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpWorld_clearAllPropertiesFromBody
