// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d90130
namespace ns_bhkUtilFunctions_lambda_b4a1bce6_operator_call {
struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccess
{
public:
    explicit hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    unsigned char pad64[4];
    int m_motionId;
    unsigned char pad6C[0x24];
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    unsigned char pad10[0x10];
    hkHalf m_inverseInertiaAndMass[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char pad2C[0x54];

    hkSimdFloat32 getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4, HK_IO_NATIVE_ALIGNED>(m_inverseInertiaAndMass);
        const hkSimdFloat32 invMass = inverseInertiaAndMass.getComponent<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
        return mass;
    }
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& getMotion(int id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motions[id];
    }

private:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0xB8];
    hknpMotion* m_motions;
    unsigned char padE8[0x5A8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
    bool IsTrigger() const;
};

extern "C" hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject*);

struct lambda_b4a1bce699ae2103dfbf5a0517b8dc94
{
    float& totalMass;
    hkVector4f& centerOfMass;

    int operator()(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x141d90130
int lambda_b4a1bce699ae2103dfbf5a0517b8dc94::operator()(bhkNPCollisionObject* apColObj) const
{
    hknpBSWorld* world = bhkNPCollisionObject_GetWorld(apColObj);
    if (world && !apColObj->IsTrigger()) {
        const hknpBody& body = world->getBody(apColObj->GetBodyId());
        const hknpMotion& motion = world->getMotion(body.m_motionId);
        if (motion.m_firstAttachedBodyId.m_value == body.m_id.m_value) {
            const hkSimdFloat32 mass = motion.getMass();
            const hkReal fMass = mass.getReal();
            const hkVector4f motionCenter = motion.m_centerOfMass;
            const hkReal fTotal = fMass + totalMass;
            totalMass = fTotal;
            hkReal fFraction = 0.0f;
            if (fTotal != 0.0f)
                fFraction = fMass / fTotal;
            const hkSimdFloat32 weightS(fFraction);
            const __m128 weight = weightS.m_real;
            const __m128 currentCenter = centerOfMass.m_quad;
            const __m128 delta = _mm_sub_ps(motionCenter.m_quad, currentCenter);
            centerOfMass.m_quad = _mm_add_ps(_mm_mul_ps(delta, weight), currentCenter);
        }
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_b4a1bce6_operator_call

// @f4 0x141d91060
namespace ns_GetDirectionUp_lambda_51162b4a {
// True when the named object under `root` (or `root` itself when no name is given or nothing has that name) has a
// positive value at +0x88. Looks the name up with the node's virtual GetObjectByName (slot 46). Real names unknown.

// src: symbol map (BSFixedString constructor and destructor are bound)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (NiAVObject)
class LocalNiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual LocalNiAVObject* GetObjectByName(const BSFixedString& name) throw();   // slot 46

    char unk08[0x88 - 0x08];
    float unk88;   // 88
};

struct Query
{
    bool IsPositive(LocalNiAVObject* root, const char* name) throw();
};

bool Query::IsPositive(LocalNiAVObject* root, const char* name) throw()
{
    if (root) {
        LocalNiAVObject* object;
        if (name) {
            object = root->GetObjectByName(BSFixedString(name));
            if (!object)
                object = root;
        } else {
            object = root;
        }
        if (object->unk88 > 0.0f)
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_GetDirectionUp_lambda_51162b4a

// @f4 0x141d910d0
namespace ns_GetDirectionUp_lambda_bbfe5385 {
class Str_BSFixedString_dtor;
Str_BSFixedString_dtor* BSFixedString_ctor_char(Str_BSFixedString_dtor* self, const char* s) throw();
class Str_BSFixedString_dtor
{
public:
    const char* data;
};

void BSFixedString_dtor(Str_BSFixedString_dtor* self) throw();

class Node
{
public:
    char pad[0x98];
    float value;    // 0x98
};

class Obj
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual Node* Lookup(Str_BSFixedString_dtor* name) throw();   // slot 46
};

bool GetDirectionUp_lambda_bbfe5385(void* self, Obj* obj, const char* name)
{
    bool result = false;
    if (obj)
    {
        Node* node;
        if (name)
        {
            Str_BSFixedString_dtor tmp;
            node = obj->Lookup(BSFixedString_ctor_char(&tmp, name));
            BSFixedString_dtor(&tmp);
            if (!node)
                node = (Node*)obj;
        }
        else
            node = (Node*)obj;
        result = 0.0f < node->value;
    }
    return result;
}
}   // namespace ns_GetDirectionUp_lambda_bbfe5385
