// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142c07b60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_atexit_BSScript_ByteCode_Argument_NoneArgument {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A value with its kind; three of the kinds keep a string.
#pragma pack(push, 4)
struct TypedValue
{
    enum { Kind_String1 = 1, Kind_String2 = 2, Kind_String8 = 8 };

    ~TypedValue()
    {
        switch (kind)
        {
        case Kind_String1:
        case Kind_String2:
        case Kind_String8:
            AsString().~BSFixedString();
            break;
        }
    }

    uint32_t kind;
    uint64_t data;

    BSFixedString& AsString() { return *reinterpret_cast<BSFixedString*>(&data); }
};
#pragma pack(pop)
extern TypedValue BSScript_ByteCode_Argument_NoneArgument;

// Exit-time destructor of the global value.
void atexit_BSScript_ByteCode_Argument_NoneArgument()
{
    BSScript_ByteCode_Argument_NoneArgument.~TypedValue();
}
}   // namespace ns_atexit_BSScript_ByteCode_Argument_NoneArgument
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
