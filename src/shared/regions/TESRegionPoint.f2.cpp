// Functions of shared/regions/TESRegionPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>
#include "types/TESRegionPoint.h"

// @f4 0x140296b30  shared/regions/TESRegionPoint.cpp:199
// src: PDB 1.10.155 name TESRegionPoint::GetDistance.

// Computes the Euclidean distance between two 2D points, or returns a default if the second point is null.
float TESRegionPoint_GetDistance(TESRegionPoint* p1, TESRegionPoint* apOther)
{
    if (apOther == 0)
    {
        return -1.0f;
    }

    float dx = p1->Point.x - apOther->Point.x;
    float dy = p1->Point.y - apOther->Point.y;
    return sqrtf(dx * dx + dy * dy);
}

// @f4 0x140296bb0  shared/regions/TESRegionPoint.cpp:230
struct Point2
{
    float x;
    float y;

    bool TESRegionPoint_Collide(const Point2* other, uint32_t radius) const;
};

// True when other lies strictly inside the given radius of this point, or equals it when the radius is zero.
bool Point2::TESRegionPoint_Collide(const Point2* apOther, uint32_t aiRadius) const
{
    bool inside = false;
    if (apOther)
    {
        if (aiRadius)
        {
            float dx = x - apOther->x;
            float dy = y - apOther->y;
            if (dx * dx + dy * dy < static_cast<float>(aiRadius * aiRadius))
                inside = true;
        }
        else if (x == apOther->x && y == apOther->y)
            inside = true;
    }
    return inside;
}

// @f4 0x140296c50  shared/regions/TESRegionPoint.cpp:284

// Returns whether segment p1-p2 intersects segment p3-p4 (collinear segments count as intersecting).
bool TESRegionPoint_LineSegmentsIntersect(const NiPoint2* apP1, const NiPoint2* apP2, const NiPoint2* apR1, const NiPoint2* apR2)
{
    if (!apP1 || !apP2 || !apR1 || !apR2) {
        return false;
    }

    float low;
    float high;

    float fxDistP1P2 = apP2->x - apP1->x;
    float fxDistR1R2 = apR1->x - apR2->x;
    if (fxDistP1P2 < 0) {
        low = apP2->x;
        high = apP1->x;
    } else {
        high = apP2->x;
        low = apP1->x;
    }
    if (fxDistR1R2 > 0) {
        if (high < apR2->x || apR1->x < low) {
            return false;
        }
    } else {
        if (high < apR1->x || apR2->x < low) {
            return false;
        }
    }

    float fyDistP1P2 = apP2->y - apP1->y;
    float fyDistR1R2 = apR1->y - apR2->y;
    if (fyDistP1P2 < 0) {
        low = apP2->y;
        high = apP1->y;
    } else {
        high = apP2->y;
        low = apP1->y;
    }
    if (fyDistR1R2 > 0) {
        if (high < apR2->y || apR1->y < low) {
            return false;
        }
    } else {
        if (high < apR1->y || apR2->y < low) {
            return false;
        }
    }

    float fxDistP1R1 = apP1->x - apR1->x;
    float fyDistP1R1 = apP1->y - apR1->y;
    float fP1P2xR1R2 = fyDistP1P2 * fxDistR1R2 - fxDistP1P2 * fyDistR1R2;
    float fP1P2xP1R1 = fxDistP1P2 * fyDistP1R1 - fyDistP1P2 * fxDistP1R1;
    float fP1R1xR1R2 = fyDistR1R2 * fxDistP1R1 - fxDistR1R2 * fyDistP1R1;
    if (fP1P2xR1R2 == 0) {
        return true;
    }
    if (fP1P2xR1R2 > 0) {
        if (fP1R1xR1R2 < 0 || fP1R1xR1R2 > fP1P2xR1R2) {
            return false;
        }
        if (fP1P2xP1R1 < 0 || fP1P2xP1R1 > fP1P2xR1R2) {
            return false;
        }
    } else {
        if (fP1R1xR1R2 > 0 || fP1R1xR1R2 < fP1P2xR1R2) {
            return false;
        }
        if (fP1P2xP1R1 > 0 || fP1P2xP1R1 < fP1P2xR1R2) {
            return false;
        }
    }
    return true;
}

// @f4 0x140296e20  shared/regions/TESRegionPoint.cpp:382


// src: PC_PDB_2019 0x140296e20
bool TESRegionPoint::PointLiesOnLine(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, const TESRegionPoint* apTest, float afDelta)
{
    const float afDeltaSq = afDelta * afDelta;
    if (!apVertex1 || !apVertex2 || !apTest || afDelta < 0.0f)
        return false;

    const float fLineX = apVertex1->Point.x - apVertex2->Point.x;
    const float fLineY = apVertex1->Point.y - apVertex2->Point.y;
    const float fLineSq = fLineX * fLineX + fLineY * fLineY;
    const float fDist1X = apTest->Point.x - apVertex1->Point.x;
    const float fDist1Y = apTest->Point.y - apVertex1->Point.y;
    const float fDist1Sq = fDist1X * fDist1X + fDist1Y * fDist1Y;
    const float fDist2X = apTest->Point.x - apVertex2->Point.x;
    const float fDist2Y = apTest->Point.y - apVertex2->Point.y;
    const float fDist2Sq = fDist2X * fDist2X + fDist2Y * fDist2Y;
    if (fDist1Sq + fLineSq == fDist2Sq)
    {
        if (fDist1Sq <= afDeltaSq)
            return true;
    }
    else if (fDist2Sq + fLineSq == fDist1Sq)
    {
        if (fDist2Sq <= afDeltaSq)
            return true;
    }
    else if (fDist1Sq + fLineSq > fDist2Sq)
    {
        const float fAlong = (fDist1Sq + fLineSq - fDist2Sq) / (sqrtf(fLineSq) * 2.0f);
        if (fDist1Sq - fAlong * fAlong <= afDeltaSq)
            return true;
    }
    return false;
}
