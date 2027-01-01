// Functions of shared/tesforms/gameplay/TESScriptCompiler in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSimpleList.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <new>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <limits.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/EffectSetting.h"
#include "TESForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "types/SCRIPT_LINE.h"
#include "types/TESFileCollection.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/SCRIPT_HEADER.h"
#include "types/SCRIPT_WORD.h"
#include "types/Script.h"
#include "types/TESObject.h"
#include "types/TESPackage.h"
#include "types/TESCombatStyle.h"
#include "types/BGSListForm.h"
#include "types/BGSMenuIcon.h"
#include "types/BGSPerk.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "SCRIPT_PARAMETER.h"
#include "types/SCRIPT_FUNCTION.h"
#include "types/ScriptCompiler.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/COMPILER_NAME.h"
#include "enums/SCRIPT_ERROR.h"
#include "enums/SCRIPT_OUTPUT.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x1404e7250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_3917b636_operator_call

// @f4 0x1404e72a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_4b841932_operator_call

// @f4 0x1404e73e0  shared/tesforms/gameplay/TESScriptCompiler.cpp:126
namespace ns_ScriptCompileData_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void ScriptCompileData_ClearAllScriptLines(void* object);
void ScriptCompileData_ClearAllReferenceObjects(void* object);
void ScriptCompileData_ClearAllVariables(void* object);
void BSSimpleList_SCRIPT_LINE_dtor(void* member);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(void* member);
void BSSimpleList_ScriptVariable_dtor(void* member);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

struct ScriptCompileData {
    char field_00[0x10];
    void* cScriptName_pString;
    char field_18[0x18];
    void* pOutput;
    char field_38[0x18];
    char member_50[0x10];
    char member_60[0x18];
    char member_78[8];
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases the object's storage, tears down its members and frees its buffer.
void ScriptCompileData_dtor(ScriptCompileData* object)
{
    ScriptCompileData_ClearAllScriptLines(object);
    ScriptCompileData_ClearAllReferenceObjects(object);
    ScriptCompileData_ClearAllVariables(object);
    FreeMemory(object->pOutput);
    BSSimpleList_SCRIPT_LINE_dtor(object->member_78);
    BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(object->member_60);
    BSSimpleList_ScriptVariable_dtor(object->member_50);
    if (object->cScriptName_pString) {
        FreeMemory(object->cScriptName_pString);
        object->cScriptName_pString = 0;
    }
}
}   // namespace ns_ScriptCompileData_dtor

// @f4 0x1404e74a0  shared/tesforms/gameplay/TESScriptCompiler.cpp:191
namespace ns_ScriptCompileData_GetVariable {
enum COMPILER_NAME : int;
enum SCRIPT_ERROR : int;
enum SCRIPT_OUTPUT : int;
struct SCRIPT_REFERENCED_OBJECT;

// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};


// src: PDB 1.10.155
struct ScriptVariable
{
    SCRIPT_LOCAL data;
    BSStringT cName;
};


// src: PDB 1.10.155
class TESForm
{
public:
    enum FormType : uint8_t
    {
        kGlobal = 11 // src: reasoned name for the global-variable form type
    };

    void* pVtbl;
    TESFileCollection* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    uint16_t sInGameFormFlags;
    FormType cFormType;
};


// src: PC_PDB_2019 0x1404e74a0
class ScriptCompileData
{
public:
    bool GetVariable(SCRIPT_WORD* apCurrentWord);
    bool GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abSearchVariables, bool abAllowPlayer); // src: PC_PDB_2019 0x1404e7620

    const char* input;
    unsigned int uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);

// src: PC_PDB_2019 0x1404e74a0
bool ScriptCompileData::GetVariable(SCRIPT_WORD* apCurrentWord)
{
    const size_t size = strlen(apCurrentWord->pText);
    if (apCurrentWord->pForm)
    {
        apCurrentWord->uiVariableID = 0;
        return false;
    }
    if (apCurrentWord->uiRefObjectIndex)
    {
        apCurrentWord->uiVariableID = 0;
        apCurrentWord->cVariableType = 0;
        return false;
    }
    apCurrentWord->uiVariableID = 0;

    for (const BSSimpleList<ScriptVariable*>* pList = &listVariables; pList; pList = pList->m_pkNext)
    {
        const ScriptVariable* pVar = pList->m_item;
        if (!pVar)
            break;

        if (_strnicmp(pVar->cName.pString ? pVar->cName.pString : "", apCurrentWord->pText, size) == 0)
        {
            const char* name = pVar->cName.pString ? pVar->cName.pString : "";
            const unsigned char nextchar = static_cast<unsigned char>(name[size]);
            if (!isalnum(nextchar) && nextchar != '-' && nextchar != '_')
            {
                apCurrentWord->cVariableType = pVar->data.bIsInteger ? 's' : 'f';
                apCurrentWord->uiVariableID = pVar->data.uiID;
                return true;
            }
        }
    }

    if (pCurrentScript)
    {
        apCurrentWord->cVariableType = pCurrentScript->FindVariable(apCurrentWord->pText, &apCurrentWord->uiVariableID);
        if (apCurrentWord->cVariableType)
            return true;
    }

    const TESForm* ptempform = TESForm_GetFormByEditorID_char(apCurrentWord->pText);
    bool foundGlobal;
    if (ptempform && ptempform->cFormType == TESForm::kGlobal && GetReferencedObject(apCurrentWord, false, false))
    {
        apCurrentWord->cVariableType = 'G';
        foundGlobal = true;
    }
    else
    {
        apCurrentWord->cVariableType = 0;
        foundGlobal = false;
    }
    apCurrentWord->uiVariableID = 0;
    return foundGlobal;
}
}   // namespace ns_ScriptCompileData_GetVariable

// @f4 0x1404e78f0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1024
namespace ns_ScriptCompileData_VerifyReferencedObjectList {
extern uint8_t str_empty[];
extern uint64_t ScriptCompiler_ScriptError(uint64_t, uint64_t, uint64_t);

uint8_t ScriptCompileData_VerifyReferencedObjectList(int64_t self)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t scriptError;
  uint8_t *value4;

  value2 = (uint64_t *)(self + 0x60);
  do {
    if ((value2 == (uint64_t *)0x0) ||
       (value1 = (uint64_t *)*value2, value1 == (uint64_t *)0x0)) {
      return (1);
    }
    value2 = (uint64_t *)value2[1];
  } while ((value1[2] != 0) || (*(int *)(value1 + 3) != 0));
  value4 = str_empty;
  if ((uint8_t *)*value1 != (uint8_t *)0x0) {
    value4 = (uint8_t *)*value1;
  }
  scriptError = ScriptCompiler_ScriptError((uint64_t)(self), (uint64_t)("Unknown referenced object \'%s\'."), (uint64_t)(value4));
  return (uint8_t)(scriptError & 0xffffffffffffff00);
}
}   // namespace ns_ScriptCompileData_VerifyReferencedObjectList

// @f4 0x1404e7950  shared/tesforms/gameplay/TESScriptCompiler.cpp:136
namespace ns_ScriptCompileData_ClearAllScriptLines {
struct SCRIPT_LINE;

bool BSSimpleList_SCRIPT_LINE_IsEmpty(const BSSimpleList<SCRIPT_LINE*>* apList);                                                    // BSSimpleList<SCRIPT_LINE*>::IsEmpty
void BSSimpleList_SCRIPT_LINE_RemoveAll(BSSimpleList<SCRIPT_LINE*>* apList, void (*apCallback)(BSSimpleList<SCRIPT_LINE*>*, void*), void* apData);   // ::RemoveAll

// Removes the list's first item (its node is moved up, the second node freed).
inline void RemoveHead(BSSimpleList<SCRIPT_LINE*>* apList)
{
    BSSimpleList<SCRIPT_LINE*>* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        BSSimpleList_SCRIPT_LINE_RemoveAll(pNext, 0, 0);
        MemoryManager::Instance().Deallocate(pNext, false);
    } else {
        apList->m_item = 0;
    }
}

// src: PC_PDB_2019 (layout of the fields this function uses)
class ScriptCompileData {
public:
    void ClearAllScriptLines();

    char acUnknown00[0x78];                       // 0x00 (input, output, header, variables, references, script)
    BSSimpleList<SCRIPT_LINE*> listLines;         // 0x78
};

// src: PC_PDB_2019 0x1404e7950
void ScriptCompileData::ClearAllScriptLines()
{
    BSSimpleList<SCRIPT_LINE*>* pList = &listLines;
    {
        while (pList && !BSSimpleList_SCRIPT_LINE_IsEmpty(pList)) {
            SCRIPT_LINE* pLine = pList->m_item;
            MemoryManager::Instance().Deallocate(pLine, false);
            RemoveHead(pList);
        }
    }
}
}   // namespace ns_ScriptCompileData_ClearAllScriptLines

// @f4 0x1404e7a30  shared/tesforms/gameplay/TESScriptCompiler.cpp:148
namespace ns_ScriptCompileData_ClearAllReferenceObjects {
extern int32_t MemoryManager_Instance_uiinitFence;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SCRIPT_REFERENCED_OBJECT {
    char* pName;
};

typedef BSSimpleList<SCRIPT_REFERENCED_OBJECT*> RefObjectList;

bool BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(RefObjectList* list);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(RefObjectList* list, void (*destroy)(RefObjectList*, void*), void* arg);

class Script;
struct ScriptCompileData {
    const char* input;
    uint32_t uiInputOffset;
    int32_t eCompilerIndex;
    char cScriptName[16];
    int32_t eLastError;
    bool bIsPartialScript;
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    char header[20];
    char listVariables[16];
    RefObjectList listRefObjects;
    Script* pCurrentScript;
    char listLines[16];

