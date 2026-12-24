// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141ed4e60
namespace ns_hkbExtractRagdollPoseModifier_ctor_void {
typedef short hkInt16;
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
	hkbExtractRagdollPoseModifier();

	hkInt16 m_poseMatchingBone0;
	hkInt16 m_poseMatchingBone1;
	hkInt16 m_poseMatchingBone2;
	hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4e60
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier() :
	hkbModifier(HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER),
	m_poseMatchingBone0(-1),
	m_poseMatchingBone1(-1),
	m_poseMatchingBone2(-1),
	m_enableComputeWorldFromModel(false)
{
}
}   // namespace ns_hkbExtractRagdollPoseModifier_ctor_void

// @f4 0x141ed4eb0
namespace ns_hkbExtractRagdollPoseModifier_ctor_hkbExtractRagdollPoseModifier {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbExtractRagdollPoseModifier_vftable[];
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbExtractRagdollPoseModifier_ctor_hkbExtractRagdollPoseModifier(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor_hkbNode(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = hkbExtractRagdollPoseModifier_vftable;
    apArg1->m58 = apArg2->m58;
    apArg1->m5a = apArg2->m5a;
    apArg1->m5c = apArg2->m5c;
    apArg1->m5e = apArg2->m5e;
    return apArg1;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_ctor_hkbExtractRagdollPoseModifier

// @f4 0x141ed4f20
namespace ns_hkbExtractRagdollPoseModifier_isValid {
class hkbCharacter;
class hkbNodeInfo;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4f20
bool hkbExtractRagdollPoseModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (m_enableComputeWorldFromModel || (bindingSet && bindingSet->findBindingByMemberPath("enableComputeWorldFromModel")))
    {
        const bool bone0Set = (m_poseMatchingBone0 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone0"));
        const bool bone1Set = (m_poseMatchingBone1 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone1"));
        const bool bone2Set = (m_poseMatchingBone2 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone2"));
        const int numBonesSet = int(bone0Set) + int(bone1Set) + int(bone2Set);
        if (numBonesSet > 0)
        {
            if (numBonesSet < 3)
            {
                errorString = "You must specify all three pose matching bones.";
                return false;
            }
            if ((m_poseMatchingBone0 != -1 && m_poseMatchingBone0 == m_poseMatchingBone1) ||
                (m_poseMatchingBone1 != -1 && m_poseMatchingBone1 == m_poseMatchingBone2) ||
                (m_poseMatchingBone2 != -1 && m_poseMatchingBone2 == m_poseMatchingBone0))
            {
                errorString = "Each pose matching bone must be unique.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_isValid
