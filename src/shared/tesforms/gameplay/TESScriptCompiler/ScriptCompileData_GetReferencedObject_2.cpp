#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "types/SCRIPT_HEADER.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/Script.h"

template<class T0, int V1> class DynamicMemoryManagementPol;
template<class T0, int V1, template<class, int> class T2> class BSStringT;
struct SCRIPT_LINE;
struct SCRIPT_REFERENCED_OBJECT;
class ScriptCompileData;
struct ScriptVariable;
enum COMPILER_NAME {};   // enumerators are not in the PDB facts
enum SCRIPT_ERROR {};   // enumerators are not in the PDB facts
enum SCRIPT_OUTPUT {};   // enumerators are not in the PDB facts
template<> class DynamicMemoryManagementPol<char,-1>
{
public:
};
template<> class BSStringT<char,-1, ::DynamicMemoryManagementPol> : public DynamicMemoryManagementPol<char,-1>
{
public:
    char* pString;   // 0x0
    unsigned short sLen;   // 0x8
    unsigned short sMaxLen;   // 0xa
};
class ScriptCompileData
{
public:
    SCRIPT_REFERENCED_OBJECT * GetReferencedObject(unsigned int aiIndex);   // the target
    const char* input;   // 0x0
    unsigned int uiInputOffset;   // 0x8
    COMPILER_NAME eCompilerIndex;   // 0xc
    BSStringT<char,-1, ::DynamicMemoryManagementPol> cScriptName;   // 0x10
    SCRIPT_ERROR eLastError;   // 0x20
    bool bIsPartialScript;   // 0x24
    unsigned int uiLastLineNumber;   // 0x28
    char* pOutput;   // 0x30
    unsigned int uiOutputOffset;   // 0x38
    SCRIPT_HEADER header;   // 0x3c
    BSSimpleList<ScriptVariable *> listVariables;   // 0x50
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;   // 0x60
    Script* pCurrentScript;   // 0x70
    BSSimpleList<SCRIPT_LINE *> listLines;   // 0x78
};
struct ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;
struct SCRIPT_LINE;

static inline bool IsEmpty(const BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * apList)
{
    return apList->m_pkNext == NULL && apList->m_item == NULL;
}

// src: PC_PDB_2019 0x1404e78a0
SCRIPT_REFERENCED_OBJECT * ScriptCompileData::GetReferencedObject(unsigned int aiIndex)
{
    if(!aiIndex)
        return NULL;

    if(aiIndex > header.refObjectCount)
        return NULL;

    unsigned int aiCount = 1;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * pList = &listRefObjects;
    while(pList && !IsEmpty(pList) && aiCount < aiIndex)
    {
        aiCount++;
        pList = pList->m_pkNext;
    }

    return pList ? pList->m_item : NULL;
}