    void ClearAllReferenceObjects();
};

inline void FreeBlock(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

inline void DestroyFront(RefObjectList* list) {
    SCRIPT_REFERENCED_OBJECT* object = list->m_item;
    if (object) {
        if (object->pName) {
            FreeBlock(object->pName);
            object->pName = 0;
        }
        FreeBlock(object);
    }
    RefObjectList* next = list->m_pkNext;
    if (next) {
        list->m_pkNext = next->m_pkNext;
        list->m_item = next->m_item;
        next->m_pkNext = 0;
        BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(next, 0, 0);
        FreeBlock(next);
    } else {
        list->m_item = 0;
    }
}

// src: PC_PDB_2019 0x1404e7a30
void ScriptCompileData::ClearAllReferenceObjects() {
    RefObjectList* pList = &listRefObjects;
    while (pList && !BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(pList))
        DestroyFront(pList);
}
}   // namespace ns_ScriptCompileData_ClearAllReferenceObjects

// @f4 0x1404e7b60  shared/tesforms/gameplay/TESScriptCompiler.cpp:160
namespace ns_ScriptCompileData_ClearAllVariables {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct ScriptVariable {
    uint64_t unk00;
    uint64_t unk08;
    void* cName_pString;
};

struct BSSimpleList_ScriptVariable_ptr {
    ScriptVariable* m_item;
    BSSimpleList_ScriptVariable_ptr* m_pkNext;
};

struct NodeList {
    ScriptVariable* m_item;
    BSSimpleList_ScriptVariable_ptr* m_pkNext;
};

struct ScriptCompileData {
    uint64_t input;
    uint64_t unk08;
    uint64_t cScriptName_pString;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pOutput;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    NodeList listVariables;
    void ClearAllVariables();
};

bool BSSimpleList_ScriptVariable_IsEmpty(NodeList* list);
void BSSimpleList_ScriptVariable_RemoveAll(BSSimpleList_ScriptVariable_ptr* node, int a, int b);

void ScriptCompileData::ClearAllVariables()
{
    NodeList* pList = &listVariables;
    {
        while (pList && !BSSimpleList_ScriptVariable_IsEmpty(pList)) {
            ScriptVariable* cur = pList->m_item;
            if (cur) {
                void* buf = cur->cName_pString;
                if (buf) {
                    HeapFree(buf);
                    cur->cName_pString = 0;
                }
                HeapFree(cur);
            }
            BSSimpleList_ScriptVariable_ptr* node = pList->m_pkNext;
            if (node) {
                pList->m_pkNext = node->m_pkNext;
                pList->m_item = node->m_item;
                node->m_pkNext = 0;
                BSSimpleList_ScriptVariable_RemoveAll(node, 0, 0);
                HeapFree(node);
            } else {
                pList->m_item = 0;
            }
        }
    }
}
}   // namespace ns_ScriptCompileData_ClearAllVariables

// @f4 0x1404e7c90  shared/tesforms/gameplay/TESScriptCompiler.cpp:295
// Returns the object itself.
void* ScriptCompiler_ctor(void* self) { return self; }

// @f4 0x1404e7ca0  shared/tesforms/gameplay/TESScriptCompiler.cpp:313
// Does nothing (an empty override or callback).
void ScriptCompiler_dtor()
{
}

// @f4 0x1404e7cb0  shared/tesforms/gameplay/TESScriptCompiler.cpp:485
namespace ns_ScriptCompiler_CompilePartialScript {
struct Script
{
    char pad0[0x38];
    uint64_t m_text; // +0x38
};

class Script;
struct ScriptCompileData
{
    void* input;
    char pad8[0x4];
    int eCompilerIndex;
    bool m10[20];
    uint8_t bIsPartialScript;
    uint8_t pad25[0x4b];
    void* pCurrentScript;
    unsigned char listLines[16];
};

extern uint64_t compilerNames[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
extern "C" void ScriptCompileData_ctor(ScriptCompileData*);
void ScriptCompileData_dtor(ScriptCompileData*);
uint8_t ScriptCompiler_Compile(void*, void*, ScriptCompileData*);

uint8_t ScriptCompiler_CompilePartialScript(void* self, void* apScript, uint64_t apOwnerObject, int index, bool abOnLoad)
{
    __declspec(align(8)) ScriptCompileData compileData;
    void* saved = apScript;

    ScriptCompileData_ctor(&compileData);
    compileData.eCompilerIndex = index;
    compileData.bIsPartialScript = 1;
    compileData.pCurrentScript = saved;
    if (index != SYSTEM_WINDOW_COMPILER && (((::Script *)saved)->GetFormEditorIDLength()) != 0)
    {
        void* str = (void *)((::Script *)compileData.pCurrentScript)->GetFormEditorID();
        BSStringT_char_1_DynamicMemoryManagementPol_Set((&compileData.m10)[0], str, 0);
    }
    else
    {
        int idx = compileData.eCompilerIndex;
        void* str = (void*)compilerNames[idx];
        BSStringT_char_1_DynamicMemoryManagementPol_Set(compileData.m10, str, 0);
    }
    compileData.input = (void *)(((Script*)saved)->m_text);
    uint8_t bret = ScriptCompiler_Compile(self, saved, &compileData);
    ScriptCompileData_dtor(&compileData);
    return bret;
}
}   // namespace ns_ScriptCompiler_CompilePartialScript

// @f4 0x1404e7d80  shared/tesforms/gameplay/TESScriptCompiler.cpp:460
namespace ns_ScriptCompiler_CompileFullScript {

struct Context {
    void* object;
    uint32_t unk08;
    uint32_t argument;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    bool flag;
    uint8_t unk25[0x4b];
    Script* source;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void ScriptCompileData_ctor(Context* context);
bool ScriptCompiler_Compile(void* owner, Script* source, Context* context);
void ScriptCompileData_dtor(Context* context);

bool ScriptCompiler_CompileFullScript(ScriptCompiler* owner, Script* apScript, uint32_t index)
{
    Context compileData;
    ScriptCompileData_ctor(&compileData);
    compileData.object = apScript->m_text;
    compileData.argument = index;
    compileData.source = apScript;
    compileData.flag = false;
    bool result = ScriptCompiler_Compile(owner, apScript, &compileData);
    ScriptCompileData_dtor(&compileData);
    return result;
}
}   // namespace ns_ScriptCompiler_CompileFullScript

// @f4 0x1404e7e00  shared/tesforms/gameplay/TESScriptCompiler.cpp:2313
namespace ns_ScriptCompiler_StandardCompile {
class TESForm;
class TESObjectREFR;
class TESFile;


class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, void* copyMap);
    virtual bool AddChange(uint32_t changeFlags);
    virtual void RemoveChange(uint32_t changeFlags);
    virtual bool FindInFileFast(TESFile* file);
    virtual bool CheckSaveGame(void* saveGameBuffer) const;
    virtual void SaveGame(void* saveGameBuffer);
    virtual void LoadGame(void* loadGameBuffer);
    virtual void InitLoadGame(void* loadGameBuffer);
    virtual void FinishLoadGame(void* loadGameBuffer);
    virtual void Revert(void* loadGameBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual uint8_t GetSavedFormType() const;
    virtual void GetFormDetailedString(char* dest, uint32_t size) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const void* data) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool value);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* file);
    virtual void SavePreviewTransform(uint32_t chunk);
    virtual void LoadPreviewTransform(TESFile* file);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual uint32_t GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const void* subTag) const;
    virtual void Copy(TESForm* copy);
    virtual bool BelongsInGroup(void* groupForm, bool allowParentGroups, bool currentOnly);
    virtual void CreateGroupData(void* outGroupForm, void* parentGroup);
    virtual uint32_t GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    uint8_t GetFormType() const { return cFormType; }

    TESFile** SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t field_1b;
};

class TESObjectREFR : public TESForm
{
public:
    char field_20[0xc0];
    TESForm* data_pObjectReference;
};

class Actor : public TESObjectREFR
{
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char field_20[0x20];
    uint16_t cellFlags;
};

class TESQuest : public TESForm
{
};

class MagicItem : public TESForm
{
};

class SpellItem : public MagicItem
{
};


class TESObjectBOOK : public TESObject
{
};

class TESActorBase : public TESObject
{
};


class BGSNote : public TESForm
{
};


class TESIdleForm : public TESForm
{
};


class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
};

struct Script
{
    char field_0[0x58];
    TESQuest* pParentQuest;
    TESQuest* GetOwnerQuest() const { return pParentQuest; }
};

struct ScriptCompileData
{
    char field_0[0x70];
    Script* pCurrentScript;
};

struct SCRIPT_LINE
{
    uint32_t uiLineNumber;
    char pLine[0x200];
    uint32_t uiSize;
    uint32_t uiOffset;
    char pOutput[0x200];
    uint32_t uiOutputSize;
};

struct SCRIPT_PARAMETER
{
    const char* pParamName;
    int eParamType;
    bool bOptional;
};

struct ScriptParameterTypeInfo
{
    int type;
    bool lookForVariable;
    bool isReference;
};

struct SCRIPT_WORD
{
    SCRIPT_WORD()
    {
        uiRefObjectIndex = 0;
        uiVariableID = 0;
        cVariableType = 0;
        eFunctionCode = 0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }

    char pText[0x200];
    uint32_t uiRefObjectIndex;
    char cVariableType;
    uint32_t eFunctionCode;
    uint32_t uiVariableID;
    TESForm* pForm;
};

// A form-factory visitor that finds the form type whose name matches.
struct FindObjectTypeHelper
{
    const void* const* vtable;
    const char* typeName;
    int formType;
};

struct MovementSelectIdleState
{
    uint32_t field_0;
    uint32_t field_4;
};

// A movement enumeration visitor that finds the idle state whose name matches.
struct FindMovementIdleEnumHelper
{
    const void* const* vtable;
    MovementSelectIdleState fromState;
    MovementSelectIdleState toState;
    const char* stateName;
    bool found;
};

struct ConsoleManager;

extern ScriptParameterTypeInfo scriptParameterDefs[];
extern TESForm* pMapMarker;
extern ConsoleManager* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char* animGroupInfo[];
extern const char* sexName[];
extern const char* TESActorBaseData_pAlignmentNames[];
extern const char* pCriticalStageNames[];
extern const char* BGSRelationship_pRelationshipText[];
extern const void* const FindObjectTypeHelper_vftable[];
extern const void* const FindMovementIdleEnumHelper_vftable[];

int ScriptCompiler_GetNextWord(ScriptCompileData* compileData, SCRIPT_WORD* word, char* line, uint32_t* lineOffset, bool lookForVariable,
                  bool unknown);
bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData* compileData, SCRIPT_WORD* word, bool unknown1, bool unknown2);
void ScriptCompiler_ScriptError(ScriptCompileData* compileData, const char* format, ...);
void ConsoleLog_PrintLine(ConsoleManager* console, const char* format, ...);
bool TESContainer_ContainerCanHoldType(uint8_t formType);
void* TESObjectREFR_HasContainer(TESObjectREFR* reference);
bool TESScript_IsAnInteger(const char* text);
bool TESScript_IsAFloat(const char* text);
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
const char* BSFixedString_QString(const BSFixedString* string);
bool MiscStatManager_GetValue(const BSFixedString* name, uint32_t* stat);
int BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* text, int unknown1, uint32_t unknown2);
BGSBaseAlias* TESQuest_GetAlias_BSFixedString(TESQuest* quest, const BSFixedString* name);
int BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(const BSFixedString* name);
void IFormFactory_VisitObjectFactories(FindObjectTypeHelper* visitor);
void IFormFactory_IFactoryVisitor_dtor(FindObjectTypeHelper* visitor);
void MovementLargeDelta_ForEachPossibleFromState(FindMovementIdleEnumHelper* visitor);
void MovementLargeDelta_ForEachPossibleToState(FindMovementIdleEnumHelper* visitor);
void MovementLargeDelta_IEnumVisitor_dtor(FindMovementIdleEnumHelper* visitor);
const char* MagicSystem_GetCastingSourceName(int source);
const char* MagicSystem_GetWardStateName(int state);

inline void InitMovementIdleHelper(FindMovementIdleEnumHelper* helper, const char* stateName)
{
    helper->vtable = FindMovementIdleEnumHelper_vftable;
    helper->fromState.field_0 = 0;
    helper->fromState.field_4 = 0;
    helper->toState.field_0 = 0;
    helper->toState.field_4 = 0;
    helper->found = false;
    helper->stateName = stateName;
}

inline void WriteIdleState(SCRIPT_LINE* line, const MovementSelectIdleState& state)
{
    uint32_t* dest = reinterpret_cast<uint32_t*>(&line->pOutput[line->uiOutputSize]);
    dest[0] = state.field_0;
    dest[1] = state.field_4;
}

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

// Copies a word for use as a format argument, with every '%' replaced by '0'.
inline void CopySafeText(char* dest, const char* text)
{
    const char* source = text;
    while (*source && static_cast<unsigned int>(source - text) < 0x1ff)
    {
        *dest++ = *source == '%' ? '0' : *source;
        ++source;
    }
    *dest = 0;
}

