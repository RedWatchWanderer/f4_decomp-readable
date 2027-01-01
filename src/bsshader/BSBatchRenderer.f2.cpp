// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "types/BSGeometry.h"

// @f4 0x14287d8f0  bsshader/BSBatchRenderer.cpp:1723
namespace ns_PersistentPassList_AlphaSort {

class NiAVObject {
public:
    char objectData[0x70];
    float m_kWorldRotate[3][4];
    NiPoint3 m_kWorldTranslate;
    float m_fWorldScale;
    NiBound m_kWorldBound;
};

class NiCamera : public NiAVObject {
};


class BSRenderPass {
public:
    char passData[0x18];
    BSGeometry* pGeometry;
    char passState[0x40 - 0x20];
    BSRenderPass* pNext;
};

class PersistentPassList {
public:
    BSRenderPass* pHead;
    BSRenderPass* pTail;

    void AlphaSort(const NiCamera* apCamera, bool abGetSortByClosestPoint);
};

// src: PC_PDB_2019 0x14287d8f0
void PersistentPassList::AlphaSort(const NiCamera* apCamera, bool abGetSortByClosestPoint)
{
    float fX = apCamera->m_kWorldRotate[0][0];
    float fY = apCamera->m_kWorldRotate[0][1];
    float fZ = apCamera->m_kWorldRotate[0][2];
    bool bDone = pHead == 0;
    unsigned int uisubsize = 1;
    while (!bDone) {
        BSRenderPass* psublist1 = pHead;
        unsigned int uinummerges = 0;
        BSRenderPass** pptail = &pHead;
        pHead = 0;
        while (psublist1) {
            ++uinummerges;
            BSRenderPass* psublist2 = psublist1;
            unsigned int uisublist1size = 0;
            for (unsigned int i = 0; i < uisubsize && psublist2; ++i) {
                ++uisublist1size;
                psublist2 = psublist2->pNext;
            }
            unsigned int uisublist2size = uisubsize;
            while (uisublist1size > 0 || (uisublist2size > 0 && psublist2 != 0)) {
                BSRenderPass* pnext;
                if (uisublist1size == 0) {
                    pnext = psublist2;
                    psublist2 = psublist2->pNext;
                    --uisublist2size;
                } else if (uisublist2size == 0 || !psublist2) {
                    pnext = psublist1;
                    psublist1 = psublist1->pNext;
                    --uisublist1size;
                } else {
                    const NiBound& kP = psublist1->pGeometry->m_kWorldBound;
                    const NiBound& kQ = psublist2->pGeometry->m_kWorldBound;
                    float fP = fX * kP.m_kCenter.x + fY * kP.m_kCenter.y + fZ * kP.m_kCenter.z;
                    float fQ = fX * kQ.m_kCenter.x + fY * kQ.m_kCenter.y + fZ * kQ.m_kCenter.z;
                    if (abGetSortByClosestPoint) {
                        fP -= kP.m_fRadius;
                        fQ -= kQ.m_fRadius;
                    }
                    int iResult = 0;
                    if (fP != fQ)
                        iResult = fQ > fP ? 1 : -1;
                    if (iResult <= 0) {
                        pnext = psublist1;
                        psublist1 = psublist1->pNext;
                        --uisublist1size;
                    } else {
                        pnext = psublist2;
                        psublist2 = psublist2->pNext;
                        --uisublist2size;
                    }
                }
                *pptail = pnext;
                pTail = pnext;
                pptail = &pnext->pNext;
            }
            psublist1 = psublist2;
        }
        pTail->pNext = 0;
        if (uinummerges <= 1)
            bDone = true;
        uisubsize *= 2;
    }
}
}   // namespace ns_PersistentPassList_AlphaSort
