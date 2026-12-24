// Functions of Havok/physics/physics/dynamics/constraint/hknpConstraint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141761270
namespace ns_hkAllocateChunk_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_char(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkAllocateChunk_char

// @f4 0x1417612e0
namespace ns_hknpConstraint_initCommon {
// src: PC_PDB_2019 0x1417612e0

struct hkpConstraintAtom;

// hknpBodyId: hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
typedef struct { unsigned int m_value; } hknpBodyId;

// hkpConstraintData::ConstraintInfo
struct hkpConstraintInfo
{
    int                      m_maxSizeOfSchema;    // 0x00
    int                      m_sizeOfSchemas;      // 0x04
    int                      m_numSolverResults;   // 0x08
    int                      m_numSolverElemTemps; // 0x0c
    const hkpConstraintAtom* m_atoms;              // 0x10
    int                      m_sizeOfAtoms;        // 0x18
    int                      m_sizeOfRuntime;      // 0x1c
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALL_AND_SOCKET = 0,
        CONSTRAINT_TYPE_WHEEL           = 1,
        CONSTRAINT_TYPE_LIMITED_HINGE   = 2,
        CONSTRAINT_TYPE_RAGDOLL         = 7,
        CONSTRAINT_TYPE_FIXED           = 8,
        CONSTRAINT_TYPE_STIFF_SPRING    = 9,
        CONSTRAINT_TYPE_POINT_TO_PLANE  = 10,
        CONSTRAINT_TYPE_HINGE           = 11,
        CONSTRAINT_TYPE_PRISMATIC       = 12,
        CONSTRAINT_TYPE_PULLEY          = 13
    };

    virtual int getType() const;                                // +0x20
    virtual void getConstraintInfo(hkpConstraintInfo& info) const; // +0x28
    virtual bool isValid() const;                               // +0x30
    virtual void setBreachImpulse(float v);                     // +0x38
    virtual void setMaximumAngularImpulse(float v);             // +0x40
    virtual void setBodyToNotify(int index);                    // +0x48
    virtual float getMaximumLinearImpulse() const;              // +0x50
    virtual float getMaximumPointImpulse() const;               // +0x58
    virtual float getBreachImpulse() const;                     // +0x60
    virtual void  setMinimumPointImpulse(float v);              // +0x68
    virtual unsigned char getNotifiedBodyIndex() const;         // +0x70
    virtual void  setSolvingMethod(int method);                 // +0x78
    virtual void  setInertiaStabilizationFactor(float v);       // +0x80
    virtual void  getInertiaStabilizationFactor(float& v) const; // +0x88
    virtual void  getRuntimeInfo(bool, void* info) const;       // +0x90
    virtual void* getSolverResults(void* runtime) const;        // +0x98
    virtual void  addInstance(void* runtime, int n) const;      // +0xa0
    virtual void  buildJacobian(void* in, void* out);           // +0xa8
    virtual bool  isBuildJacobianCallbackRequired() const;      // +0xb0
    virtual void  buildJacobianCallback(const void* in, const void* out); // +0xb8

    unsigned __int64 m_userData;                                // +0x10
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraint() const;    // +0xc0

    hkRefPtr<hkpConstraintData> m_wrappedConstraintData;        // +0x18
};

class hknpConstraint
{
private:
    void _initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    unsigned int                m_id;                   // 0x10
    unsigned short              m_immediateId;          // 0x14
    unsigned char               m_flags;                // 0x16
    unsigned char               m_type;                 // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    void*                       m_runtime;              // 0x28
    unsigned __int64            m_userData;             // 0x30
};

void hknpConstraint::_initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hkpConstraintInfo constraintInfo;

    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    constraintInfo.m_sizeOfRuntime = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PULLEY)
    {
        m_type = (unsigned char)((const hkpWrappedConstraintData*)data)->getWrappedConstraint()->getType();
    }
    else
    {
        m_type = (unsigned char)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.m_sizeOfAtoms;

    // m_sizeOfSchemas holds the schema size plus the runtime size
    unsigned short schemas = (unsigned short)constraintInfo.m_sizeOfRuntime;
    schemas += (unsigned short)constraintInfo.m_sizeOfSchemas;
    m_sizeOfSchemas = schemas;

    m_numSolverElemTemps = (unsigned char)constraintInfo.m_numSolverElemTemps;
}
}   // namespace ns_hknpConstraint_initCommon

