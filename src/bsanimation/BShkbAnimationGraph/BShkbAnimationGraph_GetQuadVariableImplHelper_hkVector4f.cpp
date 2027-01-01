#include "f4_common.h"
#include "hkPlanarPrelude.h"

class BSFixedString
{
public:
    const char* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* Key;
    int Value;
    VariableEntry* pNext;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int mNameToVariableID_uiSize;
    unsigned char tableState[8];
    VariableEntry* mNameToVariableID_pTerminator;
    unsigned char allocator[8];
    VariableEntry* mNameToVariableID_pTable;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetQuadVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b420
template<> bool BShkbAnimationGraph::GetQuadVariableImplHelper<hkVector4f>(const BSFixedString& arVarName, hkVector4f& arVal) const
{
    hkbVariableValueSet* pvalueSet = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!pvalueSet) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.pData), 0);
    Entry* found = 0;
    if (db->mNameToVariableID_pTable)
    {
        Entry* it = db->mNameToVariableID_pTable + (hash & (db->mNameToVariableID_uiSize - 1));
        if (it && it->pNext)
        {
            do
            {
                if (it->Key == arVarName.pData) { found = it; break; }
                it = it->pNext;
            } while (it && it != db->mNameToVariableID_pTerminator);
        }
    }
    bool ok = found != 0;
    int ivarID;
    if (ok) ivarID = found->Value;
    if (!ok) return false;
    if (ivarID < 0 || ivarID >= pvalueSet->m_wordVariableValues.getSize()) return false;
    arVal = pvalueSet->m_quadVariableValues[pvalueSet->m_wordVariableValues[ivarID]];
    return true;
}

