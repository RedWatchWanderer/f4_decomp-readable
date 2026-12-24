// Functions of Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c2eb0
namespace ns_hknpRagdollUtils_createSkeletonFromPhysicsSystem {
class hkLocalFrame;
class hknpShape;
struct hknpBodyCinfo {
    const hknpShape* m_shape;
    unsigned m_reservedBodyId, m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo, m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};

struct hknpConstraintCinfo {
    const void* m_constraintData;
    unsigned m_bodyA, m_bodyB;
    unsigned char m_flags;
};
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpMotionCinfo;

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    hkaBone() : m_lockTranslation(false) {}
};

class hkaSkeleton : public hkReferencedObject {
public:
    __forceinline hkaSkeleton() {}
    virtual ~hkaSkeleton();
    virtual const hkClass* getClassType() const;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    struct LocalFrameOnBone { hkLocalFrame* m_localFrame; short m_boneIndex; };
    struct Partition { hkStringPtr m_name; short m_startBoneIndex, m_numBones; };
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

namespace hknpRagdollUtils {
// src: symbol map
hkaSkeleton* createSkeletonFromPhysicsSystem(const hknpPhysicsSystemData* system) {
    hkaSkeleton* skeleton = new hkaSkeleton;
    for (int i = 0; i < system->m_constraintCinfos.getSize() + 1; ++i) {
        hkUint16 parent = i == 0 ? hkUint16(-1) : hkUint16(system->m_constraintCinfos[i-1].m_bodyB);
        skeleton->m_parentIndices.expandOne() = parent;
        const hknpBodyCinfo& body = system->m_bodyCinfos[i];
        hkQsTransformf bodyTransform(hkQsTransformf::IDENTITY);
        bodyTransform.m_rotation = body.m_orientation;
        bodyTransform.m_translation = body.m_position;
        if (i == 0) {
            skeleton->m_referencePose.expandOne() = bodyTransform;
        } else {
            const hknpBodyCinfo& parentBody = system->m_bodyCinfos[parent];
            hkQsTransformf parentTransform(hkQsTransformf::IDENTITY);
            parentTransform.m_rotation = parentBody.m_orientation;
            parentTransform.m_translation = parentBody.m_position;
            skeleton->m_referencePose.expandOne().setMulInverseMul(parentTransform, bodyTransform);
        }
        hkaBone& bone = skeleton->m_bones.expandOne();
        bone.m_lockTranslation = (i != 0);
        bone.m_name = body.m_name;
    }
    skeleton->m_name = system->m_bodyCinfos[0].m_name;
    if (!skeleton->m_bones.getSize()) {
        skeleton->removeReference();
        skeleton = 0;
    }
    return skeleton;
}
}
}   // namespace ns_hknpRagdollUtils_createSkeletonFromPhysicsSystem

// @f4 0x1419c3930
namespace ns_hknpRagdollUtils_ConstraintTree_createConstraintTree {
struct hknpConstraintCinfo
{
    void* m_constraintData;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_pad10[8];
};

struct hknpBodyCinfo;

// hkError::messageAssert
int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<char> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<char> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

namespace hknpRagdollUtils
{
namespace
{
    struct ConstraintTreeNode
    {
        void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n)); }
        void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ConstraintTreeNode)); }

        int m_bodyId;
        hkArray<int> m_constraintIds;
        ConstraintTreeNode* m_parent;
        hkArray<ConstraintTreeNode*> m_children;
    };

    struct ConstraintTree
    {
        static ConstraintTreeNode* createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage);
    };

    // src: PC_PDB_2019 0x1419c3930
    ConstraintTreeNode* ConstraintTree::createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage)
    {
        hkArray<int> bodyToNodes;
        bodyToNodes.setSize(system->m_bodyCinfos.getSize(), -1);

        for (int i = 0; i < system->m_constraintCinfos.getSize(); ++i)
        {
            const hknpConstraintCinfo& cinfo = system->m_constraintCinfos[i];

            const int parentId = cinfo.m_bodyB;
            if (parentId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid parent body id in constraint. Cannot use world-attached body in a ragdoll.";
                hkError_messageWarning(0xabbae849, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x15c);
                return 0;
            }
            ConstraintTreeNode* parentNode;
            if (bodyToNodes[parentId] == -1)
            {
                parentNode = new ConstraintTreeNode;
                parentNode->m_bodyId = parentId;
                parentNode->m_parent = 0;
                treeStorage.pushBack(parentNode);
                bodyToNodes[parentId] = treeStorage.getSize() - 1;
            }
            else
            {
                parentNode = treeStorage[bodyToNodes[parentId]];
            }

            const int childId = cinfo.m_bodyA;
            if (childId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid child body id in constraint.";
                hkError_messageWarning(0xabbae850, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x172);
                return 0;
            }
            ConstraintTreeNode* childNode;
            if (bodyToNodes[childId] == -1)
            {
                childNode = new ConstraintTreeNode;
                childNode->m_bodyId = childId;
                treeStorage.pushBack(childNode);
                bodyToNodes[childId] = treeStorage.getSize() - 1;
            }
            else
            {
                childNode = treeStorage[bodyToNodes[childId]];
            }

            childNode->m_parent = parentNode;
            parentNode->m_children.pushBack(childNode);
            parentNode->m_constraintIds.pushBack(i);
        }

        int first = 0; // Q14: initialised ahead of the empty check
        if (bodyToNodes.getSize() == 0)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Empty constraint hierarchy in physics system.";
            hkError_messageWarning(0xabba5424, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x190);
            return 0;
        }

        for (; first < bodyToNodes.getSize(); ++first)
        {
            if (bodyToNodes[first] >= 0)
            {
                break;
            }
        }
        if (first >= bodyToNodes.getSize() || bodyToNodes[first] >= treeStorage.getSize())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid constraint hierarchy in physics system.";
            hkError_messageWarning(0xabba5425, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x19d);
            return 0;
        }

        ConstraintTreeNode* node = treeStorage[bodyToNodes[first]];
        hkArray<ConstraintTreeNode*> visitedNodes;
        while (node->m_parent)
        {
            node = node->m_parent;
            if (visitedNodes.indexOf(node) != -1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cyclic constraint graph detected while searching for root node.";
                hkError_messageWarning(0xabba6582, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x1a8);
                return 0;
            }
            visitedNodes.pushBack(node);
        }
        return node;
    }
}

// keeps the internal-linkage target emitted
void* g_createConstraintTree = (void*)&ConstraintTree::createConstraintTree;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTree_createConstraintTree
