// Functions of shared/regions/TESRegionPointList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include <float.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/ValueChainNode.h"

// @f4 0x140296fa0  shared/regions/TESRegionPointList.cpp:32
namespace ns_TESRegionPointList_ScaleResult_Matches {
class TESRegionPoint;
extern bool TESRegionPoint_operator_eq(void* a, void* b);

struct ScaleResult {
    int point_Point_x;
    int point_Point_y;
    float fdist;
    bool Matches(void* other, float value);
};

bool ScaleResult::Matches(void* apPoint, float afDistance)
{
    if (apPoint == 0) {
        return false;
    }
    bool inRange;
    if (afDistance > fdist) {
        float diff = afDistance - fdist;
        inRange = !(diff >= 0.001f);
    } else {
        float diff = fdist - afDistance;
        inRange = !(diff >= 0.001f);
    }
    if (inRange) {
        if (TESRegionPoint_operator_eq(apPoint, this)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionPointList_ScaleResult_Matches

// @f4 0x140297000  shared/regions/TESRegionPointList.cpp:51
struct S {
    uint64_t m_item;
    uint64_t m_pkNext;
    uint64_t pLastScaleResult;
    uint8_t bOwnsPointMemory;
    char pad19[3];
    uint32_t Minimums_x;
    uint32_t Minimums_y;
    uint32_t Maximums_x;
    uint32_t Maximums_y;
    uint32_t iDistanceInsideAtMax;
    uint32_t iCount;
};

S* TESRegionPointList_ctor(S* self, uint8_t abOwnsPointMemory)
{
    self->bOwnsPointMemory = abOwnsPointMemory;
    self->iDistanceInsideAtMax = 0x400;
    self->iCount = 0;
    self->m_item = 0;
    self->m_pkNext = 0;
    self->pLastScaleResult = 0;
    S* result = self;
    self->Minimums_y = 0x7f7fffff;
    self->Minimums_x = 0x7f7fffff;
    self->Maximums_y = 0xff7fffff;
    self->Maximums_x = 0xff7fffff;
    return result;
}

// @f4 0x140297040  shared/regions/TESRegionPointList.cpp:63
namespace ns_TESRegionPointList_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned);

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// src: reasoned - tears down the owner: clears it, frees the buffer at +0x10, then finishes the base teardown.
struct TESRegionPointList
{
	void TESRegionPointList_Clear();
	void BSSimpleList_TESRegionPoint_dtor();
	void TESRegionPointList_dtor();

	uint64_t m_item;   // 00
	uint64_t m_pkNext;   // 08
	void*    pLastScaleResult;  // 10
};

void TESRegionPointList::TESRegionPointList_dtor()
{
	TESRegionPointList_Clear();
	void* block = pLastScaleResult;
	if (block)
		MemoryManager::GetSingleton().Deallocate(block, false);
	BSSimpleList_TESRegionPoint_dtor();
}
}   // namespace ns_TESRegionPointList_dtor

// @f4 0x1402972c0  shared/regions/TESRegionPointList.cpp:182
namespace ns_TESRegionPointList_GetDistanceInsideAtMax {
// Stand-in for the pointed-to type until include/ defines it.
struct TESRegionPointList {
    uint8_t unknown0[44];
    int iDistanceInsideAtMax;
    int GetDistanceInsideAtMax();
};

// Reads the value through argument 1.
int TESRegionPointList::GetDistanceInsideAtMax() { return iDistanceInsideAtMax; }
}   // namespace ns_TESRegionPointList_GetDistanceInsideAtMax

// @f4 0x1402972d0  shared/regions/TESRegionPointList.cpp:190
namespace ns_TESRegionPointList_SetDistanceInsideAtMax {
// Stand-in for the owner class until include/ defines it.
struct TESRegionPointList {
    uint8_t unknown0[44];
    int iDistanceInsideAtMax;
    void SetDistanceInsideAtMax(unsigned int value);
};

// Stores the incoming value into the object's field.
void TESRegionPointList::SetDistanceInsideAtMax(unsigned int aiDistance) { this->iDistanceInsideAtMax = aiDistance; }
}   // namespace ns_TESRegionPointList_SetDistanceInsideAtMax

// @f4 0x140297670  shared/regions/TESRegionPointList.cpp:309
namespace ns_TESRegionPointList_RemoveRPL {
class TESRegionPoint{public:NiPoint2 Point;};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
void BSSimpleList_TESRegionPoint_RemoveAll(BSSimpleList<TESRegionPoint*>*,bool,bool);void operator_delete_BGSAIWorldLocation(void*);
class TESRegionPointList:public BSSimpleList<TESRegionPoint*>{public:void*pLastScaleResult;bool bOwnsPointMemory;NiPoint2 Minimums,Maximums;unsigned iDistanceInsideAtMax,iCount;TESRegionPoint*Find(TESRegionPoint*,float);bool RemoveRPL(TESRegionPoint*,float);};
bool TESRegionPointList::RemoveRPL(TESRegionPoint*apPoint,float afMaxDelta){if(!apPoint)return false;BSSimpleList<TESRegionPoint*>*found=this;while(found){if(found->m_item==apPoint)break;found=found->m_pkNext;}if(!found)apPoint=Find(apPoint,afMaxDelta);if(!apPoint)return false;
BSSimpleList<TESRegionPoint*>*next=m_pkNext;if(next||m_item){BSSimpleList<TESRegionPoint*>*current=this;BSSimpleList<TESRegionPoint*>*previous=current;while(current){if(current->m_item==apPoint)break;previous=current;current=current->m_pkNext;}if(current){if(current==this){if(next){m_pkNext=next->m_pkNext;m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESRegionPoint_RemoveAll(next,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(next,false);}else m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_TESRegionPoint_RemoveAll(current,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(current,false);}}}
--iCount;if(bOwnsPointMemory)operator_delete_BGSAIWorldLocation(apPoint);Minimums.x=Minimums.y=FLT_MAX;Maximums.x=Maximums.y=-FLT_MAX;return true;}
}   // namespace ns_TESRegionPointList_RemoveRPL

// @f4 0x1402977f0  shared/regions/TESRegionPointList.cpp:336
namespace ns_TESRegionPointList_Clear {
extern "C" void BSSimpleList_TESRegionPoint_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESRegionPointList {
    void* m_item;
    void* m_pkNext;
    uint8_t unk10[8];
    uint8_t bOwnsPointMemory;
    uint8_t unk19[3];
    float Minimums_x;
    float Minimums_y;
    float Maximums_x;
    float Maximums_y;
    uint8_t unk2c[4];
    uint32_t iCount;
};

extern "C" void TESRegionPointList_Clear(TESRegionPointList* self)
{
    if (self->iCount > 0) {
        do {
            void* rdi = self->m_pkNext;
            void* pdelete = self->m_item;
            if (rdi != nullptr) {
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
                self->m_pkNext = rax;
                void* rax2 = *reinterpret_cast<void**>(rdi);
                self->m_item = rax2;
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
                BSSimpleList_TESRegionPoint_RemoveAll(rdi, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            } else {
                self->m_item = nullptr;
            }
            --self->iCount;
            if (pdelete != nullptr && self->bOwnsPointMemory != 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pdelete, false);
            }
        } while (self->iCount > 0);
    }
    self->iCount = 0;
    self->Minimums_y = 3.402823466e+38f;
    self->Minimums_x = 3.402823466e+38f;
    self->Maximums_y = -3.402823466e+38f;
    self->Maximums_x = -3.402823466e+38f;
}
}   // namespace ns_TESRegionPointList_Clear

// @f4 0x140297ae0  shared/regions/TESRegionPointList.cpp:552
namespace ns_TESRegionPointList_RecalculateExtents {
struct TESRegionPointList {
    char pad00[0x1c];
    uint32_t Minimums_x;
    uint32_t Minimums_y;
    uint32_t Maximums_x;
    uint32_t Maximums_y;
    void RecalculateExtents();
};

void TESRegionPointList::RecalculateExtents()
{
    Minimums_y = 0x7f7fffff;
    Minimums_x = 0x7f7fffff;
    Maximums_y = 0xff7fffff;
    Maximums_x = 0xff7fffff;
}
}   // namespace ns_TESRegionPointList_RecalculateExtents

// @f4 0x140297b10  shared/regions/TESRegionPointList.cpp:467
namespace ns_TESRegionPointList_GetMinX {

struct TESRegionPoint {
    float Point_x;
    float Point_y;
};

struct TESRegionPointList {
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    char pad0c[0xc];
    float Minimums_y;
    float GetMinX();
};

float TESRegionPointList::GetMinX()
{
    float fCurMinX = FLT_MAX;
    float b = Minimums_y;
    if (!(b >= fCurMinX))
        return b;
    TESRegionPointList* pcurrent = this;
    while (pcurrent) {
        TESRegionPoint* n = pcurrent->m_item;
        if (!n)
            break;
        float v = n->Point_x;
        if (!(v >= fCurMinX))
            fCurMinX = v;
        pcurrent = pcurrent->m_pkNext;
    }
    return fCurMinX;
}
}   // namespace ns_TESRegionPointList_GetMinX

// @f4 0x140297b50  shared/regions/TESRegionPointList.cpp:489
namespace ns_TESRegionPointList_GetMaxX {
// src: reasoned cached maximum over an optional chain of scalar entries.
float GetMaximumLinkedScalar(const void *owner) {
  const uint8_t *pcurrent = static_cast<const uint8_t *>(owner);
  float fCurMaxX = -FLT_MAX;
  float cached = *reinterpret_cast<const float *>(pcurrent + 0x24);
  if (cached > fCurMaxX)
    return cached;
  while (pcurrent) {
    const float *value = *reinterpret_cast<const float *const *>(pcurrent);
    if (!value)
      break;
    if (*value > fCurMaxX)
      fCurMaxX = *value;
    pcurrent = *reinterpret_cast<const uint8_t *const *>(pcurrent + 8);
  }
  return fCurMaxX;
}
}   // namespace ns_TESRegionPointList_GetMaxX

// @f4 0x140297b90  shared/regions/TESRegionPointList.cpp:511
namespace ns_TESRegionPointList_GetMinY {

struct TESRegionPoint {
    float x;
    float y;
};

struct TESRegionPointList {
    TESRegionPoint* data;
    TESRegionPointList* next;
    char pad10[0x10];
    float bound;
    float GetMinY();
};

float TESRegionPointList::GetMinY()
{
    float fCurMinY = FLT_MAX;
    float b = bound;
    if (!(b >= fCurMinY))
        return b;
    TESRegionPointList* pcurrent = this;
    while (pcurrent) {
        TESRegionPoint* n = pcurrent->data;
        if (!n)
            break;
        float v = n->y;
        if (!(v >= fCurMinY))
            fCurMinY = v;
        pcurrent = pcurrent->next;
    }
    return fCurMinY;
}
}   // namespace ns_TESRegionPointList_GetMinY

// @f4 0x140297bd0  shared/regions/TESRegionPointList.cpp:533
namespace ns_TESRegionPointList_GetMaxY {

struct TESRegionPoint
{
    uint8_t unknown000[4];
    float Point_y;
};

struct TESRegionPointList
{
    TESRegionPoint* unknown000;
    TESRegionPointList* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
    float GetMaxY();
};

float TESRegionPointList::GetMaxY()
{
    float fCurMaxY = -FLT_MAX;
    float value = unknown028;
    if (value > fCurMaxY)
        return value;
    TESRegionPointList* pcurrent = this;
    do
    {
        TESRegionPoint* node = pcurrent->unknown000;
        if (!node)
            break;
        float item = node->Point_y;
        if (item > fCurMaxY)
            fCurMaxY = item;
        pcurrent = pcurrent->unknown008;
    } while (pcurrent);
    return fCurMaxY;
}
}   // namespace ns_TESRegionPointList_GetMaxY

// @f4 0x140297f70  shared/regions/TESRegionPointList.cpp:650
namespace ns_TESRegionPointList_Copy {
// TESRegionPointList::Copy  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct TESRegionPoint;


struct TESRegionPointList
{
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
    TESRegionPointList* Copy(TESRegionPointList* apCopyInto);
};

TESRegionPoint* TESRegionPoint_Copy(TESRegionPoint* apPoint, void* apUnused);
char TESRegionPointList_Add(TESRegionPointList* apList, TESRegionPoint* apPoint, float afMaxDelta);
void* MemoryManager_Allocate(void* apBuffer, int aSize, int aAlign, bool aZero);
void MemoryManager_Deallocate(void* apBuffer, void* apPtr, bool aZero);
void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);

TESRegionPointList* TESRegionPointList::Copy(TESRegionPointList* apCopyInto)
{
    TESRegionPointList* destination = apCopyInto;
    if (apCopyInto == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        TESRegionPointList* allocated = (TESRegionPointList*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
        if (allocated != nullptr)
        {
            destination = allocated;
            bool ownsMemory = bOwnsPointMemory;
            destination->m_item = nullptr;
            destination->m_pkNext = nullptr;
            destination->iDistanceInsideAtMax = 0x400;
            destination->iCount = 0;
            destination->Minimums.y = FLT_MAX;
            destination->Minimums.x = FLT_MAX;
            destination->bOwnsPointMemory = ownsMemory;
            destination->Maximums.y = -FLT_MAX;
            destination->Maximums.x = -FLT_MAX;
            destination->pLastScaleResult = nullptr;
        }
        else
        {
            destination = nullptr;
        }
    }
    for (TESRegionPointList* pcurrent = this; pcurrent != nullptr; pcurrent = pcurrent->m_pkNext)
    {
        if (destination->bOwnsPointMemory)
        {
            TESRegionPoint* ppointCopy = TESRegionPoint_Copy(pcurrent->m_item, nullptr);
            if (!TESRegionPointList_Add(destination, ppointCopy, 0.0f))
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ppointCopy, false);
            }
        }
        else
        {
            TESRegionPointList_Add(destination, pcurrent->m_item, 0.0f);
        }
    }
    return destination;
}
}   // namespace ns_TESRegionPointList_Copy

// @f4 0x140298090  shared/regions/TESRegionPointList.cpp:682
namespace ns_TESRegionPointList_Validate {

class TESRegionPoint {
public:
    static bool LineSegmentsIntersect(const TESRegionPoint* apP1, const TESRegionPoint* apP2,
                                      const TESRegionPoint* apP3, const TESRegionPoint* apP4);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    bool Validate(bool abMinPointsTest) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    uint32_t iDistanceInsideAtMax;
    uint32_t iCount;
};

// src: PC_PDB_2019 0x140298090
bool TESRegionPointList::Validate(bool abMinPointsTest) const {
    if (abMinPointsTest && iCount < 3) {
        goto fail;
    }

    if (iCount >= 4) {
        const BSSimpleList<TESRegionPoint*>* pNode1 = this;
        const BSSimpleList<TESRegionPoint*>* pNode2 = m_pkNext;
        while (pNode2) {
            const BSSimpleList<TESRegionPoint*>* pNode3 = pNode2->m_pkNext;
            if (!pNode3) {
                break;
            }
            const BSSimpleList<TESRegionPoint*>* pNode4 = pNode3->m_pkNext;
            bool bDone = false;
            do {
                if (!pNode4) {
                    if (pNode1 != this) {
                        pNode4 = this;
                        bDone = true;
                    } else {
                        bDone = true;
                    }
                }
                if (pNode1 && pNode2 && pNode3 && pNode4) {
                    if (TESRegionPoint::LineSegmentsIntersect(pNode1->m_item, pNode2->m_item, pNode3->m_item, pNode4->m_item)) {
                        goto fail;
                    }
                }
                pNode3 = pNode4;
                if (pNode4) {
                    pNode4 = pNode4->m_pkNext;
                }
            } while (!bDone);
            pNode1 = pNode2;
            pNode2 = pNode2->m_pkNext;
        }
    }

    return true;
fail:
    return false;
}
}   // namespace ns_TESRegionPointList_Validate

// @f4 0x140298160  shared/regions/TESRegionPointList.cpp:697
namespace ns_TESRegionPointList_CanAddBetweenPoints {

class TESRegionPoint
{
public:
    static bool PointLiesOnLine(const TESRegionPoint* apLineStart, const TESRegionPoint* apLineEnd, const TESRegionPoint* apPoint, float afDelta);

    NiPoint2 Point;
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140298160
bool TESRegionPointList::CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const
{
    const BSSimpleList<TESRegionPoint*>* pcurrent = this;
    if (!apPoint || !(afDelta >= 0.0f) || Find(const_cast<TESRegionPoint*>(apPoint), afDelta))
        return false;
    while (pcurrent && pcurrent->m_item)
    {
        const BSSimpleList<TESRegionPoint*>* pNext = pcurrent->m_pkNext;
        if (pNext && pNext->m_item)
        {
            if (TESRegionPoint::PointLiesOnLine(pcurrent->m_item, pcurrent->m_pkNext->m_item, apPoint, afDelta))
                return true;
        }
        else
        {
            if (TESRegionPoint::PointLiesOnLine(pcurrent->m_item, m_item, apPoint, afDelta))
                return true;
        }
        pcurrent = pcurrent->m_pkNext;
    }
    return false;
}
}   // namespace ns_TESRegionPointList_CanAddBetweenPoints

// @f4 0x140298200  shared/regions/TESRegionPointList.cpp:730
namespace ns_TESRegionPointList_SelfIntersects {
// addr: 0x140298200
// src: public PC_PDB_2019 0x140298200

struct TESRegionPoint;

bool TESRegionPoint_LineSegmentsIntersect(const TESRegionPoint* p1, const TESRegionPoint* p2,
                   const TESRegionPoint* p3, const TESRegionPoint* p4);

typedef BSSimpleList<TESRegionPoint*> PointNode;

class TESRegionPointList : public PointNode
{
public:
    bool SelfIntersects(bool abClosePolygon) const;

private:
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    float Minimums[2];
    float Maximums[2];
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

bool TESRegionPointList::SelfIntersects(bool abClosePolygon) const
{
    if (iCount < 4)
        return false;

    PointNode* pnext = m_pkNext;
    PointNode* pcurrent = (PointNode*)this;

    while (pnext != nullptr)
    {
        PointNode* pcurrentOther = pnext->m_pkNext;
        if (pcurrentOther == nullptr)
            break;

        PointNode* pnextOther = pcurrentOther->m_pkNext;
        bool bquitOther = false;

        do
        {
            if (pnextOther == nullptr)
            {
                if (abClosePolygon && pcurrent != this)
                {
                    pnextOther = (PointNode*)this;
                    bquitOther = true;
                }
                else
                {
                    bquitOther = true;
                }
            }

            if (pcurrent != nullptr && pcurrentOther != nullptr && pnextOther != nullptr &&
                TESRegionPoint_LineSegmentsIntersect(pcurrent->m_item, pnext->m_item, pcurrentOther->m_item, pnextOther->m_item))
                return true;

            pcurrentOther = pnextOther;
            if (pnextOther != nullptr)
                pnextOther = pnextOther->m_pkNext;
        } while (!bquitOther);

        pcurrent = pnext;
        pnext = pnext->m_pkNext;
    }

    return false;
}
}   // namespace ns_TESRegionPointList_SelfIntersects

// @f4 0x140298800  shared/regions/TESRegionPointList.cpp:950

class TESRegionPoint {
public:
    NiPoint2 position;

    static bool LineSegmentsIntersect(const TESRegionPoint* start, const TESRegionPoint* end,
        const TESRegionPoint* edgeStart, const TESRegionPoint* edgeEnd);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    bool SegmentIntersects(const TESRegionPoint* apVertice1, const TESRegionPoint* apVertice2) const;

private:
    struct CachedScale;
    CachedScale* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums, Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140298800
bool TESRegionPointList::SegmentIntersects(const TESRegionPoint* apVertice1, const TESRegionPoint* apVertice2) const
{
    if (!apVertice1 || !apVertice2 || iCount < 3)
        return false;

    const BSSimpleList<TESRegionPoint*>* pcurrent = this;
    do {
        const BSSimpleList<TESRegionPoint*>* pnext = pcurrent->m_pkNext;
        if (!pnext)
            pnext = this;
        if (TESRegionPoint::LineSegmentsIntersect(apVertice1, apVertice2, pcurrent->m_item, pnext->m_item))
            return true;
        pcurrent = pnext;
    } while (pcurrent != this);
    return false;
}

// @f4 0x1402989e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionPointList_lambda_0e671296_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionPointList_lambda_0e671296_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionPointList_lambda_0e671296_operator_call

// @f4 0x140298a60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionPointList_lambda_e10049c8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionPointList_lambda_e10049c8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionPointList_lambda_e10049c8_operator_call

// @f4 0x140298af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_e9d86f48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegionPointList_lambda_e9d86f48_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_e9d86f48_operator_call

// @f4 0x140298b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_e9d86f48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegionPointList_lambda_e9d86f48_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_e9d86f48_helper_func_cdecl

// @f4 0x140298bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_9278667e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionPointList_lambda_9278667e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_9278667e_operator_call

// @f4 0x140298be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_9278667e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionPointList_lambda_9278667e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_9278667e_helper_func_cdecl

// @f4 0x140298c40
void TESRegionPoint_ctor(void* apThis);

void* TESRegionPointList_ScaleResult_ctor(void* apThis)
{
	TESRegionPoint_ctor(apThis);
	return apThis;
}

// @f4 0x140298c60  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegionPoint_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionPoint_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionPoint_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->m_item = 0;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_dtor

// @f4 0x140298d00
namespace ns_BSSimpleList_TESRegionPoint_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionPoint_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionPoint_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionPoint_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionPoint_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_scalar_deleting_dtor

// @f4 0x140298d60  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESRegionPoint_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESRegionPoint_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_AddHead

// @f4 0x140298e00  shared/regions/TESRegionPointList.h:85
// TESRegionPointList_Find_2: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* TESRegionPointList_Find();

bool TESRegionPointList_Find_2()
{
    return TESRegionPointList_Find() != 0;
}

// @f4 0x140298e90  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionPoint_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_TESRegionPoint_ptr
{
    void* m_item;
    BSSimpleList_TESRegionPoint_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_TESRegionPoint_ptr* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(BSSimpleList_TESRegionPoint_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionPoint_Remove(BSSimpleList_TESRegionPoint_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_TESRegionPoint_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_TESRegionPoint_ptr* prev = list;
    BSSimpleList_TESRegionPoint_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESRegionPoint_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_TESRegionPoint_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionPoint_Remove

// @f4 0x140298fc0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionPoint_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSSimpleList_TESRegionPoint_ptr
{
    void* m_item;
    BSSimpleList_TESRegionPoint_ptr* m_pkNext;
};

typedef void (*ReleaseNode)(BSSimpleList_TESRegionPoint_ptr* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(BSSimpleList_TESRegionPoint_ptr* head, ReleaseNode apDeallocateFn, void* apArg)
{
    while (head->m_pkNext)
    {
        BSSimpleList_TESRegionPoint_ptr* pkSave = head->m_pkNext->m_pkNext;
        head->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(head->m_pkNext, apArg);
        }
        else
        {
            BSSimpleList_TESRegionPoint_ptr* node = head->m_pkNext;
            if (node)
            {
                BSSimpleList_TESRegionPoint_RemoveAll(node, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
        }
        head->m_pkNext = pkSave;
    }
    head->m_item = 0;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_RemoveAll

// @f4 0x140299090  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionPoint_RemoveHead {
struct BSSimpleList_TESRegionPoint_ptr
{
    void* m_item;
    BSSimpleList_TESRegionPoint_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_TESRegionPoint_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_TESRegionPoint_ptr* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(BSSimpleList_TESRegionPoint_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegionPoint_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_TESRegionPoint_ptr* pkNext = list->m_pkNext;
    if (pkNext != NULL)
    {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(pkNext, apArg);
        }
        else
        {
            BSSimpleList_TESRegionPoint_RemoveAll(pkNext, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
        }
    }
    else
    {
        list->m_item = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESRegionPoint_RemoveHead

// @f4 0x1429bf790  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESRegionPointList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESRegionPointList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESRegionPointList, 0);
}
