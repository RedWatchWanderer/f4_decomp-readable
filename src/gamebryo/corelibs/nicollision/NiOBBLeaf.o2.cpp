// Functions of gamebryo/corelibs/nicollision/NiOBBLeaf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x141c05b50
namespace ns_NiOBBLeaf_TestCollision {
struct Bounds
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int NiOBBox_TestIntersection_NiOBBox(Bounds* other);
    void NiOBBox_Transform(void* p);
};

struct CollisionNode
{
    virtual bool vfn0();
    virtual bool vfn1();
    virtual bool vfn2(void* a, void* b, void* c, unsigned d, unsigned e, int f, int g);
    Bounds sub;
    void* unk80;
    void* unk84;
    int unk88;
    bool S_try(void* p, void* a2, void* a3, unsigned a4, unsigned n, int k1, int k2)
    {
        return vfn2(p, a2, a3, a4, n, k1, k2);
    }
    bool NiOBBLeaf_TestCollision(CollisionNode* other, unsigned char* a2, unsigned char* a3, unsigned a4, unsigned count, int k1,
                      int k2);
};

bool CollisionNode::NiOBBLeaf_TestCollision(CollisionNode* other, unsigned char* pDataA, unsigned char* pDataB, unsigned a4,

                                  unsigned count, int k1, int k2)

{

    if (k1 != unk88)

    {

        sub.NiOBBox_Transform(pDataA + 0x70);

        unk88 = k1;

    }

    if (k2 != other->unk88)

    {

        other->sub.NiOBBox_Transform(pDataB + 0x70);

        other->unk88 = k2;

    }

    if (!sub.NiOBBox_TestIntersection_NiOBBox(&other->sub))

        return false;

    if (other->vfn1() || count == 0 || (!other->unk80 && !other->unk84))

        return true;

    return S_try(other->unk80, pDataA, pDataB, a4, count - 1, k1, k2) ||

           S_try(other->unk84, pDataA, pDataB, a4, count - 1, k1, k2);

}
}   // namespace ns_NiOBBLeaf_TestCollision

// @f4 0x141c05ca0
namespace ns_NiOBBLeaf_FindCollisions {
struct Transform;
struct Body {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    Transform* unused;
};
struct Bounds {
    float field00;
    float field04;
    float field08;
    float field0c;
    float field10;
    float field14;
    float field18;
    float field1c;
    float field20;
    float field24;
    float field28;
    float field2c;
    float field30;
    float field34;
    float field38;
    float field3c;
    float field40;
    float field44;
    float field48;
    float field4c;
    float field50;
    float field54;
    float field58;
    float field5c;
    float field60;
    float field64;
    float field68;
    float field6c;
    float field70;
    float field74;
    float field78;
    float field7c;
    void NiOBBox_Transform(const Transform& transform);
    int NiOBBox_TestIntersection_NiOBBox(const Bounds& other);
};
struct Node {
    virtual void slot0();
    virtual bool isLeaf();
    virtual void slot2();
    virtual int NiOBBLeaf_FindCollisions(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9);
    int NiOBBLeaf_FaceFaceCollision(Node*,void*,void*,Body*,Body*,void*);
    int NiOBBNode_BoxBoxCollision(Node*,void*,void*,Body*,Body*,void*);
    Bounds bounds;
    Node* childA;
    Node* childB;
    int stamp;
};
int Node::NiOBBLeaf_FindCollisions(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9)
{
    if(stampA!=stamp) {bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&bodyA->unused));stamp=stampA;}
    if(stampB!=other->stamp) {other->bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&bodyB->unused));other->stamp=stampB;}
    if(!bounds.NiOBBox_TestIntersection_NiOBBox(other->bounds))return 0;
    if(!other->isLeaf()) {
        if(depth && (other->childA || other->childB)) {
            int result=NiOBBLeaf_FindCollisions(other->childA,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            result=NiOBBLeaf_FindCollisions(other->childB,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            return 0;
        }
        return NiOBBNode_BoxBoxCollision(other,a1,a2,bodyA,bodyB,a9);
    }
    if(a5<0 && depth<0)return NiOBBLeaf_FaceFaceCollision(other,a1,a2,bodyA,bodyB,a9);
    return NiOBBNode_BoxBoxCollision(other,a1,a2,bodyA,bodyB,a9);
}
}   // namespace ns_NiOBBLeaf_FindCollisions

// @f4 0x141c060f0
namespace ns_NiOBBLeaf_ComputeBarycenter {
// src: PC_PDB_2019 0x141c060f0 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, the difference, operator-=, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (ComputeBarycenter and its parameters)
class NiOBBLeaf
{
public:
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter);
};

// The barycentric coordinates of p, a point in the plane of the triangle v0 v1 v2: the least-squares solution over the
// two edges from v2, with the third weight completing the sum to one.
void NiOBBLeaf::ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter)
{
    NiPoint3 firstEdge = v0 - v2;
    NiPoint3 secondEdge = v1 - v2;
    NiPoint3 toPoint = p - v2;

    float firstSquared = firstEdge * firstEdge;
    float edgeProduct = firstEdge * secondEdge;
    float secondSquared = secondEdge * secondEdge;
    float alongFirst = toPoint * firstEdge;
    float alongSecond = toPoint * secondEdge;
    float inverseDeterminant = 1.0f / (firstSquared * secondSquared - edgeProduct * edgeProduct);

    pCenter[0] = inverseDeterminant * (secondSquared * alongFirst - edgeProduct * alongSecond);
    pCenter[1] = inverseDeterminant * (firstSquared * alongSecond - edgeProduct * alongFirst);
    pCenter[2] = 1.0f - pCenter[0] - pCenter[1];
}
}   // namespace ns_NiOBBLeaf_ComputeBarycenter