// Compiles the parameters of a script command line: reads each word, checks it against the parameter type and
// writes its compiled form to the line's output.
// src: console diagnostics name ScriptCompiler::StandardCompile.
bool ScriptCompilerStandardCompile(unsigned short parameterCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* line,
                   ScriptCompileData* apCompileData)
{
    line->uiOffset = 0;
    char* countDestination = &line->pOutput[line->uiOutputSize];
    *reinterpret_cast<unsigned short*>(countDestination) = parameterCount;
    line->uiOutputSize += 2;

    for (short sCurrentParam = 0; sCurrentParam < parameterCount; ++sCurrentParam)
    {
        bool bLookForVariable = scriptParameterDefs[apParameters[sCurrentParam].eParamType].lookForVariable;
        SCRIPT_WORD currentWord;
        int size = ScriptCompiler_GetNextWord(apCompileData, &currentWord, line->pLine, &line->uiOffset, bLookForVariable, false);
        if (!size)
        {
            if (!apParameters[sCurrentParam].bOptional)
            {
                ScriptCompiler_ScriptError(apCompileData, "Missing parameter %s.\r\nCompiled script not saved!", apParameters[sCurrentParam].pParamName);
                return false;
            }
            *reinterpret_cast<unsigned short*>(countDestination) = sCurrentParam;
            return true;
        }

        if (!bLookForVariable && (currentWord.uiRefObjectIndex || currentWord.cVariableType))
        {
            ScriptCompiler_ScriptError(apCompileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!",
                          apParameters[sCurrentParam].pParamName);
            return false;
        }

        bool isNullReference = false;
        if (scriptParameterDefs[apParameters[sCurrentParam].eParamType].isReference &&
            (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, &currentWord, false, false) || !currentWord.uiRefObjectIndex))
        {
            if (!apParameters[sCurrentParam].bOptional || (_stricmp(currentWord.pText, "0") && _stricmp(currentWord.pText, "nullptr")))
            {
                char cleanedLine[0x200];
                CopySafeText(cleanedLine, currentWord.pText);
                ScriptCompiler_ScriptError(apCompileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                              apParameters[sCurrentParam].pParamName);
                return false;
            }
            isNullReference = true;
        }

        if (scriptParameterDefs[apParameters[sCurrentParam].eParamType].isReference)
        {
            if (!isNullReference)
            {
                switch (apParameters[sCurrentParam].eParamType)
                {
                case 3:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !TESContainer_ContainerCanHoldType(currentWord.pForm->GetFormType())))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 53:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (!TESContainer_ContainerCanHoldType(currentWord.pForm->GetFormType()) && currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 56:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || (!currentWord.pForm->IsObject() && currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 4:
                case 6:
                case 24:
                case 26:
                    if (!currentWord.uiVariableID)
                    {
                        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(currentWord.pForm);
                        if (!pRef)
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.pText);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Invalid object reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                          cleanedLine, apParameters[sCurrentParam].pParamName);
                            return false;
                        }

                        switch (apParameters[sCurrentParam].eParamType)
                        {
                        case 26:
                            if (!TESObjectREFR_HasContainer(pRef))
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.pText);
                                ScriptCompiler_ScriptError(
                                    apCompileData,
                                    "Invalid container reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                    cleanedLine, apParameters[sCurrentParam].pParamName);
                                return false;
                            }
                            break;

                        case 24:
                            if (pRef->data_pObjectReference != pMapMarker)
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.pText);
                                ScriptCompiler_ScriptError(apCompileData,
                                              "Invalid map marker '%s' for parameter %s.\r\nCompiled script not saved!",
                                              cleanedLine, apParameters[sCurrentParam].pParamName);
                                return false;
                            }
                            break;

                        case 6:
                            if (!AsActor(pRef))
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.pText);
                                ScriptCompiler_ScriptError(apCompileData,
                                              "Invalid actor '%s' for parameter %s.\r\nCompiled script not saved!",
                                              cleanedLine, apParameters[sCurrentParam].pParamName);
                                return false;
                            }
                            break;
                        }
                    }
                    break;

                case 7:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (!dynamic_cast<SpellItem*>(currentWord.pForm) && !dynamic_cast<TESObjectBOOK*>(currentWord.pForm))))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid spell item '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 9: {
                    TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && (!pCell || !pCell->IsInterior()))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid interior cell '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 50: {
                    BGSEncounterZone* zone = dynamic_cast<BGSEncounterZone*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !zone)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid encounter zone '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 59: {
                    BGSKeyword* keyword = dynamic_cast<BGSKeyword*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !keyword)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid keyword '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 60: {
                    BGSLocationRefType* refType = dynamic_cast<BGSLocationRefType*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !refType)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid location ref type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 51: {
                    TESIdleForm* idle = dynamic_cast<TESIdleForm*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !idle)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Idle form'%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 37: {
                    BGSListForm* list = dynamic_cast<BGSListForm*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !list)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid form list '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 38: {
                    BGSMenuIcon* icon = dynamic_cast<BGSMenuIcon*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !icon)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid menu icon '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 39: {
                    BGSPerk* perk = dynamic_cast<BGSPerk*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !perk)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid perk '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 40: {
                    BGSNote* note = dynamic_cast<BGSNote*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && !note)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid note '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 27:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (currentWord.pForm->GetFormType() != WRLD_ID && currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid worldspace or formlist '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 11:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<MagicItem*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid magic item '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 31:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<EffectSetting*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid effect setting '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 12:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != SNDR_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid sound '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 57:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != MUSC_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid music type '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 13: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != DIAL_ID))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid topic '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 14: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != QUST_ID))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid info '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 15: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != RACE_ID))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid race '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 16: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != CLAS_ID))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid class '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                }
                break;

                case 17:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != FACT_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid faction '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 19:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != GLOB_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid global '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 20:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || (currentWord.pForm->GetFormType() != FURN_ID &&
                                                            currentWord.pForm->GetFormType() != TERM_ID &&
                                                            currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid furniture object/list '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 21:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<TESObject*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 25:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<TESActorBase*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid actor base '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 29:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<TESPackage*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid package '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 30:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<TESCombatStyle*>(currentWord.pForm)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid combat style '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 33:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != WTHR_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid weather '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 42:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != IMAD_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Imagespace Modifier '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 43:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != IMGS_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Imagespace '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 34:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != NPC__ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid NPC '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 35:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (currentWord.pForm->GetFormType() != NPC__ID && currentWord.pForm->GetFormType() != FACT_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid owner '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 36:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != EFSH_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Effect Shader '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 52:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != MESG_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 61:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != LCTN_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid location '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 62:
                case 78:
                    if (!currentWord.uiVariableID)
                    {
                        if (!currentWord.pForm)
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.pText);
                            ScriptCompiler_ScriptError(apCompileData, "Invalid form '%s' for parameter %s.\r\nCompiled script not saved!",
                                          cleanedLine, apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        if (currentWord.pForm->IsReference())
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.pText);
                            ScriptCompiler_ScriptError(
                                apCompileData,
                                "Form '%s' for parameter %s is a reference, which is not allowed\r\nCompiled script not saved!",
                                cleanedLine, apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                    }
                    break;

                case 79:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != REGN_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid Region '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 84:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != DMGT_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Damage Type '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 55:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != EQUP_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid EquipSlot '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 67:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != SCEN_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSScene '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 69:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != ASTP_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSAssociationType '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 49:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (currentWord.pForm->GetFormType() != VTYP_ID && currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid VoiceType/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 75:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != RFCT_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSReferenceEffect '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 77:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != SNCT_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid sound category type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 80:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != AACT_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSAction '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 5:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != AVIF_ID))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid ActorValue '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                case 86:
                    if (!currentWord.uiVariableID &&
                        (!currentWord.pForm || (currentWord.pForm->GetFormType() != KYWD_ID && currentWord.pForm->GetFormType() != FLST_ID)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.pText);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Keyword/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;

                default:
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                                  "Param type '%d' (referenced object) unimplemented in ScriptCompiler::StandardCompile.",
                                  apParameters[sCurrentParam].eParamType);
                    return false;
                }
            }

            char* output = line->pOutput;
            output[line->uiOutputSize] = 'r';
            line->uiOutputSize++;
            *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) = static_cast<unsigned short>(currentWord.uiRefObjectIndex);
            line->uiOutputSize += 2;
        }
        else
        {
            switch (apParameters[sCurrentParam].eParamType)
            {
            case 0:
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = static_cast<unsigned short>(size);
                line->uiOutputSize += 2;
                memcpy(&line->pOutput[line->uiOutputSize], currentWord.pText, size);
                line->uiOutputSize += size;
                break;

            case 1:
            case 2:
            case 23:
            case 85: {
                char* output = line->pOutput;
                if (currentWord.uiRefObjectIndex)
                {
                    if (currentWord.cVariableType == 'G')
                    {
                        output[line->uiOutputSize] = 'G';
                        line->uiOutputSize++;
                    }
                    else
                    {
                        output[line->uiOutputSize] = 'r';
                        line->uiOutputSize++;
                    }
                    *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) =
                        static_cast<unsigned short>(currentWord.uiRefObjectIndex);
                    line->uiOutputSize += 2;
                }

                if (currentWord.cVariableType != 'G')
                {
                    if (currentWord.uiVariableID > 0)
                    {
                        output[line->uiOutputSize] = currentWord.cVariableType;
                        line->uiOutputSize++;
                        *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) =
                            static_cast<unsigned short>(currentWord.uiVariableID);
                        line->uiOutputSize += 2;
                    }
                    else if (apParameters[sCurrentParam].eParamType == 1 || apParameters[sCurrentParam].eParamType == 23 || apParameters[sCurrentParam].eParamType == 85)
                    {
                        if (!TESScript_IsAnInteger(currentWord.pText))
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.pText);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                          apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        output[line->uiOutputSize] = 'n';
                        line->uiOutputSize++;
                        *reinterpret_cast<int*>(&output[line->uiOutputSize]) = atol(currentWord.pText);
                        line->uiOutputSize += 4;
                    }
                    else
                    {
                        if (!TESScript_IsAFloat(currentWord.pText))
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.pText);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                          apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        output[line->uiOutputSize] = 'z';
                        line->uiOutputSize++;
                        *reinterpret_cast<float*>(&output[line->uiOutputSize]) = static_cast<float>(atof(currentWord.pText));
                        line->uiOutputSize += 4;
                    }
                }
            }
            break;

            case 54: {
                short alignment;
                for (alignment = 0; alignment < 5; ++alignment)
                {
                    if (!_stricmp(TESActorBaseData_pAlignmentNames[alignment], currentWord.pText))
                        break;
                }
                if (alignment == 5)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid alignment '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = alignment;
                line->uiOutputSize += 2;
            }
            break;

            case 58: {
                short stage;
                for (stage = 0; stage < 7; ++stage)
                {
                    if (!_stricmp(pCriticalStageNames[stage], currentWord.pText))
                        break;
                }
                if (stage == 7)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid CriticalStage '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                  apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = stage;
                line->uiOutputSize += 2;
            }
            break;

            case 68: {
                int source = 4;
                for (unsigned int i = 0; i < 4 && source == 4; ++i)
                {
                    if (!_stricmp(currentWord.pText, MagicSystem_GetCastingSourceName(i)))
                        source = i;
                }
                if (source >= 4)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Casting Source '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = static_cast<unsigned short>(source);
                line->uiOutputSize += 2;
            }
            break;

            case 70: {
                int state = 3;
                for (unsigned int i = 0; i < 3 && state == 3; ++i)
                {
                    if (!_stricmp(currentWord.pText, MagicSystem_GetWardStateName(i)))
                        state = i;
                }
                if (state >= 3)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid Ward State '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = static_cast<unsigned short>(state);
                line->uiOutputSize += 2;
            }
            break;

            case 87: {
                BSFixedString propname;
                BSFixedString_ctor_char(&propname, currentWord.pText);
                int etype = BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(&propname);
                if (!etype)
                {
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Furniture Entry Type '%s' for parameter %s.\r\nCompiled script not saved!",
                                  currentWord.pText, apParameters[sCurrentParam].pParamName);
                    BSFixedString_dtor(&propname);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) =
                    static_cast<unsigned short>(etype);
                line->uiOutputSize += 2;
                BSFixedString_dtor(&propname);
            }
            break;

            case 66: {
                short rank;
                for (rank = 0; rank < 9; ++rank)
                {
                    if (!_stricmp(BGSRelationship_pRelationshipText[rank], currentWord.pText))
                        break;
                }
                if (rank == 9)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Relationship Rank '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = rank;
                line->uiOutputSize += 2;
            }
            break;

            case 63: {
                TESQuest* pquest = apCompileData->pCurrentScript ? apCompileData->pCurrentScript->GetOwnerQuest() : nullptr;
                if (!pquest)
                {
                    ScriptCompiler_ScriptError(apCompileData, "No owner quest on script for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[sCurrentParam].pParamName);
                    return false;
                }
                BSFixedString aliasName;
                BGSBaseAlias* palias = TESQuest_GetAlias_BSFixedString(pquest, BSFixedString_ctor_char(&aliasName, currentWord.pText));
                BSFixedString_dtor(&aliasName);
                if (!palias)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Alias '%s' for parameter %s in owner quest '%s'.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName, pquest->GetFormEditorID());
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) =
                    static_cast<unsigned short>(palias->uiAliasID);
                line->uiOutputSize += 2;
            }
            break;

            case 41: {
                BSFixedString currFixedString;
                BSFixedString_ctor_char(&currFixedString, currentWord.pText);
                uint32_t icurrValue = 0;
                if (!MiscStatManager_GetValue(&currFixedString, &icurrValue))
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid misc stat '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    BSFixedString_dtor(&currFixedString);
                    return false;
                }
                uint32_t uistatID = 0;
                BSCRC32_GenerateCRC_char_ForceCaseMode(&uistatID, BSFixedString_QString(&currFixedString), BSCRC32::FORCE_CASE_NONE, 0);
                *reinterpret_cast<uint32_t*>(&line->pOutput[line->uiOutputSize]) = uistatID;
                line->uiOutputSize += 4;
                BSFixedString_dtor(&currFixedString);
            }
            break;

            case 28: {
                if (!TESScript_IsAnInteger(currentWord.pText))
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName, 6);
                    return false;
                }
                int index = atol(currentWord.pText);
                if (index < 0 || index > 6)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName, 6);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) =
                    static_cast<unsigned short>(index);
                line->uiOutputSize += 2;
            }
            break;

            case 8: {
                char axis = static_cast<char>(toupper(currentWord.pText[0]));
                if (axis != 'X' && axis != 'Y' && axis != 'Z')
                {
                    ScriptCompiler_ScriptError(apCompileData, "Axis (X,Y,Z) required for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[sCurrentParam].pParamName);
                    return false;
                }
                line->pOutput[line->uiOutputSize] = axis;
                line->uiOutputSize++;
            }
            break;

            case 18: {
                int sex = 2;
                if (!_stricmp(currentWord.pText, sexName[0]))
                    sex = 0;
                else if (!_stricmp(currentWord.pText, sexName[1]))
                    sex = 1;
                if (sex == 2)
                {
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Sex (Male, Female) required for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = static_cast<unsigned short>(sex);
                line->uiOutputSize += 2;
            }
            break;

            case 10: {
                int group = 255;
                for (int i = 0; i < 3; ++i)
                {
                    if (!_stricmp(currentWord.pText, animGroupInfo[i]))
                    {
                        group = i;
                        break;
                    }
                }
                if (group == 255)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Animation group \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) = static_cast<unsigned short>(group);
                line->uiOutputSize += 2;
            }
            break;

            case 32: {
                FindObjectTypeHelper helper;
                helper.vtable = FindObjectTypeHelper_vftable;
                helper.typeName = currentWord.pText;
                helper.formType = 0x7e;
                IFormFactory_VisitObjectFactories(&helper);
                if (helper.formType == 0x7e)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(apCompileData, "Form Type \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[sCurrentParam].pParamName);
                    IFormFactory_IFactoryVisitor_dtor(&helper);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->pOutput[line->uiOutputSize]) =
                    static_cast<unsigned short>(helper.formType);
                line->uiOutputSize += 2;
                IFormFactory_IFactoryVisitor_dtor(&helper);
            }
            break;

            case 81: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, currentWord.pText);
                MovementLargeDelta_ForEachPossibleFromState(&helper);
                if (!helper.found)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(
                        apCompileData,
                        "Movement Select Idle From State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        cleanedLine, apParameters[sCurrentParam].pParamName);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.fromState);
                line->uiOutputSize += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            case 82: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, currentWord.pText);
                MovementLargeDelta_ForEachPossibleToState(&helper);
                if (!helper.found)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.pText);
                    ScriptCompiler_ScriptError(
                        apCompileData,
                        "Movement Select Idle To State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        cleanedLine, apParameters[sCurrentParam].pParamName);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.toState);
                line->uiOutputSize += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            default:
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Param type '%d' unimplemented in ScriptCompiler::StandardCompile.",
                              apParameters[sCurrentParam].eParamType);
                return false;
            }
        }
    }

    if (line->uiOffset < line->uiSize)
    {
        ScriptCompiler_ScriptError(apCompileData, "Expected end of line.\r\nCompiled script not saved!");
        return false;
    }
    return true;
}
}   // namespace ns_ScriptCompiler_StandardCompile