// @f4 0x141761540
namespace ns_hknpConstraint_initPermanent {
// src: PC_PDB_2019 0x141761540

struct hkpConstraintRuntime;

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hkpConstraintInfo
{
    int uiUnknown00;
    int sizeOfSchemas;
    int uiUnknown08;
    int numSolverElemTemps;
};

class hkpSolverResults;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintAtom { enum SolvingMethod; };

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { kTypeBreakable = 12, kTypeMalleable = 13 };  // reasoned: hknpBreakable/MalleableConstraintData wrap a constraint
    struct ConstraintInfo : hkpConstraintInfo
    {
        const hkpConstraintAtom* atoms;
        int sizeOfAtoms;
        int extraSizeOfSchemas;
    };
    struct RuntimeInfo
    {
        int runtimeSize;
        int numSolverResults;
    };

    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(float);
    virtual hkResult getInertiaStabilizationFactor(float&) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn&, hkpConstraintQueryOut&);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* GetWrappedConstraintData() const;  // name inferred from SetWrappedConstraintData
};

class hknpConstraint
{
public:
    enum FlagsEnum;
private:
    void _initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    hknpConstraintId            m_id;                   // 0x10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId; // 0x14
    hkFlags<FlagsEnum, unsigned char> m_flags; // 0x16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type; // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    hkpConstraintRuntime*       m_runtime;              // 0x28
};

void hknpConstraint::_initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags)
{
    const hknpBodyId secondBody = bodyIdB;
    const hknpBodyId firstBody = bodyIdA;
    m_data = data;

    m_bodyIdA = firstBody;
    m_bodyIdB = secondBody;

    hkpConstraintData::ConstraintInfo constraintInfo;
    constraintInfo.extraSizeOfSchemas = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.atoms;

    if (data->getType() == hkpConstraintData::kTypeBreakable ||
        data->getType() == hkpConstraintData::kTypeMalleable)
    {
        m_type = (hkpConstraintData::ConstraintType)((const hkpWrappedConstraintData*)data)->GetWrappedConstraintData()->getType();
    }
    else
    {
        m_type = (hkpConstraintData::ConstraintType)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.sizeOfAtoms;
    m_sizeOfSchemas = static_cast<unsigned short>(constraintInfo.sizeOfSchemas + constraintInfo.extraSizeOfSchemas);
    m_numSolverElemTemps = (unsigned char)constraintInfo.numSolverElemTemps;

    m_id = id;
    m_immediateId = hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant>(0xffff);
    m_flags = hkFlags<FlagsEnum, unsigned char>(flags.get() & 0xfd);

    if (data->getType() == hkpConstraintData::kTypeBreakable)
        m_flags.orWith(0x81);

    hkpConstraintData::RuntimeInfo runtimeInfo;
    data->getRuntimeInfo((m_flags.get() & 1) != 0, runtimeInfo);

    const unsigned int runtimeSize = runtimeInfo.runtimeSize;
    m_numSolverResults = (unsigned char)runtimeInfo.numSolverResults;
    m_runtime = 0;

    if (runtimeSize)
    {
        m_runtime = static_cast<hkpConstraintRuntime*>(hkMemoryRouter::getInstance().heap().blockAlloc(runtimeSize));
        hkString::memSet4(m_runtime, 0, runtimeSize / 4);
    }

    m_runtimeSize = (unsigned short)runtimeSize;
}
}   // namespace ns_hknpConstraint_initPermanent
