#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection {
public:
    struct REF_COL_DATA {
        NiPoint3 location;
        NiPoint3 angle;
        float scale;
        REF_COL_DATA() : location(NiPoint3_ZERO), angle(NiPoint3_ZERO), scale(-1.0f) {}
        bool operator==(const REF_COL_DATA& rhs) const { return memcmp(this, &rhs, sizeof(REF_COL_DATA)) == 0; }
    };
};

template <>
class BSSimpleList<BGSStaticCollection::REF_COL_DATA> {
public:
    typedef BGSStaticCollection::REF_COL_DATA T;
    T m_item;
    BSSimpleList* m_pkNext;

    BSSimpleList(const T& item) : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t n) {
        return MemoryManager::Instance().Allocate(n, 0, false);
    }

    void AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg);
};

// src: PC_PDB_2019 0x140303dc0
void BSSimpleList<BGSStaticCollection::REF_COL_DATA>::AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg) {
    if (item == T())
        return;
    if (!(m_item == T())) {
        BSSimpleList* pkTmp;
        if (apAllocateFn)
            pkTmp = apAllocateFn(m_item, apArg);
        else
            pkTmp = new BSSimpleList(m_item);
        pkTmp->m_pkNext = m_pkNext;
        m_pkNext = pkTmp;
    }
    m_item = item;
}