// @f4 0x1404eae70  shared/tesforms/gameplay/TESScriptCompiler.cpp:3637
namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageBoxCompile_TESScriptCompiler(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 1, 0);
}
}   // namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler

// @f4 0x1404eae90  shared/tesforms/gameplay/TESScriptCompiler.cpp:3651
namespace ns_ScriptCompiler_MessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageCompile(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 0, 0);
}
}   // namespace ns_ScriptCompiler_MessageCompile

// @f4 0x1404eaeb0  shared/tesforms/gameplay/TESScriptCompiler.cpp:3665
namespace ns_ScriptCompiler_OldMessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_OldMessageCompile(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 0, 1);
}
}   // namespace ns_ScriptCompiler_OldMessageCompile

// @f4 0x1404eb6a0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1223
namespace ns_ScriptCompiler_IsValidVariableName {
struct Object;
struct Localm228;

struct Object
{
	unsigned char u0;
};

struct Localm228
{
	char pad00[0x200];
	unsigned int u200;
	unsigned char u204;
	char pad205[0x3];
	unsigned __int64 u208;
	unsigned __int64 u210;
	char pad218[0x8];
};

unsigned __int64 TESForm_GetFormByEditorID_char();
extern "C" void* __cdecl memset(void*, int, size_t);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned char ScriptCompiler_GetFunction(void*);

unsigned char ScriptCompiler_IsValidVariableName(Object* apVarName)
{
	Localm228 checkword;
	if (apVarName)
	{
	if (apVarName->u0)
	{
	unsigned __int64 r0 = TESForm_GetFormByEditorID_char();
	if (!r0)
	{
	checkword.u200 = (unsigned int)r0;
	checkword.u208 = r0;
	checkword.u204 = (unsigned char)r0;
	checkword.u210 = r0;
	memset(&checkword, 0, 0x200);
	strcpy_s((char*)&checkword, 0x200, (const char*)apVarName);
	unsigned char function = ScriptCompiler_GetFunction(&checkword);
	return !(unsigned char)function;
	}
	}
	}
	return 0;
}
}   // namespace ns_ScriptCompiler_IsValidVariableName

// @f4 0x1404eb730  shared/tesforms/gameplay/TESScriptCompiler.cpp:320
namespace ns_ScriptCompiler_ScriptError {
class ScriptCompileData;
class BSStringT_char_1;

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* imp_vsprintf;

int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSStringT_char_1* result, const char* format, ...);
void ConsoleLog_PrintLine(void* consoleLog, const char* text);
void MemoryManager_UpdateInitState(void* pool, unsigned int* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSStringT_char_1
{
public:
    char* pString;
    unsigned int length;
};

class Script;
class ScriptCompileData
{
public:
    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSStringT_char_1 cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    uint8_t header[20];
    uint8_t listVariables[16];
    uint8_t listRefObjects[16];
    Script* pCurrentScript;
    uint8_t listLines[16];
};

class ScriptCompiler
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* text, ...);
};

// src: PC_PDB_2019 0x1404eb730
void ScriptCompiler::ScriptError(ScriptCompileData* apCompileData, const char* text, ...)
{
    char buffer[0x110];

    ((int (__cdecl*)(char*, const char*, ...))imp_vsprintf)(buffer, text, (va_list)((uint8_t*)&text + 8));

    BSStringT_char_1 cErrorMessage;
    cErrorMessage.pString = nullptr;
    cErrorMessage.length = 0;

    const char* scriptName = apCompileData->cScriptName.pString;
    const char* name = scriptName ? scriptName : "";
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&cErrorMessage, "SCRIPTS: Script '%s', line %u:\n%s", name, apCompileData->uiLastLineNumber, buffer);

    if (apCompileData->eCompilerIndex == SYSTEM_WINDOW_COMPILER)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, buffer);

    char* data = cErrorMessage.pString;
    if (data) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
    }
}
}   // namespace ns_ScriptCompiler_ScriptError

// @f4 0x1404eb800  shared/tesforms/gameplay/TESScriptCompiler.cpp:1731
struct RecordDescriptor;

extern RecordDescriptor scriptConsole[];
extern RecordDescriptor scriptFunctions[];

RecordDescriptor* ScriptCompiler_GetFunctionDef(int32_t aeExpression)
{
    if (aeExpression >= 0x100 && aeExpression <= 0x308)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptConsole) + static_cast<int64_t>(aeExpression - 0x100) * 0x50);
    if (aeExpression >= 0x1000 && aeExpression <= 0x1331)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptFunctions) + static_cast<int64_t>(aeExpression - 0x1000) * 0x50);
    return 0;
}

// @f4 0x1404eb860  shared/tesforms/gameplay/TESScriptCompiler.cpp:349
namespace ns_ScriptCompiler_Compile {

struct BSSimpleList_SCRIPT_LINE_ptr {
    SCRIPT_LINE* m_item;
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;
};

struct Script {
    char pad_00[0x2c];
    int32_t m_header_m_uiLastID;
    uint8_t m_header_bIsQuestScript;
    uint8_t m_header_bIsMagicEffectScript;
    uint8_t m_header_bIsCompiled;
};

struct ScriptCompileData {
    void* input;
    char pad_08[0x18];
    int32_t eLastError;
    uint8_t bIsPartialScript;
    char pad_25[3];
    int32_t uiLastLineNumber;
    char pad_2c[0xc];
    int32_t uiOutputOffset;
    char pad_3c[8];
    int32_t header_dataSize;
    int32_t header_m_uiLastID;
    uint8_t header_bIsQuestScript;
    uint8_t header_bIsMagicEffectScript;
    char pad_4e[0x2a];
    BSSimpleList_SCRIPT_LINE_ptr listLines;
};

struct Context;

uint32_t ScriptCompiler_GetNextExpression(Context* context, ScriptCompileData* target);
bool ScriptCompiler_VerifyBlocks(Context* context, ScriptCompileData* target);
void ScriptCompiler_ScriptError(ScriptCompileData* target, const void* text);
bool ScriptCompiler_CompileLine(Context* context, Script* source, ScriptCompileData* target, SCRIPT_LINE* item);
bool ScriptCompileData_VerifyReferencedObjectList(ScriptCompileData* target);
void Script_Init(Script* source, ScriptCompileData* target);

bool ScriptCompiler_Compile(Context* context, Script* apScript, ScriptCompileData* apCompileData)
{
    if (!apScript || !apCompileData)
        return false;
    apScript->m_header_bIsCompiled = 0;
    apCompileData->header_bIsQuestScript = apScript->m_header_bIsQuestScript;
    apCompileData->header_bIsMagicEffectScript = apScript->m_header_bIsMagicEffectScript;
    apCompileData->header_m_uiLastID = apScript->m_header_m_uiLastID;
    if (apCompileData->input) {
        while (ScriptCompiler_GetNextExpression(context, apCompileData) != SCRIPT_DONE) {
        }
        if (apCompileData->eLastError > ERROR_SCRIPT_NOERROR)
            return false;
        apCompileData->uiLastLineNumber = 0;
        if (!apCompileData->bIsPartialScript) {
            BSSimpleList_SCRIPT_LINE_ptr* node = &apCompileData->listLines;
            if (!node || (!node->m_pkNext && !node->m_item)) {
                ScriptCompiler_ScriptError(apCompileData, "You need to start scripts with \"scriptname ScriptName\"");
                return false;
            }
            int32_t kind = node->m_item->sExpression;
            if (kind == 0xffff)
                return false;
            if (kind != 0x1d) {
                ScriptCompiler_ScriptError(apCompileData, "You need to start scripts with \"scriptname ScriptName\"");
                return false;
            }
            if (!ScriptCompiler_VerifyBlocks(context, apCompileData))
                return false;
        }
    }
    BSSimpleList_SCRIPT_LINE_ptr* node = &apCompileData->listLines;
    if (node) {
        do {
            if (!node->m_pkNext && !node->m_item)
                break;
            SCRIPT_LINE* pCurrentLine = node->m_item;
            apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
            if (!ScriptCompiler_CompileLine(context, apScript, apCompileData, pCurrentLine))
                return false;
            node = node->m_pkNext;
        } while (node);
    }
    apCompileData->header_dataSize = apCompileData->uiOutputOffset;
    if (!ScriptCompileData_VerifyReferencedObjectList(apCompileData))
        return false;
    Script_Init(apScript, apCompileData);
    apScript->m_header_bIsCompiled = 1;
    return true;
}
}   // namespace ns_ScriptCompiler_Compile

