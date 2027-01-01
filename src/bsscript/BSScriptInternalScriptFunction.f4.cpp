// Functions of bsscript/BSScriptInternalScriptFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1427acd80  bsscript/BSScriptInternalScriptFunction.cpp:237
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString First;
    uint64_t Second;
};

}

extern "C" uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" BSScript::VDescEntry_ BSScript_Internal_VDescTable_QEmpty_instance;
extern "C" void __cdecl atexit_BSScript_Internal_VDescTable_QEmpty_instance(void);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" void __cdecl atexit_BSFixedString_QEmptyString_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace Internal {

class ScriptFunction : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t usParamCount;
        uint16_t usTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& ScriptFunction::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < usTotalEntries)
        return pEntries[idx];
    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        new (&BSScript_Internal_VDescTable_QEmpty_instance.First) BSFixedString();
        BSScript_Internal_VDescTable_QEmpty_instance.Second = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Internal_VDescTable_QEmpty_instance.Second) = 0;
        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}

// src: PC_PDB_2019 0x1427acd80
bool ScriptFunction::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& arsVariableName) const
{
    const bool bretVal = auiIndex < kDescTable.usTotalEntries;
    if (bretVal)
    {
        arsVariableName = kDescTable.GetEntry(auiIndex).First;
    }
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        arsVariableName = BSFixedString_QEmptyString_empty;
    }
    return bretVal;
}

} }
