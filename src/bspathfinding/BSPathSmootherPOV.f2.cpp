// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>

// @f4 0x1424d0a60
namespace ns_AngleArcStartSort {
// The quadrant a direction points into, counted counter-clockwise from the positive x axis.
inline int GetQuadrant(const NiPoint2& direction)
{
    int quadrant = 0;
    if (direction.y < 0.0f)
        quadrant = 3;
    if (direction.x < 0.0f)
        quadrant ^= 1;
    return quadrant;
}

// Within a quadrant y alone orders unit directions: it rises with the angle on the right side and falls on the left.
inline bool HasSmallerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant < rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y < right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y > right.y)
            return true;
    }
    return false;
}

inline bool HasLargerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant > rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y > right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y < right.y)
            return true;
    }
    return false;
}

// Sort order for unit directions: the largest angle first.
// src: reasoned name (a comparison by angle that returns 1, -1 or 0, next to FindBestExitAngle)
int CompareDirectionsByAngle(const NiPoint2& left, const NiPoint2& right)
{
    int result = 0;
    if (HasSmallerAngle(left, right))
        result = 1;
    else if (HasLargerAngle(left, right))
        result = -1;
    return result;
}
}   // namespace ns_AngleArcStartSort

// @f4 0x1424d4c30
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildPathStep {
struct _1424d4c30_Node {
    float f00;
    float f04;
    uint8_t pad08[0x78];
    _1424d4c30_Node* parent;
    _1424d4c30_Node** prev;
    _1424d4c30_Node* next;
};

struct _1424d4c30_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _1424d4c30_Node** heapData;
        _1424d4c30_Node* inlineData[12];
    };
    uint32_t size;

    _1424d4c30_Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _1424d4c30_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_1424d4c30_Node* n, _1424d4c30_SmallArray* out) = 0;
    virtual bool IsGoal(_1424d4c30_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _1424d4c30_Node* buckets[20];
    _1424d4c30_Node* bestNode;
    _1424d4c30_Node* curNode;
    uint8_t pad120[0x18];
    _1424d4c30_SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(void* ctx, _1424d4c30_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _1424d4c30_SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _1424d4c30_Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        _1424d4c30_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _1424d4c30_Node* next = 0;
    uint32_t i = 0;
    _1424d4c30_Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildPathStep

// @f4 0x1424d5350
namespace ns_AngleSinCosArc_GetAngleLength {
// AngleSinCosArc::GetAngleLength: the angle swept from Start to End going in Dir, in radians (0 to 2 pi).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    float GetAngleLength() const;
};

extern float TWOPI_BSPathSmootherPOV;     // 2 pi, a writable global

// src: PC_PDB_2019 0x1424d5350
float AngleSinCosArc::GetAngleLength() const
{
    const float fAngle = (End - Start).GetAngle();
    float fResult;
    if (Dir == ANGLE_DIRECTION_INCREASING)
        fResult = fAngle >= 0.0f ? fAngle : TWOPI_BSPathSmootherPOV + fAngle;
    else
        fResult = fAngle < 0.0f ? -fAngle : TWOPI_BSPathSmootherPOV - fAngle;
    return fResult;
}
}   // namespace ns_AngleSinCosArc_GetAngleLength

// @f4 0x1424d5590
namespace ns_AngleSinCosArc_GetMidAngle {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

struct AngleSinCos
{
    float fCos;
    float fSin;

    void DivideBy2();
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    void GetMidAngle(AngleSinCos& arOutMidAngle) const;
};

extern float AngleSinCos_AngleSinCosPI;
extern float AngleSinCos_AngleSinCosPI_fSin;

void AngleSinCosArc::GetMidAngle(AngleSinCos& arOutMidAngle) const
{
    arOutMidAngle.fCos = End.fCos;
    arOutMidAngle.fSin = End.fSin;
    float fCos = arOutMidAngle.fCos;
    float fSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fCos * Start.fCos + fSin * Start.fSin;
    arOutMidAngle.fSin = fSin * Start.fCos - fCos * Start.fSin;

    int iQuadrant = 0;
    if (arOutMidAngle.fSin < 0.0f)
    {
        iQuadrant = 3;
    }
    if (arOutMidAngle.fCos < 0.0f)
    {
        iQuadrant ^= 1;
    }

    bool bFlip = (iQuadrant >= 2) == (Dir == AD_CCW);
    arOutMidAngle.DivideBy2();
    if (bFlip)
    {
        float fOldCos = arOutMidAngle.fCos;
        float fOldSin = arOutMidAngle.fSin;
        arOutMidAngle.fCos = AngleSinCos_AngleSinCosPI * fOldCos - AngleSinCos_AngleSinCosPI_fSin * fOldSin;
        arOutMidAngle.fSin = AngleSinCos_AngleSinCosPI * fOldSin + AngleSinCos_AngleSinCosPI_fSin * fOldCos;
    }

    float fMidCos = arOutMidAngle.fCos;
    float fMidSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fMidCos * Start.fCos - fMidSin * Start.fSin;
    arOutMidAngle.fSin = fMidCos * Start.fSin + fMidSin * Start.fCos;
}
}   // namespace ns_AngleSinCosArc_GetMidAngle