// @f4 0x1404ec590  shared/tesforms/gameplay/TESScriptCompiler.cpp:549
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace ns_ScriptCompiler_GetNextExpression {
#define BSSIMPLELIST_SPECIAL_MEMBERS


class Script;
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;

enum SCRIPT_OUTPUT {}; // src: PC_PDB_2019 0x1404ec590
enum SCRIPT_ERROR {};
enum COMPILER_NAME {};


template <class T, int Length, class Policy>
class BSStringT
{
public:
    bool Set(const char* text, uint64_t length);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint8_t unknown00c[4];
};

struct SCRIPT_LINE // src: PC_PDB_2019 (member layout)
{
    SCRIPT_LINE()
    {
        uiLineNumber = 0;
        uiSize = 0;
        uiOffset = 0;
        uiOutputSize = 0;
        eScriptError = (SCRIPT_ERROR)0;
        memset(pLine, 0, sizeof(pLine));
        memset(pOutput, 0, sizeof(pOutput));
    }

    uint32_t uiLineNumber;
    char pLine[512];
    uint32_t uiSize;
    uint32_t uiOffset;
    char pOutput[512];
    uint32_t uiOutputSize;
    SCRIPT_OUTPUT sExpression;
    uint32_t uiRefObjectIndex;
    SCRIPT_ERROR eScriptError;
};

struct SCRIPT_WORD // src: PC_PDB_2019 (member layout)
{
    SCRIPT_WORD()
    {
        uiRefObjectIndex = 0;
        eFunctionCode = (SCRIPT_OUTPUT)0;
        uiVariableID = 0;
        cVariableType = 0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }

    char pText[512];
    uint32_t uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    uint32_t uiVariableID;
    TESForm* pForm;
};

class ScriptCompileData // src: PC_PDB_2019 (member layout)
{
public:
    const char* input;
    uint32_t uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    uint8_t unknown025[3];
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    uint8_t unknown03c[0x14];
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

class ScriptCompiler // src: PC_PDB_2019 0x1404ec590
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* format, ...);

protected:
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData* apCompileData);
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* line);
    static int GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* word, const char* text, uint32_t& offset, bool first, bool second);
};


namespace
{
    void CleanText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            *dest++ = (*source == '%') ? '0' : *source;
            ++source;
        }
        *dest = 0;
    }

    void CleanLineText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            if (*source == '%') *dest = '0'; else *dest = *source;
            ++dest; ++source;
        }
        *dest = 0;
    }

    __forceinline void AppendLine(BSSimpleList<SCRIPT_LINE*>* node, SCRIPT_LINE* line) // without the forced inline the compiled function is 1088 bytes and leaves the list append as a call
    {
        while (node->m_pkNext != 0)
            node = node->m_pkNext;
        if (node->m_item != 0)
        {
            BSSimpleList<SCRIPT_LINE*>* newNode = ::new (MemoryManager::Instance().Allocate(sizeof(BSSimpleList<SCRIPT_LINE*>), 0, false)) BSSimpleList<SCRIPT_LINE*>(line);
            node->m_pkNext = newNode;
        }
        else
        {
            node->m_item = line;
        }
    }
}

SCRIPT_OUTPUT ScriptCompiler::GetNextExpression(ScriptCompileData* apCompileData) // src: PC_PDB_2019 0x1404ec590
{
    if (apCompileData->uiInputOffset >= strlen(apCompileData->input))
        return (SCRIPT_OUTPUT)0xffff;

    SCRIPT_LINE* line = ::new (MemoryManager::Instance().Allocate(sizeof(SCRIPT_LINE), 0, false)) SCRIPT_LINE;
    line->uiLineNumber = apCompileData->uiLastLineNumber + 1;

    int lineResult = GetNextLine(apCompileData, line);
    if (lineResult == 0)
    {
        apCompileData->eLastError = line->eScriptError;
        MemoryManager::Instance().Deallocate(line, false);
        return (SCRIPT_OUTPUT)0xffff;
    }
    apCompileData->uiInputOffset += lineResult;

    SCRIPT_WORD currentWord;
    char* pLine = line->pLine; // the line text pointer, read again below
    int currentWordSize = GetNextWord(apCompileData, &currentWord, pLine, line->uiOffset, true, true);
    if (currentWordSize == 0)
    {
        char cleanedLine[512];
        CleanLineText(cleanedLine, line->pLine);
        ScriptError(apCompileData, "Syntax Error\r\n%s\r\nCould not parse this line.", cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->uiRefObjectIndex = currentWord.uiRefObjectIndex;
    bool bFound = currentWord.cVariableType == 0x58; // tested again for the not-found branch below
    if (bFound && (uint32_t)currentWord.eFunctionCode - 0x100 <= 0x208 && apCompileData->eCompilerIndex != SYSTEM_WINDOW_COMPILER)
    {
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, "Script command \"%s\" is a console-only command.", cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }
    if (!bFound)
    {
        ++apCompileData->uiLastLineNumber;
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, "Script command \"%s\" not found.", cleanedLine);
        apCompileData->eLastError = (SCRIPT_ERROR)0xd;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->sExpression = currentWord.eFunctionCode;
    line->uiSize -= line->uiOffset;
    memmove_s(pLine, 0x200, line->pLine + line->uiOffset, line->uiSize + 1);
    apCompileData->uiLastLineNumber = line->uiLineNumber;

    if (line->sExpression == FLOW_SCRIPTNAME)
    {
        uint32_t uiOffset = 0;
        SCRIPT_WORD scriptWord;
        int secondResult = GetNextWord(apCompileData, &scriptWord, pLine, uiOffset, false, false);
        if (secondResult != 0)
        {
            apCompileData->cScriptName.Set(scriptWord.pText, 0);
        }
        else
        {
            ScriptError(apCompileData, "Syntax Error.  Missing script name.");
            apCompileData->eLastError = (SCRIPT_ERROR)1;
            delete line;
            return (SCRIPT_OUTPUT)0xffff;
        }
    }

    if ((line->sExpression == FLOW_IF || line->sExpression == FLOW_ELSEIF) && pLine[0] == 0)
    {
        ScriptError(apCompileData, "Syntax Error.  No condition specified for 'if' or 'elseif'.");
        apCompileData->eLastError = (SCRIPT_ERROR)6;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    AppendLine(&apCompileData->listLines, line);
    return line->sExpression;
}
}   // namespace ns_ScriptCompiler_GetNextExpression
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")

// @f4 0x1404eca70  shared/tesforms/gameplay/TESScriptCompiler.cpp:703
namespace ns_ScriptCompiler_GetNextLine {
struct SCRIPT_LINE {
    unsigned uiLineNumber;
    char pLine[512];
    unsigned uiSize, uiOffset;
    char pOutput[512];
    unsigned uiOutputSize;
    int sExpression;
    unsigned uiRefObjectIndex;
    int eScriptError;
};
class ScriptCompileData {
public:
    const char* input;
    unsigned uiInputOffset;
};
class ScriptCompiler {
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* apFormat, ...);
protected:
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine);
};

// src: PC_PDB_2019 0x1404eca70
int ScriptCompiler::GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine)
{
    const char* pInput = apCompileData->input + apCompileData->uiInputOffset;
    int offset = 0;
    bool blankLine = true;
    for (;;) {
        unsigned char ch = pInput[offset++];

        switch (ch) {
        case '\0':
        case '\n':
            break;
        case ';':
            while (ch != '\0' && ch != '\n')
                ch = pInput[offset++];
        case '\r':
            if (ch != '\0' && pInput[offset] == '\n')
                ++offset;
            break;
        default:
            if (pScriptLine->uiSize + 1 >= 512) {
                ScriptError(apCompileData, "Max script line length (%d characters) exceeded.", 512);
                pScriptLine->eScriptError = 16;
                return 0;
            }
            if (isalnum(ch) || ch == '"')
                blankLine = false;
            else if (blankLine)
                continue;
            pScriptLine->pLine[pScriptLine->uiSize++] = ch;
            continue;
        }
        if (!blankLine) {
            while (pScriptLine->uiSize && (pScriptLine->pLine[pScriptLine->uiSize - 1] == ' ' || pScriptLine->pLine[pScriptLine->uiSize - 1] == '\t'))
                pScriptLine->pLine[--pScriptLine->uiSize] = '\0';
            if (pScriptLine->uiSize) {
                pScriptLine->pLine[pScriptLine->uiSize] = '\0';
                return offset;
            }
        } else if (ch == '\0')
            return 0;
        ++pScriptLine->uiLineNumber;
        pScriptLine->uiSize = 0;
        memset(pScriptLine->pLine, 0, sizeof(pScriptLine->pLine));
    }
}
}   // namespace ns_ScriptCompiler_GetNextLine

// @f4 0x1404ecc00  shared/tesforms/gameplay/TESScriptCompiler.cpp:1753
namespace ns_ScriptCompiler_VerifyBlocks {
// The error text for a line that sits outside every begin/end block.

// One line of a console script being compiled.  src: PC_PDB_2019 (class name)
struct ScriptLine {
    uint32_t lineNumber;  // src: reasoned name
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    int32_t statement;  // src: reasoned name
};

// The state of one script compilation.  src: PC_PDB_2019 (class name)
class ScriptCompileData {
public:
    uint64_t input;
    uint64_t unk08;
    uint64_t cScriptName_pString;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t uiLastLineNumber;  // src: PDB 1.10.155 (name)
    uint32_t unk2c;
    uint64_t pOutput;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t listVariables_m_item;
    uint64_t listVariables_m_pkNext;
    uint64_t listRefObjects_m_item;
    uint64_t listRefObjects_m_pkNext;
    uint64_t pCurrentScript;
    BSSimpleList<ScriptLine*> listLines;  // src: PDB 1.10.155 (name)
};

// src: PC_PDB_2019 (class name)
class ScriptCompiler {
public:
    // src: PC_PDB_2019 0x1404eb730
    static void ScriptError(ScriptCompileData* data, const char* format, ...);

protected:
    bool VerifyBlocks(ScriptCompileData* data);
};

// Checks that every statement lies in a begin/end block and that blocks are neither nested nor unbalanced.
// src: PC_PDB_2019 0x1404ecc00
bool ScriptCompiler::VerifyBlocks(ScriptCompileData* apCompileData)
{
    bool bInsideBlock = false;
    for (BSSimpleList<ScriptLine*>* pList = &apCompileData->listLines; pList && (pList->m_pkNext || pList->m_item); pList = pList->m_pkNext) {
        ScriptLine* pCurrentLine = pList->m_item;
        switch (pCurrentLine->statement) {
        case 0x10:
            if (bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->lineNumber;
                ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return false;
            }
            bInsideBlock = true;
            break;
        case 0x11:
            if (!bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->lineNumber;
                ScriptError(apCompileData, "End without matching Begin.");
                return false;
            }
            bInsideBlock = false;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x1D:
        case 0x1F:
            break;
        default:
            if (!bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->lineNumber;
                ScriptError(apCompileData, "All script commands must be inside a begin/end block.");
                return false;
            }
            break;
        }
    }
    return true;
}
}   // namespace ns_ScriptCompiler_VerifyBlocks

