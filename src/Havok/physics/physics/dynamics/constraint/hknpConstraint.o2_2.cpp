// Functions of Havok/physics/physics/dynamics/constraint/hknpConstraint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141760fd0
namespace ns_hknpConstraint_initImmediate_hknpBodyId_hknpBodyId_hkpConstraintData {
class hkpConstraintAtom;
class hkpConstraintRuntime;

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hkpConstraintInfo
{
public:
    int m_maxSizeOfSchema;    // 00
    int m_sizeOfSchemas;      // 04
    int m_numSolverResults;   // 08
    int m_numSolverElemTemps; // 0c
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13
    };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() { m_extraSchemaSize = 0; }

        hkpConstraintAtom* m_atoms; // 10
        hkUint32 m_sizeOfAllAtoms;  // 18
        hkUint32 m_extraSchemaSize; // 1c
    };

    virtual int getType() const;                                  // 20
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const; // 28
    virtual hkBool isValid() const;                               // 30
    virtual void getRuntimeInfo(hkBool wantRuntime, void* infoOut) const; // 38
    virtual void addInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 40
    virtual void removeInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 48
    virtual void buildJacobian(const void* in, void* out);        // 50
    virtual hkBool isBuildJacobianCallbackRequired() const;       // 58
    virtual void buildJacobianCallback(const void* in, const void* out); // 60
    virtual void setSolvingMethod(int method);                    // 68
    virtual int setInertiaStabilizationFactor(float factor);      // 70
    virtual int getInertiaStabilizationFactor(float& factorOut) const; // 78
    virtual void setMaximumLinearImpulse(float maxImpulse);       // 80
    virtual void setMaximumAngularImpulse(float maxImpulse);      // 88
    virtual void setBreachImpulse(float breachImpulse);           // 90
    virtual float getMaximumLinearImpulse() const;                // 98
    virtual float getMaximumAngularImpulse() const;               // a0
    virtual float getBreachImpulse() const;                       // a8
    virtual void setBodyToNotify(int bodyIdx);                    // b0
    virtual unsigned char getNotifiedBodyIndex() const;           // b8
    virtual hkpConstraintData* getWrappedConstraintData() const;  // c0

    hkUlong m_userData; // 10
};

class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_IMMEDIATE = 2
    };

    void initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;                  // 00
    hknpBodyId m_bodyIdB;                  // 04
    hkRefPtr<hkpConstraintData> m_data;    // 08
    hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> m_id;                        // 10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId;    // 14
    hkFlags<FlagsEnum, unsigned char> m_flags;                                                // 16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type;                          // 17
    const hkpConstraintAtom* m_atoms;      // 18
    unsigned short m_sizeOfAtoms;          // 20
    unsigned short m_sizeOfSchemas;        // 22
    unsigned char m_numSolverResults;      // 24
    unsigned char m_numSolverElemTemps;    // 25
    unsigned short m_runtimeSize;          // 26
    hkpConstraintRuntime* m_runtime;       // 28
    hkUint64 m_userData;                   // 30
};

// src: PC_PDB_2019 0x141760fd0
void hknpConstraint::initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hknpBodyId idB = bodyIdB;
    hknpBodyId idA = bodyIdA;
    m_data = data;
    m_bodyIdA = idA;
    m_bodyIdB = idB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getWrappedConstraintData()->getType());
    }
    else
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getType());
    }

    m_sizeOfAtoms = static_cast<unsigned short>(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = static_cast<unsigned short>(info.m_sizeOfSchemas + info.m_extraSchemaSize);
    m_numSolverElemTemps = static_cast<unsigned char>(info.m_numSolverElemTemps);
    m_id = m_id.invalid();
    m_immediateId = m_immediateId.invalid();
    m_numSolverResults = 0;
    m_runtimeSize = 0;
    m_runtime = 0;
    m_flags.setAll(IS_IMMEDIATE);
}
}   // namespace ns_hknpConstraint_initImmediate_hknpBodyId_hknpBodyId_hkpConstraintData
