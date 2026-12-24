// Functions of shared/tesforms/gameplay/TESScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140558150
namespace ns_ScriptVariable_ctor_void {
struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned int u18;
};


Object* ScriptVariable_ctor_void(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_ScriptVariable_ctor_void

// @f4 0x140558170
namespace ns_ScriptVariable_ctor_ScriptVariable {
struct DestString {
    char* data;
    unsigned int length;
};

struct Dest {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    DestString text;
};

struct Src {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    const char* text;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(DestString* str, const char* text, unsigned int length);

extern const char string_2;

// Initializes a destination record from a source record and its text.
Dest* ScriptVariable_ctor_ScriptVariable(Dest* dest, const Src* src) {
    dest->a = 0;
    dest->b = 0;
    dest->c = 0;
    DestString& text = dest->text;
    text.data = 0;
    text.length = 0;
    dest->a = src->a;
    dest->b = src->b;
    dest->c = src->c;
    const char* name = src->text ? src->text : &string_2;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&dest->text, name, 0);
    return dest;
}
}   // namespace ns_ScriptVariable_ctor_ScriptVariable

// @f4 0x140558220
namespace ns_ScriptVariable_Load {
uint32_t TESFile_GetTESChunk(void*);
void TESFile_GetChunkData_void_u_int(void*, void*, uint32_t);

void ScriptVariable_Load(void* object, void* object2)
{
    if (object2 != 0) {
        if (TESFile_GetTESChunk(object2) == 0x44534c53) {
            TESFile_GetChunkData_void_u_int(object2, object, 12);
        }
    }
}
}   // namespace ns_ScriptVariable_Load

// @f4 0x140558280
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_eq_BSStringT_char_1_DynamicMemoryManagementPol {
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

bool CompareNullableTextEqual(const char* const* lhs, const char* const* rhs)
{
    return CompareNullableText(lhs, *rhs ? *rhs : "") == 0;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_eq_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x1405582e0
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSStringT_char_1_DynamicMemoryManagementPol {
struct FixedString {
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

// Whether two fixed strings differ, ignoring case.
bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSStringT_char_1_DynamicMemoryManagementPol(const FixedString* left, const FixedString* right)
{
    const char* rightText = right->c_str();
    const char* leftText = left->c_str();
    int result;
    if (rightText)
        result = _stricmp(leftText, rightText);
    else
        result = left->data != 0;
    return result != 0;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSStringT_char_1_DynamicMemoryManagementPol
