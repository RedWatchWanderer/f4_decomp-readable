// Functions of shared/tesforms/gameplay/TESScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "CHUNK_ID.h"
#include "layout/BSStringT_char_DynamicMemoryManagementPol.h"

class TESFile;
// @f4 0x140558150  shared/tesforms/gameplay/TESScriptVariable.cpp:27
struct ScriptVariable
{
	unsigned __int64 u0;
	unsigned char data_bIsInteger;
	char pad09[0x7];
	unsigned __int64 cName_pString;
	unsigned int u18;
    void Load(TESFile* object2);
};


ScriptVariable* ScriptVariable_ctor_TESScriptVariable(ScriptVariable* apThis)
{
	apThis->u0 = 0;
	apThis->data_bIsInteger = 0;
	apThis->cName_pString = 0;
	apThis->u18 = 0;
	return apThis;
}

// @f4 0x140558170  shared/tesforms/gameplay/TESScriptVariable.cpp:31
struct DestString {
    char* pString;
    unsigned int length;
};

struct Dest {
    int data_uiID;
    float data_fValue;
    char data_bIsInteger;
    char unk09;
    short unk0a;
    int unk0c;
    DestString cName;
};

struct Src {
    int data_uiID;
    float data_fValue;
    char data_bIsInteger;
    char unk09;
    short unk0a;
    int unk0c;
    const char* cName_pString;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(DestString* str, const char* text, unsigned int length);


// Initializes a destination record from a source record and its text.
Dest* ScriptVariable_ctor_TESScriptVariable_2(Dest* dest, const Src* apCopy) {
    dest->data_uiID = 0;
    dest->data_fValue = 0;
    dest->data_bIsInteger = 0;
    DestString& text = dest->cName;
    text.pString = 0;
    text.length = 0;
    dest->data_uiID = apCopy->data_uiID;
    dest->data_fValue = apCopy->data_fValue;
    dest->data_bIsInteger = apCopy->data_bIsInteger;
    const char* name = apCopy->cName_pString ? apCopy->cName_pString : "";
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&dest->cName, name, 0);
    return dest;
}

// @f4 0x140558220  shared/tesforms/gameplay/TESScriptVariable.cpp:75
uint32_t TESFile_GetTESChunk(void*);
void TESFile_GetChunkData_uint(void*, void*, uint32_t);

void ScriptVariable::Load(TESFile* apFile)
{
    if (apFile != 0) {
        if (TESFile_GetTESChunk(apFile) == SLSD_ID) {
            TESFile_GetChunkData_uint(apFile, this, 12);
        }
    }
}

// @f4 0x140558280  bscore/bsstring.h:563
// Compares two nullable text pointers without regard to case. A null right-hand text
// matches only a null left-hand text; an empty right-hand text matches any left-hand text.
// src: reasoned name (no RTTI, symbol or string in the executable names this helper)

inline int CompareNullableText(const char* const* lhs, const char* rhs)
{
    const char* safe = *lhs ? *lhs : "";
    if (rhs)
        return _stricmp(safe, rhs);
    return *lhs != 0;
}

bool CompareNullableTextEqual(const char* const* lhs, const layout::BSStringT_char_DynamicMemoryManagementPol* arString)
{
    return CompareNullableText(lhs, arString->pString ? arString->pString : "") == 0;
}

// @f4 0x1405582e0  bscore/bsstring.h:569
struct FixedString {
    const char* pString;

    const char* c_str() const { return pString ? pString : ""; }
};

// Whether two fixed strings differ, ignoring case.
bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_TESScriptVariable(const FixedString* left, const FixedString* arString)
{
    const char* rightText = arString->c_str();
    const char* leftText = left->c_str();
    int result;
    if (rightText)
        result = _stricmp(leftText, rightText);
    else
        result = left->pString != 0;
    return result != 0;
}
