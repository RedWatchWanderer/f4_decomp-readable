// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141dad880
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_ScaleSkinBones {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct hkBitField
{
    uint32_t* words;

    bool get(int index) const
    {
        return ((words[index >> 5] >> (index & 0x1f)) & 1) != 0;
    }
};

class NiAVObject
{
public:
    uint8_t pad00[0x10];
    BSFixedString name;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class TablePolicy>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint8_t pad00[0x0c];
    uint32_t size;
    uint8_t pad10[0x08];
    Entry* sentinel;
    uint8_t pad20[0x08];
    Entry* entries;

    const Entry* FindEntry(const Key& arKey, uint32_t auiHash) const;
    bool GetAt(const Key& arKey, Value& arValue) const;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* apCRC, BSStringPool::Entry* apData, uint32_t auiSeed);
uint16_t BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3(BSTArrayHeapAllocator* apArray, NiPoint3 aPoint);

template <class Key, class Value, template <class, class> class TablePolicy>
inline const typename BSTHashMap<Key, Value, TablePolicy>::Entry*
BSTHashMap<Key, Value, TablePolicy>::FindEntry(const Key& arKey, uint32_t auiHash) const
{
    const Entry* pEntries = entries;
    const Entry* pMatch = 0;
    if (pEntries)
    {
        const Entry* pEntry = pEntries + ((size - 1) & auiHash);
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key.pData == arKey.pData)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != sentinel);
        }
    }
    return pMatch;
}

template <class Key, class Value, template <class, class> class TablePolicy>
inline bool BSTHashMap<Key, Value, TablePolicy>::GetAt(const Key& arKey, Value& arValue) const
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiHash, arKey.pData, 0);
    const Entry* pEntry = FindEntry(arKey, uiHash);
    bool bFound = (pEntry != 0);
    if (bFound)
    {
        arValue = pEntry->value;
    }
    return bFound;
}

namespace BSClothUtils
{
class BSTransformSet
{
public:
    // src: PC_PDB_2019 0x141dad880
    void ScaleSkinBones(
        const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
        const hkBitField& arTransformScaleInterested);

    uint8_t pad00[0x88];
    NiAVObject** BoneMapData;
    uint8_t pad90[0x08];
    uint32_t BoneMapSize;
    BSTArrayHeapAllocator SkinBoneScalesAllocator;
    BSTArrayBase SkinBoneScalesBase;
    uint16_t* SkinBoneScalesIndices;
};

void BSTransformSet::ScaleSkinBones(
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
    const hkBitField& arTransformScaleInterested)
{
    if (SkinBoneScalesAllocator.data)
    {
        SkinBoneScalesAllocator.Deallocate();
        SkinBoneScalesBase.size = 0;
    }

    for (uint32_t i = 0; i < BoneMapSize; ++i)
    {
        SkinBoneScalesIndices[i] = 0xffff;

        NiAVObject* pBone = BoneMapData[i];
        if (pBone && arTransformScaleInterested.get(static_cast<int>(i)))
        {
            NiPoint3 scale;
            if (arBoneScaleMap.GetAt(pBone->name, scale))
            {
                SkinBoneScalesIndices[i] = BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3(&SkinBoneScalesAllocator, scale);
            }
        }
    }
}
}
}   // namespace ns_BSClothUtils_BSTransformSet_ScaleSkinBones
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
