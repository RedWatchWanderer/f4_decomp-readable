// Functions of gamebryo/corelibs/nimain/NiObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b94b00  gamebryo/corelibs/nimain/NiObject.cpp:130

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* map);
void BSTScatterTableBase_dtor_NiObject_bool_256(void* map);

extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256.
struct HashTableA
{
    HashTableA() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), pTable(0) {}
    ~HashTableA() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t* pTerminator;
    uint64_t unk18;
    void* pTable;
};

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_bool_256.
struct HashTableB
{
    HashTableB() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), pTable(0) {}
    ~HashTableB() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t* pTerminator;
    uint64_t unk18;
    void* pTable;
};

struct RequestData
{
    RequestData()
        : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter), Scale_x(NiPoint3_UNIT_ALL), Scale_y(NiPoint3_UNIT_ALL_y),
          Scale_z(NiPoint3_UNIT_ALL_z)
    {
    }

    uint64_t unk00;
    HashTableA unk08;
    uint64_t unk30;
    HashTableB unk38;
    uint32_t m_eCopyType;
    uint8_t m_cAppendChar;
    float Scale_x;
    float Scale_y;
    float Scale_z;
};

struct NiObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void* CreateClone(RequestData& data);
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone(RequestData& data);
    void* Clone();
};

void* NiObject::Clone()
{
    RequestData kCloning;
    void* result = CreateClone(kCloning);
    ProcessClone(kCloning);
    return result;
}
