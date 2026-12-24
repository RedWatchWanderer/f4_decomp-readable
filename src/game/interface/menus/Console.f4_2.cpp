// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x14125b4a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Console_ExecuteCommand {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol {
public:
    ~DynamicMemoryManagementPol() {
        char* p = this->pData;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
            this->pData = 0;
        }
    }

    char* pData;
    uint16_t usSize;
    uint16_t usMaxSize;
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    const CharT* Get() const {
        return this->pData ? this->pData : "";
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& aOther) const { return pCur != aOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* operator->() const { return pCur; }
        T& operator*() const { return *pCur; }
    };

    ~BSTArray() {
        Clear();
    }

    void Clear() {
        T* pItems = static_cast<T*>(this->QBuffer());
        if (pItems) {
            if (this->size) {
                size_t count = this->size;
                do {
                    pItems->~T();
                    ++pItems;
                } while (--count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add();

    T& operator[](uint32_t index) {
        return static_cast<T*>(this->QBuffer())[index];
    }

    Iterator begin() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()));
    }

    Iterator end() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()) + this->size);
    }
};

namespace BSStringUtilities {
    template <class StringT, class Allocator>
    void SplitString(const char* apInput, const char* apDelimiter, BSTArray<StringT, Allocator>& aOut, bool abKeepEmpty);
}

class Script {
public:
    uint8_t data[0x80];
    void SetText(const char* apText);
};

struct ConsoleCommand {
    Script kCommandScript;
    Script kConditionScript;
};

class ConsoleLog {
public:
    uint8_t pad00[0x18];
    bool bField18;
    void PrintLine(const char* apFormat, ...);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
};

namespace InterfaceStrings {
    const BSFixedString& QConsole();
}

class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace {
    bool ProcessCommand(const char* apCommand, char* apBuffer, uint32_t aBufferSize);
}

class Console {
public:
    static void ExecuteCommand(const char* apCommand);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern bool Main_bGameDataLoaded;
extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;
extern BSTArray<ConsoleCommand, BSTArrayHeapAllocator> Console_QueuedCommandArray;

struct AutoThreadState {
    uint32_t uiSavedState;
    AutoThreadState(uint32_t aNewState) : uiSavedState(etMemContextS_2) {
        etMemContextS_2 = aNewState;
    }
    ~AutoThreadState() {
        etMemContextS_2 = uiSavedState;
    }
};

// src: PC_PDB_2019 0x14125b4a0
void Console::ExecuteCommand(const char* apCommand) {
    AutoThreadState kThreadState(0x42);

    if (!Main_bGameDataLoaded) {
        Main::DoBeforeNewOrLoad();
    }

    UI* pUI = BSTSingletonSDMBase_pinstanceS_26;
    ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_54;
    pLog->bField18 = !pUI->GetMenuOpen(InterfaceStrings::QConsole());
    BSTSingletonSDMBase_pinstanceS_54->PrintLine(apCommand);

    char processedCommand[1024];
    if (ProcessCommand(apCommand, processedCommand, sizeof(processedCommand))) {
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator> commandArray;
        BSStringUtilities::SplitString(processedCommand, "ForEachRef[", commandArray, false);

        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pforEachCommand = commandArray.begin();
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pEnd = commandArray.end();
        while (pforEachCommand != pEnd) {
            uint32_t uiCmdIndex = Console_QueuedCommandArray.Add();
            const char* pCommandText = pforEachCommand->Get();

            if (pCommandText != commandArray[0].Get() || _strnicmp(processedCommand, "ForEachRef[", 11) == 0) {
                const char* pEndBracket = strchr(pCommandText, ']');
                if (pEndBracket) {
                    char conditionText[1024];
                    memset(conditionText, 0, sizeof(conditionText));
                    strcpy_s(conditionText, sizeof(conditionText),
                             (pCommandText != pEndBracket)
                                 ? "float fresult\nref refr\nset refr to GetSelectedRef\nset fresult to "
                                 : "");
                    strncat_s(conditionText, sizeof(conditionText), pCommandText,
                              static_cast<uint32_t>(pEndBracket - pCommandText));
                    ConsoleCommand* pconsoleCommand = &Console_QueuedCommandArray[uiCmdIndex];
                    pconsoleCommand->kConditionScript.SetText(conditionText);
                    pCommandText = pEndBracket + 1;
                }
            }

            ConsoleCommand* pconsoleCommand = &Console_QueuedCommandArray[uiCmdIndex];
            pconsoleCommand->kCommandScript.SetText(pCommandText);
            ++pforEachCommand;
        }
    }

    BSTSingletonSDMBase_pinstanceS_54->bField18 = false;
}
}   // namespace ns_Console_ExecuteCommand
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
