// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x14125d950
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FindMacro_char_bool {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14125d950 (function name, parameters)
// src: PDB 1.10.155 (ConsoleMacro and BSStringT layouts)

namespace
{

struct ConsoleMacroString
{
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class ConsoleMacro
{
public:
    const char* QMacro() const { return Macro.QString(); }
    bool QCommand() const { return bCommand; }

    ConsoleMacroString Macro;
    ConsoleMacroString Text;
    int32_t iArgumentCount;
    int32_t iLineCount;
    bool bCommand;
    bool bDefault;
};

template <class T, class TFunctor, class TAllocator, class TFind>
uint32_t Find(const BSTArray<T, TAllocator>& aArray, const TFind& aFind, uint32_t auiStartIndex, const TFunctor& aFunctor)
{
    uint32_t uiResult = static_cast<uint32_t>(-1);
    const uint32_t uiCount = aArray.size;
    for (uint32_t uiIndex = auiStartIndex; uiIndex < uiCount && uiResult == static_cast<uint32_t>(-1); ++uiIndex)
    {
        if (aFunctor(static_cast<const T*>(aArray.QBuffer())[uiIndex], aFind))
        {
            uiResult = uiIndex;
        }
    }
    return uiResult;
}

}

extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray_2;

namespace
{

// src: PC_PDB_2019 0x14125d950
unsigned int FindMacro(const char* apMacro, bool abFindCommands)
{
    return Find(ConsoleMacroArray_2, apMacro, 0, [&abFindCommands](const ConsoleMacro& arMacro, const char* apName) -> bool {
        return (abFindCommands || !arMacro.QCommand())
            ? (_stricmp(arMacro.QCommand() ? arMacro.QMacro() + 1 : arMacro.QMacro(), apName) == 0)
            : false;
    });
}

}
}   // namespace ns_FindMacro_char_bool
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14125e510
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ProcessMacros {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x14125e510 (`anonymous namespace'::ProcessMacros, Game/Interface/Menus/Console.cpp)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringUtilities {
bool IsWhitespace(char acChar);
}

// The heap string the macro table stores (layout of BSStringT<char,-1,DynamicMemoryManagementPol>).
// src: PC_PDB_2019 class layout BSStringT<char,-1,DynamicMemoryManagementPol>
class ConsoleMacroString {
public:
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace {

// src: PC_PDB_2019 class layout `anonymous-namespace'::ConsoleMacro
class ConsoleMacro {
public:
    ConsoleMacroString Macro;
    ConsoleMacroString Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;
};

}

extern const char* pConsoleWordDelimiters_2;                                   // pConsoleWordDelimiters
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray_2; // the console's macro table

// Index of the first item from aiStartIndex on that the functor accepts, or 0xffffffff.
// src: PC_PDB_2019 0x1412603d0 (Find, bscore/bstarrayalg.h)
template <class T, class Functor, class Allocator, class Value>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned int aiStartIndex,
                         const Functor& arFunctor)
{
    unsigned int uiIndex = 0xffffffff;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = aiStartIndex; i < uiSize && uiIndex == 0xffffffff; ++i) {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

// Copies the next word of the input (up to a delimiter, or apEnd) into apOutput and moves the input past it.
// src: PC_PDB_2019 0x14125d710 (`anonymous namespace'::GetNextWord)
// @f4-second-body 0x14125d710
uint8_t GetNextWord_char_char_char_char_bool(const char*& arpInput, char* apOutput, const char* apDelimiters, const char* apEnd, bool abSkipWhitespace)
{
    while (abSkipWhitespace && BSStringUtilities::IsWhitespace(*arpInput))
        ++arpInput;
    const char* pDelimiter = strpbrk(arpInput, apDelimiters);
    if (apEnd && (apEnd < pDelimiter || !pDelimiter))
        pDelimiter = apEnd;
    int iLength = pDelimiter ? static_cast<int>(pDelimiter - arpInput) : static_cast<int>(strlen(arpInput));
    iLength = iLength > 1023 ? 1023 : (iLength < 0 ? 0 : iLength);
    size_t uiLength = iLength;
    strncpy_s(apOutput, uiLength + 1, arpInput, uiLength);
    apOutput[uiLength] = '\0';
    arpInput = pDelimiter ? pDelimiter + 1 : arpInput + uiLength;
    return pDelimiter || iLength > 0;
}

// Index of the macro named apMacro; command macros (stored with a prefix character) only when abFindCommands.
// src: PC_PDB_2019 0x14125d950 (`anonymous namespace'::FindMacro)
// @f4-second-body 0x14125d950
unsigned int FindMacro_char_bool(const char* apMacro, bool abFindCommands)
{
    return Find(ConsoleMacroArray_2, apMacro, 0, [&abFindCommands](const ConsoleMacro& arMacro, const char* apName) -> bool {
        return (!abFindCommands && arMacro.bCommand)
            ? false
            : _stricmp(arMacro.bCommand ? arMacro.Macro.QString() + 1 : arMacro.Macro.QString(), apName) == 0;
    });
}

namespace {

// True for a null or empty string.
inline bool IsEmpty(const char* apString)
{
    return !apString || !*apString;
}

}

// Expands the console macros in the input line into the output buffer; returns how many it expanded.
// src: PC_PDB_2019 0x14125e510
unsigned int ProcessMacros_char_char_u_int(const char* apInput, char* apOutput, unsigned int auiOutputSize)
{
    char pword[1024];
    unsigned int uiCount = 0;
    const char* pPrevious = NULL;
    const char* pObjectStart = apInput;
    const char* pStatementStart = apInput;
    while (GetNextWord_char_char_char_char_bool(apInput, pword, pConsoleWordDelimiters_2, NULL, true)) {
        unsigned int uiMacro =
            FindMacro_char_bool(pword, !pPrevious || pPrevious[-1] == ';' || _strnicmp(pStatementStart, "ForEachRef[", 11) == 0);
        if (uiMacro < 0xffffffff) {
            const ConsoleMacro& kMacro = static_cast<const ConsoleMacro*>(ConsoleMacroArray_2.QBuffer())[uiMacro];
            char macroText[1024];
            memset(macroText, 0, sizeof(macroText));
            if (kMacro.iLineCount > 1 && pPrevious && pPrevious[-1] == '.') {
                // Every line of the macro is applied to the object named before the dot.
                char pobject[1024];
                memset(pobject, 0, sizeof(pobject));
                strncpy_s(pobject, pPrevious - pObjectStart + 1, pObjectStart, pPrevious - pObjectStart);
                const char* pLine = kMacro.Text.QString();
                while (GetNextWord_char_char_char_char_bool(pLine, pword, ";", NULL, true)) {
                    strcat_s(macroText, sizeof(macroText), pword);
                    strcat_s(macroText, sizeof(macroText), IsEmpty(pLine) ? "" : ";");
                    strcat_s(macroText, sizeof(macroText), IsEmpty(pLine) ? "" : pobject);
                }
            } else {
                strcpy_s(macroText, sizeof(macroText), kMacro.Text.QString());
            }

            if (kMacro.iArgumentCount > 0) {
                // The arguments follow the macro name up to the end of the statement.
                char parguments[9][1024];
                memset(parguments, 0, sizeof(parguments));
                const char* pEnd = strchr(apInput - 1, ';');
                for (int i = 0; i < kMacro.iArgumentCount; ++i)
                    GetNextWord_char_char_char_char_bool(apInput, parguments[i], " ;", pEnd, true);

                // Each %N in the text is replaced by argument N, or by its =(default).
                const char* pText = macroText;
                while (GetNextWord_char_char_char_char_bool(pText, pword, "%", NULL, false)) {
                    int iArgument = IsEmpty(pText) ? 0 : *pText++ - '0';
                    strcat_s(apOutput, auiOutputSize, pword);
                    if (pText[0] != '=' || pText[1] != '(' || !GetNextWord_char_char_char_char_bool(pText += 2, pword, ")", NULL, true))
                        pword[0] = '\0';
                    strcat_s(apOutput, auiOutputSize,
                             (iArgument >= 1 && iArgument <= 9 && !IsEmpty(parguments[iArgument - 1])) ? parguments[iArgument - 1] : pword);
                }
            } else {
                strcat_s(apOutput, auiOutputSize, macroText);
            }
            ++uiCount;
        } else {
            strcat_s(apOutput, auiOutputSize, pword);
        }

        // Copy the delimiter that ended the word, unless the input ended without one.
        strncat_s(apOutput, auiOutputSize,
                  (IsEmpty(apInput) && !strchr(pConsoleWordDelimiters_2, apInput[-1])) ? apInput : apInput - 1, 1);
        pObjectStart = pPrevious ? pPrevious : pObjectStart;
        if (pPrevious && apInput[-1] == ';')
            pStatementStart = apInput;
        pPrevious = apInput;
    }
    return uiCount;
}
}   // namespace ns_ProcessMacros
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
