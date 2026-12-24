// Functions of gamebryo/corelibs/nicollision/NiOBBNode in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141c03560
namespace ns_NiOBBNode_dtor {
class DispatchInterface_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_42 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char NiOBBNode_vftable[];

uint64_t NiOBBNode_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiOBBNode_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    if (value2 == 0) {
        return reinterpret_cast<uintptr_t>(NiOBBNode_vftable);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_27*>(value2)->Invoke(1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (value5 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_42*>(value5)->Invoke(1);
}
}   // namespace ns_NiOBBNode_dtor

// @f4 0x141c035d0
namespace ns_NiOBBNode_TestCollision {
struct SceneData
{
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    uintptr_t unk58;
    uintptr_t unk60;
    uintptr_t unk68;
    uintptr_t unk70;
};

struct OBBContext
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

    void NiOBBox_Transform(void* detail);
    int NiOBBox_TestIntersection(void* other);
};

struct OBBNode
{
    virtual void Slot00();
    virtual bool IsTerminalNode();
    virtual bool CompareTreeRecursive(OBBNode* other, SceneData* a2, SceneData* a3, int depthA, int depthB, int idA, int idB);

    OBBContext context;
    OBBNode* leftChild;
    OBBNode* rightChild;
    int cachedId;
};

// Recursively compares this node's context with another node's, refreshing cached ids, and descends into child nodes up to the given depths.
// src: New Vegas NiOBBNode recursive comparison twin.
bool OBBNode::CompareTreeRecursive(OBBNode* other, SceneData* apThisData, SceneData* apOtherData, int depthA, int depthB, int idA,
                                  int idB)
{
    if (!other)
        return false;

    if (idA != this->cachedId)
    {
        this->context.NiOBBox_Transform(&apThisData->unk70);
        this->cachedId = idA;
    }

    if (idB != other->cachedId)
    {
        other->context.NiOBBox_Transform(&apOtherData->unk70);
        other->cachedId = idB;
    }

    if (!this->context.NiOBBox_TestIntersection(&other->context))
        return false;

    if (!depthA || !depthB)
        return true;

    if (this->IsTerminalNode())
    {
        if (other->IsTerminalNode())
            return true;

        if ((!other->leftChild && !other->rightChild))
            return true;

        return this->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB) ||
               this->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB);
    }

    if (other->IsTerminalNode())
    {
        if (!this->leftChild || !this->rightChild)
            return true;

        return this->leftChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB) ||
               this->rightChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB);
    }

    if (!this->leftChild || !this->rightChild)
        return true;

    int iChildDepthA = depthA - 1;
    int iChildDepthB = depthB - 1;
    return this->leftChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->leftChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB);
}
}   // namespace ns_NiOBBNode_TestCollision

// @f4 0x141c038c0
namespace ns_NiOBBNode_FindCollisions {
class NiNode;

class NiMatrix3
{
public:
    float m_pEntry[3][3];
};

class __declspec(align(16)) NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();

    void* m_pvRefData[4];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiOBBox
{
public:
    void Transform(const NiTransform& kXform);
    int TestIntersection(const NiOBBox& kTestBox);

    float m_afBoxData[32];
};

class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual void TransformTree();
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0,
        unsigned int uiChangeStamp1, bool& bCollision);

protected:
    int BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, bool& bCollision);

