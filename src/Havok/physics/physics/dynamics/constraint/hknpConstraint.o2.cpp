// Functions of Havok/physics/physics/dynamics/constraint/hknpConstraint in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141761120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraint_initImmediateExportable {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

struct hkpConstraintAtom;
class hkpConstraintRuntime;

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { CONSTRAINT_TYPE_BREAKABLE = 12, CONSTRAINT_TYPE_MALLEABLE = 13 };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaSize(0) {}
        const hkpConstraintAtom* m_atoms;
        hkUint32 m_sizeOfAllAtoms;
        hkUint32 m_extraSchemaSize;
    };

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual hkpConstraintData* getWrappedConstraintData() const;

    hkUint64 m_userData;
};

class hknpConstraint
{
public:
    void initImmediateExportable(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    void _initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    __forceinline void initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<hkUint8, hkUint8> m_flags;
    hkEnum<hkpConstraintData::ConstraintType, hkUint8> m_type;
    const hkpConstraintAtom* m_atoms;
    hkUint16 m_sizeOfAtoms;
    hkUint16 m_sizeOfSchemas;
    hkUint8 m_numSolverResults;
    hkUint8 m_numSolverElemTemps;
    hkUint16 m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    hkUint64 m_userData;
};

__forceinline void hknpConstraint::initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    int type;
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        type = data->getWrappedConstraintData()->getType();
    }
    else
    {
        type = data->getType();
    }
    m_type = hkpConstraintData::ConstraintType(type);
    m_sizeOfAtoms = hkUint16(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = hkUint16(info.m_extraSchemaSize + info.m_sizeOfSchemas);
    m_numSolverElemTemps = hkUint8(info.m_numSolverElemTemps);
}

// src: PC_PDB_2019 0x141761120
void hknpConstraint::initImmediateExportable(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpImmediateConstraintId immId)
{
    initCommon(bodyIdA, bodyIdB, data);
    m_id = hknpConstraintId::invalid();
    m_immediateId = immId;
    m_numSolverResults = 0;
    m_runtimeSize = 0;
    m_flags = 3;
    m_runtime = reinterpret_cast<hkpConstraintRuntime*>(1);
}
}   // namespace ns_hknpConstraint_initImmediateExportable
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141761400
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraint_initImmediate_hknpConstraint {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

struct hkpConstraintAtom;
class hkpConstraintRuntime;

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { CONSTRAINT_TYPE_BREAKABLE = 12, CONSTRAINT_TYPE_MALLEABLE = 13 };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaSize(0) {}
        const hkpConstraintAtom* m_atoms;
        hkUint32 m_sizeOfAllAtoms;
        hkUint32 m_extraSchemaSize;
    };

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual hkpConstraintData* getWrappedConstraintData() const;

    hkUint64 m_userData;
};

class hknpConstraint
{
public:
    void _initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    __forceinline void initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<hkUint8, hkUint8> m_flags;
    hkEnum<hkpConstraintData::ConstraintType, hkUint8> m_type;
    const hkpConstraintAtom* m_atoms;
    hkUint16 m_sizeOfAtoms;
    hkUint16 m_sizeOfSchemas;
    hkUint8 m_numSolverResults;
    hkUint8 m_numSolverElemTemps;
    hkUint16 m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    hkUint64 m_userData;
};

__forceinline void hknpConstraint::initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    int type;
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        type = data->getWrappedConstraintData()->getType();
    }
    else
    {
        type = data->getType();
    }
    m_type = hkpConstraintData::ConstraintType(type);
    m_sizeOfAtoms = hkUint16(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = hkUint16(info.m_extraSchemaSize + info.m_sizeOfSchemas);
    m_numSolverElemTemps = hkUint8(info.m_numSolverElemTemps);
}

// src: PC_PDB_2019 0x141761400
void hknpConstraint::_initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpImmediateConstraintId immId)
{
    initCommon(bodyIdA, bodyIdB, data);
    m_id = hknpConstraintId::invalid();
    m_immediateId = immId;
}
}   // namespace ns_hknpConstraint_initImmediate_hknpConstraint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
