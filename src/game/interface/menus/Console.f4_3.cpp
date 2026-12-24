// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x14125dba0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ReadConsoleFile_char_bool {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;

    uint64_t uiUnknown08;   // meaning unknown
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };

    uint8_t pUnknown10[0x40];   // meaning unknown
};

class BSFile : public NiFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, uint64_t auiBufferSize, bool abArg);
    virtual ~BSFile();
    virtual bool Open(bool abArg1, bool abArg2);   // parameter meaning unknown
    virtual uint64_t GetLine(char* apBuffer, uint64_t auiMaxBytes, wchar_t acMark);

    uint8_t pUnknown50[0x160];   // meaning unknown
};

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT : public Policy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace ConsoleFile
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        uint32_t Add()
        {
            uint32_t uiIndex = Grow();
            if (uiIndex != 0xFFFFFFFF)
                new (static_cast<T*>(this->Allocator::data) + uiIndex) T;
            return uiIndex;
        }

        T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    private:
        uint32_t Grow()
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
    };

}

using namespace ConsoleFile;

namespace
{
    // src: PDB 1.10.155
    class ConsoleMacro
    {
    public:
        ConsoleMacro() : iArgumentCount(0), iLineCount(0) {}
        ConsoleMacro(const char* apName, const char* apCommand, bool abDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Macro;
        BSStringT<char, -1, DynamicMemoryManagementPol> Text;
        int iArgumentCount;
        int iLineCount;
        bool bCommand;
        bool bDefault;
    };

    // src: PDB 1.10.155
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apKey, const char* apCommand, bool abDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Hotkey;
        BSStringT<char, -1, DynamicMemoryManagementPol> Command;
        int eDevice;
        unsigned int uiKey;
        unsigned int uiFlags;
        bool bDefault;
    };

    struct lambda_d8c8190514f3781772220c634c45fc2f
    {
    };

    struct lambda_18d7ce68704a0c0c67912ab68e3b5c97
    {
    };

    uint32_t FindMacro(const char* apName);
    uint32_t FindHotkey(const char* apKey);
}


extern bool bUseConsoleHotkeys_uValue_str;
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray_2;    // ConsoleMacroArray
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> ConsoleHotkeyArray_2;   // ConsoleHotkeyArray

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

uint32_t BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>* apArray);   // BSTArray<ConsoleHotkey>::Add
uint32_t ArrayPartitionRecursive_Console_4(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_Console_4(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
uint32_t ArrayPartitionRecursive_Console(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_Console(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);

namespace
{
// src: PC_PDB_2019 0x14125dba0
uint32_t ReadConsoleFile(const char* apFileName, bool abDefault)
{
    uint32_t uiCount = 0;
    BSFile consoleFile(apFileName, NiFile::READ_ONLY, 0x2800, false);
    if (bUseConsoleHotkeys_uValue_str && consoleFile && consoleFile.Open(false, false))
    {
        bool bMacros = true;
        char pline[0x400];
        while (consoleFile.GetLine(pline, 0x400, '\n'))
        {
            char* pEquals = strchr(pline, '=');
            if (pEquals)
            {
                char* pName = BSStringUtilities::Rstrip(pline);
                char* pCommand = BSStringUtilities::Rstrip(pEquals + 1);
                *pEquals = '\0';
                if (bMacros)
                {
                    uint32_t uiIndex = FindMacro(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = ConsoleMacroArray_2.Add();
                    ConsoleMacroArray_2[uiIndex] = ConsoleMacro(pName, pCommand, abDefault);
                }
                else
                {
                    uint32_t uiIndex = FindHotkey(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add(&ConsoleHotkeyArray_2);
                    ConsoleHotkeyArray_2[uiIndex] = ConsoleHotkey(pName, pCommand, abDefault);
                }
                ++uiCount;
            }
            else if (!_strnicmp(pline, "[Hotkeys]", 9))
            {
                bMacros = false;
            }
        }

        // ConsoleMacroArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_d8c8190514f3781772220c634c45fc2f macroSort = {};
            if (ConsoleMacroArray_2.size > 1)
            {
                uint32_t uiHigh = ConsoleMacroArray_2.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = ArrayPartitionRecursive_Console_4(ConsoleMacroArray_2, macroSort, 0, uiHigh);
                    if (uiPivot > 0)
                        ArrayQuickSortRecursive_Console_4(ConsoleMacroArray_2, macroSort, 0, uiPivot - 1);
                    if (uiPivot < ConsoleMacroArray_2.size - 1)
                        ArrayQuickSortRecursive_Console_4(ConsoleMacroArray_2, macroSort, uiPivot + 1, uiHigh);
                }
            }
        }

        // ConsoleHotkeyArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_18d7ce68704a0c0c67912ab68e3b5c97 hotkeySort = {};
            if (ConsoleHotkeyArray_2.size > 1)
            {
                uint32_t uiHigh = ConsoleHotkeyArray_2.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = ArrayPartitionRecursive_Console(ConsoleHotkeyArray_2, hotkeySort, 0, uiHigh);
                    if (uiPivot > 0)
                        ArrayQuickSortRecursive_Console(ConsoleHotkeyArray_2, hotkeySort, 0, uiPivot - 1);
                    if (uiPivot < ConsoleHotkeyArray_2.size - 1)
                        ArrayQuickSortRecursive_Console(ConsoleHotkeyArray_2, hotkeySort, uiPivot + 1, uiHigh);
                }
            }
        }
    }
    return uiCount;
}
}
}   // namespace ns_ReadConsoleFile_char_bool
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
