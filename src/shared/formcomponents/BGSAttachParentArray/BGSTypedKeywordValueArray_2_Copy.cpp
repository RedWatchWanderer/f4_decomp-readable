#include "f4_common.h"
#include "TESForm.h"
#include "NewOverloads.h"

// src: PC_PDB_2019 0x140048b90
// Shared/FormComponents/BGSAttachParentArray.cpp


class BGSTypedKeywordValue
{
public:
    BGSTypedKeywordValue() : KeywordIndex(0xFFFF) {}

    unsigned short KeywordIndex; // 0x00
};

class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

void BGSTypedKeywordValueArray::Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner)
{
    delete[] pArray;
    pArray = 0;
    uiSize = 0;

    uiSize = arCopyFrom.uiSize;
    pArray = new BGSTypedKeywordValue[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i)
        pArray[i] = arCopyFrom.pArray[i];
}