public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141c038c0
int NiOBBNode::FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
    NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1,
    bool& bCollision)
{
    if (!pTestNode)
        return 0;

    if (uiChangeStamp0 != m_uiChangeStamp)
    {
        m_box.Transform(pkObj0->m_kWorld);
        m_uiChangeStamp = uiChangeStamp0;
    }
    if (uiChangeStamp1 != pTestNode->m_uiChangeStamp)
    {
        pTestNode->m_box.Transform(pkObj1->m_kWorld);
        pTestNode->m_uiChangeStamp = uiChangeStamp1;
    }

    if (!m_box.TestIntersection(pTestNode->m_box))
        return 0;

    if (iMaxDepth == 0 || iTestMaxDepth == 0)
        return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

    int iRet;
    if (IsLeaf())
    {
        if (pTestNode->IsLeaf() || (!pTestNode->m_pLeft && !pTestNode->m_pRight))
        {
            iRet = BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
        else
        {
            int iNextTestDepth = iTestMaxDepth - 1;
            iRet = FindCollisions(pTestNode->m_pLeft, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
            iRet = FindCollisions(pTestNode->m_pRight, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
    }
    else if (pTestNode->IsLeaf())
    {
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        int iNextDepth = iMaxDepth - 1;
        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    else
    {
        int iNextDepth = iMaxDepth - 1;
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    return 0;
}
}   // namespace ns_NiOBBNode_FindCollisions

// @f4 0x141c03cb0
namespace ns_NiOBBNode_FindIntersections {
struct QueryContext
{
    int unk00;
    void NiOBBox_Transform(void* detail);
    int NiOBBox_TestIntersection_NiPoint3(void* a1, void* a2);
};
struct ChildTest
{
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0c() = 0;
    virtual int Test(void* a1, void* a2, void* a3, void* a4, void* a5, int a6) = 0;
};
struct RayNode
{
    void* unk00;
    QueryContext context;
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
    int unk7c;
    ChildTest* m_0x80;
    ChildTest* m_0x84;
    int m_0x88;
    int NiOBBNode_FindIntersections(void* a1, void* a2, void* a3, void* a4, void* a5, int a6);
};
int RayNode::NiOBBNode_FindIntersections(void* a1, void* a2, void* a3, void* a4, void* a5, int a6)

{

    if (a6 != m_0x88)

    {

        context.NiOBBox_Transform((char*)a5 + 0x70);

        m_0x88 = a6;

    }

    if (!context.NiOBBox_TestIntersection_NiPoint3(a1, a2))

        return 0;

    int result;

    if (m_0x80 != 0)

    {

        result = m_0x80->Test(a1, a2, a3, a4, a5, a6);

        if (result >= 1)

            return result;

    }

    if (m_0x84 != 0)

    {

        result = m_0x84->Test(a1, a2, a3, a4, a5, a6);

        if (result >= 1)

            return result;

    }

    return 0;

}
}   // namespace ns_NiOBBNode_FindIntersections

// @f4 0x141c03da0
namespace ns_NiOBBNode_CreateRecursive {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Vector{float x,y,z;};struct Leaf_NiOBBLeaf_ctor;
struct Node_NiOBBNode_ctor{
void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;Node_NiOBBNode_ctor* left;Node_NiOBBNode_ctor* right;void* field98;
Node_NiOBBNode_ctor() throw();static void* operator new(size_t size) throw(){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.Allocate(size,0,false);}
void NiOBBNode_ComputeOBB(void*,const unsigned short*,const Vector*,float*,Vector*,int,int,int*);
void NiOBBNode_DivideTriangles(Vector*,int,int,int*,int*,int*,int*);
void NiOBBNode_CreateRecursive(void*,const unsigned short*,const Vector*,const Vector*,float*,Vector*,int,int,int*,int*,int);
};
struct Leaf_NiOBBLeaf_ctor:Node_NiOBBNode_ctor{void* fielda0;void* fielda8;void* fieldb0;Leaf_NiOBBLeaf_ctor(void*,const unsigned short*,const Vector*,const Vector*,unsigned short) throw();};
void Node_NiOBBNode_ctor::NiOBBNode_CreateRecursive(void* context,const unsigned short* indices,const Vector* vertices,const Vector* extra,float* bounds,Vector* centers,int start,int end,int* scratch,int* order,int minimum){
NiOBBNode_ComputeOBB(context,indices,vertices,bounds,centers,start,end,scratch);
if(end-start<minimum){left=0;right=0;return;}
int split,next;{int middle=0,rightStart=0;NiOBBNode_DivideTriangles(centers,start,end,scratch,&middle,&rightStart,order);split=middle;next=rightStart;}
if(start<split){Node_NiOBBNode_ctor* child=new Node_NiOBBNode_ctor;left=child;child->NiOBBNode_CreateRecursive(context,indices,vertices,extra,bounds,centers,start,split,order,scratch,minimum);}else if(start==split){left=new Leaf_NiOBBLeaf_ctor(context,indices,vertices,extra,(unsigned short)order[start]);}
if(next<end){Node_NiOBBNode_ctor* child=new Node_NiOBBNode_ctor;right=child;child->NiOBBNode_CreateRecursive(context,indices,vertices,extra,bounds,centers,next,end,order,scratch,minimum);}else if(next==end){right=new Leaf_NiOBBLeaf_ctor(context,indices,vertices,extra,(unsigned short)order[end]);}
}
}   // namespace ns_NiOBBNode_CreateRecursive

// @f4 0x141c04650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiOBBNode_ComputeCovarianceAndMean {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 layout (size 0x10; the PDB shows m_pt in a union with an x/y/z/w struct)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 layout (size 0x30); Gamebryo 2.6 NiMatrix3.h
class NiMatrix3
{
public:
    NiMatrix3() {}
    // The game keeps entry (row, col) in m_pEntry[col] (one NiPoint4 per column).
    // Q14: GetEntry reads through a column pointer; the game re-reads the stored entries from memory for the
    // symmetric copies (and re-reads the centre after each store) rather than forwarding the computed values.
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { const float* pCol = m_pEntry[uiCol].m_pt; return pCol[uiRow]; }
    void SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry) { m_pEntry[uiCol].m_pt[uiRow] = fEntry; }

    NiPoint4 m_pEntry[3];
};

class NiOBBRoot;

// src: PC_PDB_2019 layout (size 0x80); Gamebryo 2.6 NiOBBox.h
class NiOBBox
{
public:
    NiPoint3& GetCenter() { return m_center; }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PC_PDB_2019 layout (size 0xa0); Gamebryo 2.6 NiOBBNode.h
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
protected:
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
        NiPoint3* pCentroid, int i0, int i1, int* pISplit);
public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: Gamebryo 2.6 source (NiOBBNode.cpp, NiOBBNode::ComputeCovarianceAndMean)
NiMatrix3 NiOBBNode::ComputeCovarianceAndMean(
    const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
    NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    NiPoint3 sum(0.0f, 0.0f, 0.0f);
    float fTotArea = 0.0f;
    float pSumCofactors[6] = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };

    for (unsigned short i = (unsigned short)i0; i <= i1; i++)
    {
        // get triangle and its attributes
        int usTriangle = pISplit[i];
        int j = 3*usTriangle;
        const NiPoint3& p = pVertex[pTriList[j++]];
        const NiPoint3& q = pVertex[pTriList[j++]];
        const NiPoint3& r = pVertex[pTriList[j++]];
        const NiPoint3& avr = pCentroid[usTriangle];
        float area = pArea[usTriangle];

        // update covariance entries
        fTotArea += area;
        sum += area*avr;
        pSumCofactors[0] += area*(avr.x*avr.x+p.x*p.x+q.x*q.x+r.x*r.x);
        pSumCofactors[1] += area*(avr.x*avr.y+p.x*p.y+q.x*q.y+r.x*r.y);
        pSumCofactors[2] += area*(avr.x*avr.z+p.x*p.z+q.x*q.z+r.x*r.z);
        pSumCofactors[3] += area*(avr.y*avr.y+p.y*p.y+q.y*q.y+r.y*r.y);
        pSumCofactors[4] += area*(avr.y*avr.z+p.y*p.z+q.y*q.z+r.y*r.z);
        pSumCofactors[5] += area*(avr.z*avr.z+p.z*p.z+q.z*q.z+r.z*r.z);
    }

    float fInverseTotalArea = 1.0f/fTotArea;
    float fScale = 0.25f*fInverseTotalArea;

    NiPoint3& center = m_box.GetCenter();
    center = fInverseTotalArea*sum;

    NiMatrix3 C;
    C.SetEntry(0, 0, pSumCofactors[0]*fScale-center.x*center.x);
    C.SetEntry(0, 1, pSumCofactors[1]*fScale-center.x*center.y);
    C.SetEntry(0, 2, pSumCofactors[2]*fScale-center.x*center.z);
    C.SetEntry(1, 1, pSumCofactors[3]*fScale-center.y*center.y);
    C.SetEntry(1, 2, pSumCofactors[4]*fScale-center.y*center.z);
    C.SetEntry(2, 2, pSumCofactors[5]*fScale-center.z*center.z);
    C.SetEntry(1, 0, C.GetEntry(0, 1));
    C.SetEntry(2, 0, C.GetEntry(0, 2));
    C.SetEntry(2, 1, C.GetEntry(1, 2));

    return C;
}
}   // namespace ns_NiOBBNode_ComputeCovarianceAndMean
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c04ee0
namespace ns_NiOBBNode_CollisionCallback {
struct ContactEvent;
typedef uint32_t (*ContactCallback)(ContactEvent* event);

struct ContactData
{
    ContactCallback Callback() const
    {
        const size_t callbackOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const ContactCallback*>(storage + callbackOffset);
    }
};

struct ContactObject
{
    ContactData* Data() const
    {
        const size_t contactDataOffset = 0x100;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ContactData* const*>(storage + contactDataOffset);
    }
};

struct ContactPoint
{
    float x;
    float y;
    float z;

    void CopyFrom(const ContactPoint& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct ContactEvent
{
    ContactObject* first;
    ContactObject* second;
    ContactObject* firstFallback;
    ContactObject* secondFallback;
    void* firstShape;
    void* secondShape;
    ContactPoint firstPoint;
    ContactPoint secondPoint;
};

inline ContactData* FindData(ContactObject* object, ContactObject* const& fallback)
{
    ContactData* data = object->Data();
    if (!data)
        data = fallback->Data();
    return data;
}

uint32_t NiOBBNode_CollisionCallback(void* dispatcher, ContactEvent& event)
{
    uint32_t firstResult = 0;
    uint32_t secondResult = 0;
    if (event.first)
    {
        ContactData* data = FindData(event.first, event.firstFallback);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
                firstResult = callback(&event);
        }
    }

    ContactObject* second = event.second;
    if (second)
    {
        ContactData* data = FindData(second, event.secondFallback);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
            {
                ContactObject* first = event.first;
                event.first = second;
                event.second = first;

                ContactPoint point;
                point.CopyFrom(event.firstPoint);
                event.firstPoint.CopyFrom(event.secondPoint);
                event.secondPoint.CopyFrom(point);
                secondResult = callback(&event);
            }
        }
    }

    if (firstResult || secondResult)
        return firstResult == 2 || secondResult == 2 ? 2 : 1;
    return 0;
}
}   // namespace ns_NiOBBNode_CollisionCallback

// @f4 0x141c05190
namespace ns_NiOBBNode_ctor {
// src: PC_PDB_2019 0x141c05190 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, virtual slots)
class NiOBBRoot;
class NiAVObject;
class NiPick;

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    // An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
    // destinations are untyped, as the game's code shows: each block is zeroed on its own.
    NiOBBox(NiOBBRoot* pRoot = 0) : m_center(NiPoint3_ZERO), m_wCenter(NiPoint3_ZERO), m_pRoot(pRoot)
    {
        memset((void*)m_basis, 0, sizeof(m_basis));
        memset((void*)m_extent, 0, sizeof(m_extent));
        memset((void*)m_wBasis, 0, sizeof(m_wBasis));
        memset((void*)m_wExtent, 0, sizeof(m_wExtent));
    }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (members, the default constructor, virtual slots 0 to 4 and their names)
class NiOBBNode
{
public:
    NiOBBNode();
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

private:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// A node of a bounding-box tree with an empty box, no children and no change stamp yet.
NiOBBNode::NiOBBNode() : m_pLeft(0), m_pRight(0), m_uiChangeStamp(0)
{
}
}   // namespace ns_NiOBBNode_ctor

// @f4 0x141c05240
namespace ns_NiOBBox_ctor {
// src: PC_PDB_2019 0x141c05240 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts)
class NiOBBRoot;

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    NiOBBox(NiOBBRoot* pRoot = 0);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
// destinations are untyped, as the game's code shows: each block is zeroed on its own.
NiOBBox::NiOBBox(NiOBBRoot* pRoot) : m_center(NiPoint3_ZERO), m_wCenter(NiPoint3_ZERO), m_pRoot(pRoot)
{
    memset((void*)m_basis, 0, sizeof(m_basis));
    memset((void*)m_extent, 0, sizeof(m_extent));
    memset((void*)m_wBasis, 0, sizeof(m_wBasis));
    memset((void*)m_wExtent, 0, sizeof(m_wExtent));
}
}   // namespace ns_NiOBBox_ctor

// @f4 0x141c052d0
namespace ns_NiOBBNode_scalar_deleting_dtor {
// Scalar deleting destructor of NiOBBNode. src: RTTI (??_7NiOBBNode@@6B@, vftable slot 0).
extern "C" {
    extern int  MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* heap, int* flag);
    void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
}

// Owned child node: slot 0 is the scalar deleting destructor. src: RTTI
struct IBoundsNode {
    virtual ~IBoundsNode();
};

class NiOBBNode {
public:
    virtual ~NiOBBNode()
    {
        if (m_firstChild) {
            delete m_firstChild;
            if (m_secondChild)
                delete m_secondChild;
        }
    }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

private:
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24;
    int unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44;
    int unk48, unk4C, unk50, unk54, unk58, unk5C, unk60, unk64;
    int unk68, unk6C, unk70, unk74, unk78, unk7C, unk80, unk84;
    IBoundsNode* m_firstChild;   // 0x88
    IBoundsNode* m_secondChild;  // 0x90
};

NiOBBNode g_node;
}   // namespace ns_NiOBBNode_scalar_deleting_dtor

// @f4 0x141c053f0
namespace ns_NiOBBNode_IsLeaf {
class NiOBBNode;

bool NiOBBNode_IsLeaf(const NiOBBNode*)
{
    return false;
}
}   // namespace ns_NiOBBNode_IsLeaf

// @f4 0x141c05400
namespace ns_NiOBBNode_SetChangeStamp {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

void NiOBBNode_SetChangeStamp(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_NiOBBNode_SetChangeStamp

// @f4 0x141c05410
namespace ns_NiOBBox_SetRoot {
// mov qword ptr [rcx + 0x78], rdx. // src: reasoned name

void NiOBBox_SetRoot(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x78) = a2;
}
}   // namespace ns_NiOBBox_SetRoot

// @f4 0x141c05420
namespace ns_NiOBBNode_TransformBox {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void NiOBBox_Transform(void*);

void NiOBBNode_TransformBox(Object* apArg1)
{
    NiOBBox_Transform(&apArg1->m8);
}
}   // namespace ns_NiOBBNode_TransformBox
