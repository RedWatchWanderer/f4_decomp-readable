#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "ENUM_FORM_ID.h"

// src: PC_PDB_2019 (the game's global operator delete, 0x140003110)
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// TESForm.h provides the field layout; the static lookup is in the symbol map.
class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ScriptVariable;

enum COMPILER_NAME : unsigned int;
enum SCRIPT_ERROR : unsigned int;
enum SCRIPT_OUTPUT : unsigned int;

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>: pString, sLen, sMaxLen)
template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = nullptr;
        }
    }
    bool Set(const T* apString, uint64_t auiLength = 0);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PC_PDB_2019 (SCRIPT_REFERENCED_OBJECT, 32 bytes)
struct SCRIPT_REFERENCED_OBJECT
{
    SCRIPT_REFERENCED_OBJECT() : pForm(nullptr), uiVariableID(0) {}

    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;
    TESForm* pForm;
    unsigned int uiVariableID;
};

// src: PC_PDB_2019 (SCRIPT_WORD, 536 bytes)
struct SCRIPT_WORD
{
    char pText[512];  // Token text passed to form lookup and copied into the reference entry.
    unsigned int uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    unsigned int uiVariableID;
    TESForm* pForm;
};

// SCRIPT_HEADER has 20 bytes in ScriptCompileData. The reference count is at +4.
struct SCRIPT_HEADER
{
    unsigned int variableCount;  // meaning unknown
    unsigned int refObjectCount;  // meaning unknown
    unsigned int dataSize;  // meaning unknown
    unsigned int m_uiLastID;  // meaning unknown
    unsigned int uiUnknown10;  // meaning unknown
};

// src: PC_PDB_2019 (ScriptCompileData, 136 bytes; only the fields used here)
class ScriptCompileData
{
public:
    bool GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);

    const char* input;
    unsigned int uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
};

TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern TESForm* pPlayer_2;

// src: PC_PDB_2019 0x1404e7620
bool ScriptCompileData::GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef)
{
    unsigned int n = 1;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects; pList && pList->m_item; pList = pList->m_pkNext, ++n)
    {
        const char* pName = pList->m_item->cEditorID.pString ? pList->m_item->cEditorID.pString : "";
        if (apCurrentWord)
        {
            if (_stricmp(pName, apCurrentWord->pText))
                continue;
        }
        else if (pList->m_item->cEditorID.pString)
            continue;

        apCurrentWord->uiRefObjectIndex = n;
        apCurrentWord->pForm = pList->m_item->pForm;
        if (abAddRefVariable)
            pList->m_item->uiVariableID = apCurrentWord->uiVariableID;
        else
            apCurrentWord->uiVariableID = pList->m_item->uiVariableID;
        return true;
    }

    SCRIPT_REFERENCED_OBJECT* pRefObject = new SCRIPT_REFERENCED_OBJECT;
    bool bSuccess;
    // Q14: The ordered comparison preserves the second flag check.
    if (abAddRefVariable <= false)
    {
        if (_stricmp(apCurrentWord->pText, "Player") == 0)
        {
            pRefObject->pForm = pPlayer_2;
        }
        else
        {
            TESForm* pForm = TESForm_GetFormByEditorID_char(apCurrentWord->pText);
            pRefObject->pForm = pForm;
            if (pForm && pForm->cFormType == GMST_ID)
            {
                pRefObject->pForm = nullptr;
                pForm = nullptr;
            }
            if (!pForm)
            {
                char* pstop = nullptr;
                unsigned int uiFormID = static_cast<unsigned int>(_strtoui64(apCurrentWord->pText, &pstop, 16));
                if (!uiFormID || !pstop || *pstop || !(pRefObject->pForm = TESForm::GetFormByNumericID(uiFormID)))
                {
                    pForm = TESForm_GetFormByEditorID_char(apCurrentWord->pText);
                    if (pForm)
                        pRefObject->pForm = pForm;
                    else if (!abAllowUnknownRef)
                    {
                        delete pRefObject;
                        bSuccess = false;
                        goto Complete;
                    }
                }
            }
        }
    }
    if (abAddRefVariable)
    {
        pRefObject->pForm = nullptr;
        pRefObject->uiVariableID = apCurrentWord->uiVariableID;
    }
    else
    {
        apCurrentWord->pForm = pRefObject->pForm;
        pRefObject->uiVariableID = 0;
    }

    pRefObject->cEditorID.Set(apCurrentWord->pText);
    ++header.refObjectCount;

    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pTail = &listRefObjects;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;
    if (pTail->m_item)
    {
        const BSSimpleList<SCRIPT_REFERENCED_OBJECT*> entry = {pRefObject, nullptr};
        pTail->m_pkNext = new BSSimpleList<SCRIPT_REFERENCED_OBJECT*>(entry);
    }
    else
    {
        pTail->m_item = pRefObject;
    }
    // Q14: Set the result before copying the count into the word.
    bSuccess = true;
    apCurrentWord->uiRefObjectIndex = header.refObjectCount;
Complete:
    return bSuccess;
}