// @f4 0x1404ecd20  shared/tesforms/gameplay/TESScriptCompiler.cpp:1823
namespace ns_ScriptCompiler_CountBlockLines {
struct SCRIPT_LINE
{
    uint32_t uiLineNumber;
    uint8_t parsedText[0x40c];
    int32_t sExpression;
};

struct BSSimpleList_SCRIPT_LINE_ptr
{
    SCRIPT_LINE* m_item;
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;
};

struct ScriptCompileData
{
    uint8_t compilerState[0x78];
    BSSimpleList_SCRIPT_LINE_ptr listLines;
};

struct ScriptBlock;

void ScriptCompiler_ScriptError(ScriptCompileData* compiler, const char* message, ...);

int32_t ScriptCompiler_CountBlockLines(ScriptBlock* block, ScriptCompileData* apCompileData, const uint32_t& apStartingLine)
{
    int32_t count = 0;
    int32_t done = 0;
    for (BSSimpleList_SCRIPT_LINE_ptr* pList = &apCompileData->listLines;
         pList && (pList->m_pkNext || pList->m_item); pList = pList->m_pkNext)
    {
        if (done)
            return count;

        SCRIPT_LINE* pCurrentLine = pList->m_item;
        if (pCurrentLine->uiLineNumber > apStartingLine)
        {
            switch (pCurrentLine->sExpression)
            {
            case 0x10:
                ScriptCompiler_ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return -1;
            case 0x11:
                done = 1;
                break;
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(apCompileData, "Begin without matching end starting on line %u.", apStartingLine);
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (done)
        return count;

    ScriptCompiler_ScriptError(apCompileData, "Mismatched begin/end block starting on line %u.", apStartingLine);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountBlockLines

// @f4 0x1404ecdf0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1883
namespace ns_ScriptCompiler_CountIfLines {
// One compiled script line: its number, then its first token's type at +0x410.
struct ScriptLine {
    uint32_t uiLineNumber;
    uint8_t pad04[0x40c];
    int32_t sExpression;
};

// A node of the singly linked list of script lines.
struct BSSimpleList_SCRIPT_LINE_ptr {
    ScriptLine* m_item;
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;
};

// The script compiler; its list of lines is at +0x78.
struct ScriptCompiler {
    uint8_t pad00[0x78];
    BSSimpleList_SCRIPT_LINE_ptr listLines;
    int CountIfLines(ScriptCompiler* compiler, const SCRIPT_LINE* line);
};


void ScriptCompiler_ScriptError(ScriptCompiler* compiler, const char* format, ...);

// Counts the lines after the given one up to the else/elseif/endif that closes its block, skipping nested
// if blocks (at most 10 deep) and lines of types 0x12-0x14. Reports an error and returns -1 when the block
// is never closed, nests too deep or meets a mismatched if/else/endif.
int ScriptCompiler::CountIfLines(ScriptCompiler* apCompileData, const SCRIPT_LINE* apStartingLine)
{
    int count = 0;
    int nested = 0;
    int done = 0;
    for (BSSimpleList_SCRIPT_LINE_ptr* pList = &apCompileData->listLines; pList && (pList->m_pkNext || pList->m_item) && !done; pList = pList->m_pkNext) {
        ScriptLine* pCurrentLine = pList->m_item;
        if (pCurrentLine->uiLineNumber > apStartingLine->uiLineNumber) {
            switch (pCurrentLine->sExpression) {
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0x16:
                ++nested;
                ++count;
                if (nested >= 10) {
                    ScriptCompiler_ScriptError(apCompileData, "Max nesting of %d exceeded.", 10);
                    return -1;
                }
                break;
            case 0x17:
            case 0x18:
                if (nested == 0)
                    done = 1;
                else
                    ++count;
                break;
            case 0x19:
                if (nested == 0) {
                    done = 1;
                } else {
                    --nested;
                    ++count;
                }
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(apCompileData, "Mismatched if/else/endif.");
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (done)
        return count;
    ScriptCompiler_ScriptError(apCompileData, "Mismatched if/else/endif block starting on line %u.", apStartingLine->uiLineNumber);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountIfLines

// @f4 0x1404ecf00  shared/tesforms/gameplay/TESScriptCompiler.cpp:1966
namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions {
struct ScriptCompiler;
struct ScriptParameter;
struct ScriptCompileData {
    const char* input;
    unsigned uiInputOffset;
    int eCompilerIndex;
    struct { char* data; unsigned short length, capacity; } cScriptName;
    int eLastError;
    bool bIsPartialScript;
    unsigned uiLastLineNumber;
    char* pOutput;
    unsigned uiOutputOffset;
    unsigned header_variableCount, header_refObjectCount, dataSize, header_m_uiLastID;
    bool header_bIsQuestScript;
};

struct SCRIPT_LINE {
    unsigned uiLineNumber;
    char pLine[512];
    unsigned uiSize, uiOffset;
    char pOutput[512];
    unsigned uiOutputSize;
    int sExpression;
    unsigned uiRefObjectIndex;
    int eScriptError;

    SCRIPT_LINE() : uiLineNumber(0), uiSize(0), uiOffset(0), uiOutputSize(0), eScriptError(0) {
        memset(pLine, 0, sizeof(pLine));
        memset(pOutput, 0, sizeof(pOutput));
    }
};

typedef bool (*CompileFunction)(unsigned short, const ScriptParameter*, SCRIPT_LINE*, ScriptCompileData*);

struct ScriptFunction {
    const char* name;
    const char* shortName;
    int opcode;
    const char* help;
    bool referenceFunction;
    unsigned short paramCount;
    const ScriptParameter* parameters;
    void* execute;
    CompileFunction compile;
    void* condition;
    bool editorFilter, invalidatesCellList;
};

struct SCRIPT_WORD {
    char pText[512];
    unsigned uiRefObjectIndex;
    char cVariableType;
    int eFunctionCode;
    unsigned uiVariableID;
    void* pForm;

    SCRIPT_WORD() {
        uiRefObjectIndex = 0;
        eFunctionCode = 0;
        cVariableType = 0;
        uiVariableID = 0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }
};

extern ScriptFunction scriptConsole[], scriptFunctions[];
extern int ScriptCompiler_GetNextWord(ScriptCompileData*, SCRIPT_WORD*, const char*, unsigned*, bool, bool);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, SCRIPT_WORD*, bool, bool);
extern void ScriptCompiler_ScriptError(ScriptCompileData*, const char*, ...);

struct DiagnosticName {
    char text[512];

    explicit DiagnosticName(const char* name) {
        char* dst = text;
        const char* src = name;
        while (*src && static_cast<unsigned>(src - name) < sizeof(text) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

unsigned ScriptCompiler_ReplaceVariablesAndFunctions(ScriptCompiler*, ScriptCompileData* apCompileData, const SCRIPT_LINE* apScriptLine,
                       const char* apPostfix, char* apExpLine) {
    size_t inSize = strlen(apPostfix);
    unsigned expCount = 0;
    for (unsigned n = 0; n < inSize; ++n) {
        if (isalpha(static_cast<unsigned char>(apPostfix[n])) || apPostfix[n] == '"') {
            SCRIPT_WORD currentWord;
            if (!ScriptCompiler_GetNextWord(apCompileData, &currentWord, apPostfix, &n, true, true))
                return 0;
            if (currentWord.uiRefObjectIndex) {
                if (currentWord.cVariableType == 'G')
                    apExpLine[expCount++] = currentWord.cVariableType;
                else
                    apExpLine[expCount++] = 'r';
                *reinterpret_cast<unsigned short*>(apExpLine + expCount) = static_cast<unsigned short>(currentWord.uiRefObjectIndex);
                expCount += 2;
            }
            if (currentWord.uiVariableID > 0) {
                apExpLine[expCount++] = currentWord.cVariableType;
                *reinterpret_cast<unsigned short*>(apExpLine + expCount) = static_cast<unsigned short>(currentWord.uiVariableID);
                expCount += 2;
            } else if (currentWord.cVariableType == 'X') {
                apExpLine[expCount++] = currentWord.cVariableType;
                *reinterpret_cast<unsigned short*>(apExpLine + expCount) = static_cast<unsigned short>(currentWord.eFunctionCode);
                expCount += 2;
                ScriptFunction* function = 0;
                if (currentWord.eFunctionCode >= 0x100 && currentWord.eFunctionCode < 0x309)
                    function = &scriptConsole[currentWord.eFunctionCode - 0x100];
                else if (currentWord.eFunctionCode >= 0x1000 && currentWord.eFunctionCode < 0x1332)
                    function = &scriptFunctions[currentWord.eFunctionCode - 0x1000];
                if (!function) {
                    ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Undefined function '%s'.", DiagnosticName(currentWord.pText).text);
                    return 0;
                }
                if (function->referenceFunction && apCompileData->header_bIsQuestScript && !currentWord.uiRefObjectIndex) {
                    ScriptCompiler_ScriptError(apCompileData, "Reference function '%s' requires explicit reference in quest script.", DiagnosticName(currentWord.pText).text);
                    return 0;
                }
                if (function->parameters) {
                    const ScriptParameter* pParameterDef = function->parameters;
                    CompileFunction pCompile = function->compile;
                    unsigned short sCount = function->paramCount;
                    SCRIPT_LINE tempLine;
                    strcpy_s(tempLine.pLine, sizeof(tempLine.pLine), apPostfix + n);
                    tempLine.uiOutputSize = 0;
                    tempLine.uiLineNumber = apScriptLine->uiLineNumber;
                    if (!pCompile(sCount, pParameterDef, &tempLine, apCompileData))
                        return 0;
                    unsigned size = tempLine.uiOutputSize;
                    *reinterpret_cast<unsigned short*>(apExpLine + expCount) = static_cast<unsigned short>(size);
                    expCount += 2;
                    memcpy(apExpLine + expCount, tempLine.pOutput, size);
                    expCount += size;
                    n += tempLine.uiOffset;
                } else {
                    *reinterpret_cast<unsigned short*>(apExpLine + expCount) = 0;
                    expCount += 2;
                }
            } else if (currentWord.cVariableType != 'G') {
                if (currentWord.uiRefObjectIndex || !ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, &currentWord, false, false)) {
                    ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Unknown command '%s'.", DiagnosticName(currentWord.pText).text);
                    return 0;
                }
                apExpLine[expCount++] = 'Z';
                *reinterpret_cast<unsigned short*>(apExpLine + expCount) = static_cast<unsigned short>(currentWord.uiRefObjectIndex);
                expCount += 2;
            }
        }
        if (n < inSize)
            apExpLine[expCount++] = apPostfix[n];
    }
    apExpLine[expCount + 1] = 0;
    return expCount;
}
}   // namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions

// @f4 0x1404ed390  shared/tesforms/gameplay/TESScriptCompiler.cpp:2107
namespace ns_ScriptCompiler_GetFunction {
extern "C" __declspec(dllimport) int _stricmp(const char *string1, const char *string2);

// A word of the script being compiled.

// One entry of a script-function table: the long and the short name of the function,
// its output code and the callbacks that run it.

// flow[], scriptFunctions[] and scriptConsole[] are contiguous tables of entries:
// each DAT_...d0 names a table, the DAT_...d8 symbols name the short-name cells the
// loops walk.
extern SCRIPT_FUNCTION flow[];
extern SCRIPT_FUNCTION scriptFunctions[];
extern SCRIPT_FUNCTION scriptConsole[];
extern const char *scriptFunctions_0_pShortName[];
extern const char *scriptFunctions_818_pShortName[];
extern const char *scriptConsole_521_pShortName[];

// Looks the word up in the flow, script-function and console tables and stores its
// function code. Returns 1 when the word names a function, 0 otherwise.
char ScriptCompiler_GetFunction(SCRIPT_WORD *apWord) // ScriptCompiler::GetFunction  // src: PDB 1.10.155
{
    int i = 0;
    int iConsole = 0;
    const char **pName;

    pName = &flow[0].pShortName;
    do
    {
        if (_stricmp(pName[-1], apWord->pText) == 0 || _stricmp(pName[0], apWord->pText) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = flow[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)scriptFunctions_0_pShortName);

    i = 0;
    pName = &scriptFunctions[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = scriptFunctions[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)scriptFunctions_818_pShortName);

    pName = &scriptConsole[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = scriptConsole[iConsole].eOutput;
            return 1;
        }
        pName += 10;
        ++iConsole;
    } while ((__int64)pName < (__int64)scriptConsole_521_pShortName);
    return 0;
}
}   // namespace ns_ScriptCompiler_GetFunction

// @f4 0x1404ed510  shared/tesforms/gameplay/TESScriptCompiler.cpp:802
namespace ns_ScriptCompiler_GetNextWord {
class TESFile;
class TBO_InstanceData;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
struct FORM;
struct FORM_GROUP;
template<class K, class V> class BSTHashMap;

class TESQuest : public TESForm {};

struct SCRIPT_WORD {
    char pText[512];
    unsigned uiRefObjectIndex;
    char cVariableType;

    // Replace percent signs before including a token in an error message.
    void diagnosticText(char (&buffer)[512]) const {
        char* dst = buffer;
        const char* src = pText;
        while (*src && static_cast<unsigned>(src - pText) < sizeof(buffer) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompileData;
struct SCRIPT_REFERENCED_OBJECT {
    char cEditorID[0x10];
    TESForm* pForm;
};
extern bool ScriptCompileData_GetVariable(ScriptCompileData*, SCRIPT_WORD*);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, SCRIPT_WORD*, bool, bool);
extern SCRIPT_REFERENCED_OBJECT* ScriptCompileData_GetReferencedObject_uint(ScriptCompileData*, unsigned);
extern bool ScriptCompiler_GetFunction(SCRIPT_WORD*);
extern void ScriptCompiler_ScriptError(ScriptCompileData*, const char*, ...);

int ScriptCompiler_GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* apNextWord, char* apExpLine,
                  unsigned& auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef) {
    while (apExpLine[auiLineOffset] == ' ' || apExpLine[auiLineOffset] == '\t' || apExpLine[auiLineOffset] == ',')
        ++auiLineOffset;
    int length = 0;
    if (apExpLine[auiLineOffset] == '"') {
        int quotes = 0;
        for (int i = static_cast<int>(auiLineOffset); apExpLine[i]; ++i)
            if (apExpLine[i] == '"')
                ++quotes;
        if (quotes < 2 || (quotes & 1)) {
            ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Mismatched quotes.");
            return 0;
        }
        char* open = strchr(apExpLine + auiLineOffset, '"');
        *open = ' ';
        char* close = strchr(apExpLine + auiLineOffset, '"');
        *close = 0;
        strcpy_s(apNextWord->pText, sizeof(apNextWord->pText), open + 1);
        length = static_cast<int>(strlen(apNextWord->pText));
        *open = '"';
        *close = '"';
        auiLineOffset += length + 2;
        // A dot after a quoted name starts a qualified reference.
        if (apExpLine[auiLineOffset] == '.') {
            if (!abAllowVariable) {
                ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Reference not allowed in this context.");
                return 0;
            }
            if (apNextWord->uiRefObjectIndex > 0) {
                ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Invalid reference syntax.");
                return 0;
            }
            ++auiLineOffset;
            if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef)) {
                char cleanedLine[512];
                apNextWord->diagnosticText(cleanedLine);
                ScriptCompiler_ScriptError(apCompileData, "Unknown object '%s'.", cleanedLine);
                return 0;
            }
            return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
        }
        apNextWord->pText[length] = 0;
    }

    if (length == 0) {
        while (isalnum(static_cast<unsigned char>(apExpLine[auiLineOffset])) ||
               apExpLine[auiLineOffset] == '-' || apExpLine[auiLineOffset] == '.' || apExpLine[auiLineOffset] == '_') {
            apNextWord->pText[length++] = apExpLine[auiLineOffset++];
            if (apNextWord->pText[length - 1] == '.') {
                if (isalpha(static_cast<unsigned char>(apNextWord->pText[0]))) {
                    if (!abAllowVariable) {
                        ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Reference not allowed in this context.");
                        return 0;
                    }
                    if (apNextWord->uiRefObjectIndex != 0) {
                        ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Invalid reference syntax.");
                        return 0;
                    }
                    apNextWord->pText[length - 1] = 0;
                    if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef)) {
                        char cleanedLine[512];
                        apNextWord->diagnosticText(cleanedLine);
                        ScriptCompiler_ScriptError(apCompileData, "Unknown object '%s'.", cleanedLine);
                        return 0;
                    }
                    return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
                }
                if (isdigit(static_cast<unsigned char>(apNextWord->pText[0])) && abAllowVariable &&
                    apNextWord->uiRefObjectIndex == 0 && !isdigit(static_cast<unsigned char>(apExpLine[auiLineOffset]))) {
                    apNextWord->pText[length - 1] = 0;
                    if (ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef))
                        return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
                    apNextWord->pText[length - 1] = '.';
                }
            }
            apNextWord->pText[length] = 0;
        }
    }

    if (abAllowVariable) {
        if (apNextWord->uiRefObjectIndex > 0) {
            if (!ScriptCompileData_GetVariable(apCompileData, apNextWord) && !ScriptCompiler_GetFunction(apNextWord)) {
                char cleanedLine[512];
                apNextWord->diagnosticText(cleanedLine);
                ScriptCompiler_ScriptError(apCompileData, "Unknown variable or function '%s'.", cleanedLine);
                return 0;
            }
            SCRIPT_REFERENCED_OBJECT* pScriptRefObj = ScriptCompileData_GetReferencedObject_uint(apCompileData, apNextWord->uiRefObjectIndex);
            TESObjectREFR* pRefTest = dynamic_cast<TESObjectREFR*>(pScriptRefObj->pForm);
            TESQuest* pQuestTest = dynamic_cast<TESQuest*>(pScriptRefObj->pForm);
            if (!pRefTest && !pQuestTest && !abAllowUnknownRef) {
                if (pScriptRefObj->pForm)
                    ScriptCompiler_ScriptError(apCompileData, "Syntax error.  Invalid reference '%s' (only quests and object references are allowed in this context).", pScriptRefObj->pForm->GetFormEditorID());
                return 0;
            }
            if (pQuestTest && apNextWord->cVariableType == 'X') {
                ScriptCompiler_ScriptError(apCompileData, "Syntax error.  Functions may not be called on quests.");
                return 0;
            }
        }
        if (apNextWord->cVariableType == 0 && !ScriptCompileData_GetVariable(apCompileData, apNextWord))
            ScriptCompiler_GetFunction(apNextWord);
    }
    return length;
}
}   // namespace ns_ScriptCompiler_GetNextWord

// @f4 0x1404ed9b0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2207
// src: PDB 1.10.155 name ScriptCompiler::SkipWhiteSpace.
// src: parser caller and the tab, space and comma delimiters.
void ScriptCompiler_SkipWhiteSpace(const char* apExpLine, uint32_t& auiLineOffset)
{
    for (;;) {
        switch (apExpLine[auiLineOffset]) {
        case '\t':
        case ' ':
        case ',':
            ++auiLineOffset;
            break;
        default:
            return;
        }
    }
}

// @f4 0x1404ed9f0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2180
// src: reasoned balanced-quote check
bool CheckQuotes(const char* apExpLine, int auiLineOffset) {
    int count = 0;
    const char* p = apExpLine + (long long)auiLineOffset;
    if (*(apExpLine + auiLineOffset) == count) return false;
    do {
        if (*p == '"') ++count;
        ++p;
    } while (*p != 0);
    if (count >= 2 && (count & 1) == 0) return true;
    return false;
}

// @f4 0x1404eda30  shared/tesforms/gameplay/TESScriptCompiler.cpp:2148
// src: PDB 1.10.155 name ScriptCompiler::CheckParentheses.
// Returns true when the parentheses from pos to the end of the
// null-terminated string form a balanced sequence.
bool ScriptCompiler_CheckParentheses(const char* apExpLine, int auiLineOffset) // src: reasoned (balances '(' and ')' from an index to end of string; parser helper near script argument parsing)
{
    int count = 0;
    for (int i = auiLineOffset; apExpLine[i]; ++i)
    {
        switch (apExpLine[i])
        {
        case '(':
            ++count;
            break;
        case ')':
            --count;
            break;
        }
    }
    if (count == 0) return true;
    return false;
}

// @f4 0x1404eda80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESScriptCompiler_lambda_0da86e2f_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1404edab0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESScriptCompiler_lambda_0da86e2f_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1404edb50  shared/tesforms/gameplay/TESScriptCompiler.cpp:989
// src: PC_PDB_2019 0x1404edb50
int axtoi(char* hexStg)
{
	int n = 0;
	int m = 0;
	int count;
	int intValue = 0;
	int digit[12];

	while (n < 8) {
		if (hexStg[n] == '\0')
			break;
		if (hexStg[n] > 0x29 && hexStg[n] < 0x40)
			digit[n] = hexStg[n] & 0x0f;
		else if (hexStg[n] >= 'a' && hexStg[n] <= 'f')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else if (hexStg[n] >= 'A' && hexStg[n] <= 'F')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else
			break;
		n++;
	}
	count = n;
	m = n - 1;
	for (n = 0; n < count; ++n) {
		intValue = intValue | (digit[n] << (m << 2));
		m--;
	}
	return intValue;
}

// @f4 0x1404edc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_70a65a26_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call

// @f4 0x1404edc80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_c54b83fc_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call

// @f4 0x1404edd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_b2238477_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_b2238477_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_b2238477_operator_call

// @f4 0x1404edd90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptCompiler_lambda_cb9107cb_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1404eddb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl

// @f4 0x1404ede00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_9d1976e6_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call

// @f4 0x1404ede50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl

// @f4 0x1404edeb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_8189c6e1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call

// @f4 0x1404edf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl

// @f4 0x1404ee030  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_579124e7(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1404ee0b0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde

// @f4 0x1404ee200  shared/tesforms/gameplay/TESScriptCompiler.h:90
namespace ns_SCRIPT_LINE_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

SCRIPT_LINE* SCRIPT_LINE_ctor(SCRIPT_LINE* self)
{
    self->uiLineNumber = 0;
    self->uiSize = 0;
    self->uiOffset = 0;
    self->uiOutputSize = 0;
    self->eScriptError = 0;
    memset_2((reinterpret_cast<uint64_t>(&self->pLine)), 0, 0x200);
    memset_2(reinterpret_cast<uint64_t>(&self->pOutput), 0, 0x200);
    return self;
}
}   // namespace ns_SCRIPT_LINE_ctor

// @f4 0x1404ee250  shared/tesforms/gameplay/TESScriptCompiler.h:57
namespace ns_SCRIPT_WORD_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t SCRIPT_WORD_ctor(SCRIPT_WORD* self)
{
    self->uiRefObjectIndex = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self) + 0x208) = static_cast<uint64_t>(0);
    self->cVariableType = static_cast<uint8_t>(0);
    self->pForm = 0;
    memset_2(reinterpret_cast<uint64_t>(self), 0, 0x200);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_SCRIPT_WORD_ctor

// @f4 0x1404ee290  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SCRIPT_LINE_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SCRIPT_LINE_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SCRIPT_LINE_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->m_item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_dtor

// @f4 0x1404ee350  shared/tesforms/gameplay/TESScriptCompiler.cpp:2260
namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState {
struct Localm118;
struct Object;
struct MovementLargeDelta_CurrentState;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x8];
	unsigned int MatchedFromState_eFromSpeed;
	unsigned int MatchedFromState_eFromDirection;
	char pad10[0x8];
	unsigned __int64 pTextToMatch;
	unsigned char bMatched;
};

struct MovementLargeDelta_CurrentState
{
	unsigned int eFromSpeed;
	unsigned int eFromDirection;
};

void MovementLargeDelta_GenerateIdleSelectionString_CurrentState(MovementLargeDelta_CurrentState*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_CurrentState(Object* apThis, MovementLargeDelta_CurrentState* arFromState)
{
	Localm118 stateName;
	MovementLargeDelta_GenerateIdleSelectionString_CurrentState(arFromState, &stateName, 0x104);
	unsigned int u182 = (unsigned int)_stricmp((const char*)&stateName, (const char*)apThis->pTextToMatch);
	unsigned char v0 = !(unsigned int)u182;
	apThis->bMatched = v0;
	if (v0)
	{
	apThis->MatchedFromState_eFromSpeed = arFromState->eFromSpeed;
	unsigned int v1 = arFromState->eFromDirection;
	apThis->MatchedFromState_eFromDirection = v1;
	return BSContainer::Stop;
	}
	return BSContainer::Continue;
}
}   // namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState

// @f4 0x1404ee3d0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2275
namespace ns_FindMovementIdleEnumHelper_operator_call_DesiredState {
struct Localm118;
struct Object;
struct MovementLargeDelta_DesiredState;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x10];
	unsigned int MatchedToState_eToSpeed;
	unsigned int MatchedToState_eToDirection;
	unsigned __int64 pTextToMatch;
	unsigned char bMatched;
};

struct MovementLargeDelta_DesiredState
{
	unsigned int eToSpeed;
	unsigned int eToDirection;
};

void MovementLargeDelta_GenerateIdleSelectionString_DesiredState(MovementLargeDelta_DesiredState*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_DesiredState(Object* apThis, MovementLargeDelta_DesiredState* arToState)
{
	Localm118 stateName;
	MovementLargeDelta_GenerateIdleSelectionString_DesiredState(arToState, &stateName, 0x104);
	unsigned int u182 = (unsigned int)_stricmp((const char*)&stateName, (const char*)apThis->pTextToMatch);
	unsigned char v0 = !(unsigned int)u182;
	apThis->bMatched = v0;
	if (v0)
	{
	apThis->MatchedToState_eToSpeed = arToState->eToSpeed;
	unsigned int v1 = arToState->eToDirection;
	apThis->MatchedToState_eToDirection = v1;
	return BSContainer::Stop;
	}
	return BSContainer::Continue;
}
}   // namespace ns_FindMovementIdleEnumHelper_operator_call_DesiredState

// @f4 0x1404ee450
namespace ns_BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_SCRIPT_LINE_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor(int flags)
{
    BSSimpleList_SCRIPT_LINE_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor

// @f4 0x1404ee4b0
namespace ns_FindMovementIdleEnumHelper_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Enumeration helper that looks for a movement idle.
struct FindMovementIdleEnumHelper
{
    FindMovementIdleEnumHelper* FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags);
};

void MovementLargeDelta_IEnumVisitor_dtor(FindMovementIdleEnumHelper* helper);

// Deleting destructor: runs the base destructor and frees the object when asked to.
FindMovementIdleEnumHelper* FindMovementIdleEnumHelper::FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags)
{
    MovementLargeDelta_IEnumVisitor_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_FindMovementIdleEnumHelper_scalar_deleting_dtor

// @f4 0x1404ee510
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IFormFactory_IFactoryVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FindObjectTypeHelper_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IFormFactory_IFactoryVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404ee570
namespace ns_MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MovementLargeDelta_IEnumVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    MovementLargeDelta_IEnumVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor

// @f4 0x1404ee5d0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_SCRIPT_LINE_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct BSSimpleList_SCRIPT_LINE_ptr {
    explicit BSSimpleList_SCRIPT_LINE_ptr(void* const& value)
    {
        void* copy = value;
        m_pkNext = NULL;
        m_item = copy;
    }

    void* m_item;               // 00
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;  // 08

    void BSSimpleList_SCRIPT_LINE_AddTail(void* const& value, BSSimpleList_SCRIPT_LINE_ptr* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `item` in the empty head, or append a node (from `createNode` when given).
void BSSimpleList_SCRIPT_LINE_ptr::BSSimpleList_SCRIPT_LINE_AddTail(void* const& item, BSSimpleList_SCRIPT_LINE_ptr* (*apAllocateFn)(void* item, void* apArg), void* apArg)
{
    if (item == NULL)
    {
        return;
    }
    BSSimpleList_SCRIPT_LINE_ptr* pkCur = this;
    while (pkCur->m_pkNext != NULL)
    {
        pkCur = pkCur->m_pkNext;
    }
    if (pkCur->m_item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            pkCur->m_pkNext = apAllocateFn(item, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_SCRIPT_LINE_ptr), 0, false);
        pkCur->m_pkNext = memory ? new (memory) BSSimpleList_SCRIPT_LINE_ptr(item) : NULL;
        return;
    }
    pkCur->m_item = item;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_AddTail

// @f4 0x1404ee6f0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty {
class BSSimpleList_SCRIPT_LINE_ptr {
public:
    bool BSSimpleList_SCRIPT_LINE_IsEmpty();
    void* m_item;
    void* m_pkNext;
};

bool BSSimpleList_SCRIPT_LINE_ptr::BSSimpleList_SCRIPT_LINE_IsEmpty()
{
    return m_pkNext == nullptr && m_item == nullptr;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty

// @f4 0x1404ee710  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct BSSimpleList_SCRIPT_LINE_ptr
{
    void* m_item;      // 00
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;  // 08

    void BSSimpleList_SCRIPT_LINE_RemoveAll(void (*a_func)(BSSimpleList_SCRIPT_LINE_ptr*, void*), void* a_context);
};

void BSSimpleList_SCRIPT_LINE_ptr::BSSimpleList_SCRIPT_LINE_RemoveAll(void (*apDeallocateFn)(BSSimpleList_SCRIPT_LINE_ptr*, void*), void* apArg)
{
    while (m_pkNext) {
        BSSimpleList_SCRIPT_LINE_ptr* node = m_pkNext;
        BSSimpleList_SCRIPT_LINE_ptr* pkSave = node->m_pkNext;
        node->m_pkNext = 0;
        if (apDeallocateFn) {
            apDeallocateFn(m_pkNext, apArg);
        } else if (BSSimpleList_SCRIPT_LINE_ptr* doomed = m_pkNext) {
            doomed->BSSimpleList_SCRIPT_LINE_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        m_pkNext = pkSave;
    }
    m_item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll

// @f4 0x1404ee7e0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead {
struct BSSimpleList_SCRIPT_LINE_ptr
{
    void* m_item;
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_SCRIPT_LINE_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_SCRIPT_LINE_ptr* node, void* context);

void BSSimpleList_SCRIPT_LINE_RemoveAll(BSSimpleList_SCRIPT_LINE_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_SCRIPT_LINE_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_SCRIPT_LINE_ptr* pkNext = list->m_pkNext;
    if (pkNext != NULL)
    {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(pkNext, apArg);
        }
        else
        {
            BSSimpleList_SCRIPT_LINE_RemoveAll(pkNext, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
        }
    }
    else
    {
        list->m_item = NULL;
    }
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead

// @f4 0x1404ee8d0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2231
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t GetObjectName() = 0;
};
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t GetObjectType() = 0;
};

uint32_t FindObjectTypeHelper_VisitFactory(uint64_t self, uint64_t arFactory)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(arFactory)->GetObjectName();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value3), reinterpret_cast<const char*>(callResult1)));
    if (!(callResult2 != 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arFactory);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_30*>(arFactory)->GetObjectType();
        *reinterpret_cast<uint32_t*>(self + 0x10) = static_cast<uint32_t>(callResult3);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// @f4 0x1429d17e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler

// @f4 0x1429d1810  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptCompiler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d1820  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler);
}

// @f4 0x1429d1830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler

// @f4 0x1429d1840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x1429d1850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x1429d1860  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler);
}

// @f4 0x1429d1870  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float DEG_15_TESScriptCompiler;

void init_DEG_15_TESScriptCompiler()
{
	DEG_15_TESScriptCompiler = 15.0f * DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_DEG_15_TESScriptCompiler

// @f4 0x1429d1890  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESScriptCompiler {
extern float DEG_TO_RAD_TESScriptCompiler;
extern float DEG_1_TESScriptCompiler;

void init_DEG_1_TESScriptCompiler()
{
    DEG_1_TESScriptCompiler = DEG_TO_RAD_TESScriptCompiler;
}
}   // namespace ns_init_DEG_1_TESScriptCompiler

// @f4 0x1429d18b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESScriptCompiler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptCompiler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptCompiler, 0);
}

// @f4 0x1429d18c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TESScriptCompiler;
extern float fBS2HkScaleSC_TESScriptCompiler;

float init_bhkConvert_fBS2HkScaleSC_TESScriptCompiler()
{
    fBS2HkScaleSC_TESScriptCompiler = 1.0f / fHk2BSScaleSC_TESScriptCompiler;
    return 1.0f / fHk2BSScaleSC_TESScriptCompiler;
}

// @f4 0x1429d18e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler {
extern float DEG_15_TESScriptCompiler;
extern float fMaxAngleToConsiderForwardC_TESScriptCompiler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler()
{
    fMaxAngleToConsiderForwardC_TESScriptCompiler = DEG_15_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler

// @f4 0x1429d1900  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleS_TESScriptCompiler()
{
    fSmallAngleS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler

// @f4 0x1429d1920  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleSpeedS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler()
{
    fSmallAngleSpeedS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler

// @f4 0x1429d1940  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESScriptCompiler;

// Original: dynamic initializer for 'bhkConvert::vBS2HkScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESScriptCompiler()
{
    float v = fBS2HkScaleSC_TESScriptCompiler;
    vBS2HkScaleSC_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_1_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_2_TESScriptCompiler = v;
}

// @f4 0x1429d1970  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler {
extern "C" float fHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESScriptCompiler;

// Original: dynamic initializer for 'bhkConvert::vHk2BSScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler()
{
    float v = fHk2BSScaleSC_TESScriptCompiler;
    vHk2BSScaleSC_TESScriptCompiler = v;
    vHk2BSScaleSC_m128_f32_1_TESScriptCompiler = v;
    vHk2BSScaleSC_m128_f32_2_TESScriptCompiler = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler

// @f4 0x142b6c5f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler

// @f4 0x142b6c650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler

// @f4 0x142b6c660
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
}

// @f4 0x142b6c670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x142b6c680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x142b6c690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler
