// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Setting.h"

// @f4 0x140fb1090
namespace ns_Explosion_AddLimbTarget {
class ActorValueInfo;
class TESObjectREFR;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = -1
};
}

enum MEM_CONTEXT {
    MEM_CONTEXT_EXPLOSION = 0x5d
};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce = false, const char* apFile = 0, int aiLine = 0)
        : eOldContext(etMemContextS_2) {
        (void)abForce;
        (void)apFile;
        (void)aiLine;
        etMemContextS_2 = static_cast<uint32_t>(aeContext);
    }

    ~AutoMemContext() {
        etMemContextS_2 = eOldContext;
    }

    uint32_t eOldContext;
};

class Explosion {
public:
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;

        bool operator==(const ActorValueInfo* apCondition) const {
            return pLimbCondition == apCondition;
        }
    };

    class ExplosionTarget;

private:
    void AddLimbTarget(ExplosionTarget& arTarget, const ExplodedLimb& arLimb);
};

template <>
class BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    Explosion::ExplodedLimb* QBuffer() { return static_cast<Explosion::ExplodedLimb*>(data); }
    const Explosion::ExplodedLimb* QBuffer() const { return static_cast<const Explosion::ExplodedLimb*>(data); }
    Explosion::ExplodedLimb& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
    const Explosion::ExplodedLimb& operator[](uint32_t auiIndex) const { return QBuffer()[auiIndex]; }
    Explosion::ExplodedLimb& GetLast() { return QBuffer()[size - 1]; }
    void RemoveLast() { --size; }
    bool Insert(uint32_t auiIndex, const Explosion::ExplodedLimb& arItem);
};

class Explosion::ExplosionTarget {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    unsigned int uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
};

template <class T, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, uint32_t auiStart = 0) {
    uint32_t uiFound = 0xFFFFFFFF;
    uint32_t uiCount = arArray.QSize();
    for (uint32_t i = auiStart; i < uiCount && uiFound == 0xFFFFFFFF; ++i) {
        if (arArray[i] == arKey) {
            uiFound = i;
        }
    }
    return uiFound;
}

template <class T, class Compare, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const Compare& arCompare);

template <class T, class Compare, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, const Compare& arCompare) {
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, arCompare);
    if (uiIndex != 0xFFFFFFFF) {
        arArray.Insert(uiIndex, arItem);
    }
    return uiIndex;
}

int LimbSortFunction(const Explosion::ExplodedLimb& arLhs, const Explosion::ExplodedLimb& arRhs);

// src: PC_PDB_2019 0x140fb1090
void Explosion::AddLimbTarget(ExplosionTarget& arTarget, const ExplodedLimb& arLimb) {
    AutoMemContext memContext(MEM_CONTEXT_EXPLOSION);

    uint32_t uiFound = Find(arTarget.LimbArray, arLimb.pLimbCondition);
    if (uiFound < 0xFFFFFFFF) {
        if (arLimb.fDistance < arTarget.LimbArray[uiFound].fDistance) {
            arTarget.LimbArray[uiFound] = arLimb;
        }
    } else {
        if (arTarget.LimbArray.QSize() >= 2) {
            if (arTarget.LimbArray.GetLast().fDistance > arLimb.fDistance) {
                arTarget.LimbArray.RemoveLast();
                SortedInsert(arTarget.LimbArray, arLimb, LimbSortFunction);
            }
        } else {
            SortedInsert(arTarget.LimbArray, arLimb, LimbSortFunction);
        }
    }
}
}   // namespace ns_Explosion_AddLimbTarget
