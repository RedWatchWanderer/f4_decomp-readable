// Functions of shared/tesforms/gameplay/TESScriptCompiler in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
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

// @f4 0x1404e7250
namespace ns_TESScriptCompiler_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_3917b636_operator_call

// @f4 0x1404e72a0
namespace ns_TESScriptCompiler_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_4b841932_operator_call

// @f4 0x1404e73e0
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

struct BufferedContainer {
    char field_00[0x10];
    void* buffer;
    char field_18[0x18];
    void* storage;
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
void ScriptCompileData_dtor(BufferedContainer* object)
{
    ScriptCompileData_ClearAllScriptLines(object);
    ScriptCompileData_ClearAllReferenceObjects(object);
    ScriptCompileData_ClearAllVariables(object);
    FreeMemory(object->storage);
    BSSimpleList_SCRIPT_LINE_dtor(object->member_78);
    BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(object->member_60);
    BSSimpleList_ScriptVariable_dtor(object->member_50);
    if (object->buffer) {
        FreeMemory(object->buffer);
        object->buffer = 0;
    }
}
}   // namespace ns_ScriptCompileData_dtor

// @f4 0x1404e74a0
namespace ns_ScriptCompileData_GetVariable {
enum COMPILER_NAME : int;
enum SCRIPT_ERROR : int;
enum SCRIPT_OUTPUT : int;
struct SCRIPT_REFERENCED_OBJECT;
struct SCRIPT_LINE;
struct TESFileCollection;

// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155
struct SCRIPT_LOCAL
{
    unsigned int uiID;
    float fValue;
    bool bIsInteger;
};

// src: PDB 1.10.155
struct ScriptVariable
{
    SCRIPT_LOCAL data;
    BSStringT cName;
};

// src: PDB 1.10.155
struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int refObjectCount;
    unsigned int dataSize;
    unsigned int m_uiLastID;
    bool bIsQuestScript;
    bool bIsMagicEffectScript;
    bool bIsCompiled;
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
struct SCRIPT_WORD
{
    char pText[512];
    unsigned int uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    unsigned int uiVariableID;
    TESForm* pForm;
};

class Script
{
public:
    char FindVariable(const char* apText, unsigned int* apVariableID) const; // src: PC_PDB_2019 0x1404e3000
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
    const size_t wordLength = strlen(apCurrentWord->pText);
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

    for (const BSSimpleList<ScriptVariable*>* node = &listVariables; node; node = node->m_pkNext)
    {
        const ScriptVariable* variable = node->m_item;
        if (!variable)
            break;

        if (_strnicmp(variable->cName.pString ? variable->cName.pString : "", apCurrentWord->pText, wordLength) == 0)
        {
            const char* name = variable->cName.pString ? variable->cName.pString : "";
            const unsigned char next = static_cast<unsigned char>(name[wordLength]);
            if (!isalnum(next) && next != '-' && next != '_')
            {
                apCurrentWord->cVariableType = variable->data.bIsInteger ? 's' : 'f';
                apCurrentWord->uiVariableID = variable->data.uiID;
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

    const TESForm* form = TESForm_GetFormByEditorID_char(apCurrentWord->pText);
    bool foundGlobal;
    if (form && form->cFormType == TESForm::kGlobal && GetReferencedObject(apCurrentWord, false, false))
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

// @f4 0x1404e78f0
namespace ns_ScriptCompileData_VerifyReferencedObjectList {
extern uint8_t str_empty[];
extern uint64_t ScriptCompiler_ScriptError(uint64_t, uint64_t, uint64_t);

uint8_t ScriptCompileData_VerifyReferencedObjectList(int64_t argument1)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t value3;
  uint8_t *value4;

  value2 = (uint64_t *)(argument1 + 0x60);
  do {
    if ((value2 == (uint64_t *)0x0) ||
       (value1 = (uint64_t *)*value2, value1 == (uint64_t *)0x0)) {
      return (1);
    }
    value2 = (uint64_t *)value2[1];
  } while ((value1[2] != 0) || (*(int *)(value1 + 3) != 0));
  value4 = (uint8_t *)str_empty;
  if ((uint8_t *)*value1 != (uint8_t *)0x0) {
    value4 = (uint8_t *)*value1;
  }
  value3 = ScriptCompiler_ScriptError((uint64_t)(argument1), (uint64_t)("Unknown referenced object \'%s\'."), (uint64_t)(value4));
  return (uint8_t)(value3 & 0xffffffffffffff00);
}
}   // namespace ns_ScriptCompileData_VerifyReferencedObjectList

// @f4 0x1404e7950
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

// @f4 0x1404e7a30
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
    void* pCurrentScript;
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
    RefObjectList* list = &listRefObjects;
    while (list && !BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(list))
        DestroyFront(list);
}
}   // namespace ns_ScriptCompileData_ClearAllReferenceObjects

// @f4 0x1404e7b60
namespace ns_ScriptCompileData_ClearAllVariables {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct Current {
    uint64_t unk00;
    uint64_t unk08;
    void* buffer;
};

struct Node {
    Current* current;
    Node* link;
};

struct NodeList {
    Current* current;
    Node* top;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    NodeList list;
};

bool BSSimpleList_ScriptVariable_IsEmpty(NodeList* list);
void BSSimpleList_ScriptVariable_RemoveAll(Node* node, int a, int b);

void ScriptCompileData_ClearAllVariables(Owner* owner)
{
    NodeList* list = &owner->list;
    {
        while (list && !BSSimpleList_ScriptVariable_IsEmpty(list)) {
            Current* cur = list->current;
            if (cur) {
                void* buf = cur->buffer;
                if (buf) {
                    HeapFree(buf);
                    cur->buffer = 0;
                }
                HeapFree(cur);
            }
            Node* node = list->top;
            if (node) {
                list->top = node->link;
                list->current = node->current;
                node->link = 0;
                BSSimpleList_ScriptVariable_RemoveAll(node, 0, 0);
                HeapFree(node);
            } else {
                list->current = 0;
            }
        }
    }
}
}   // namespace ns_ScriptCompileData_ClearAllVariables

// @f4 0x1404e7c90
namespace ns_ScriptCompiler_ctor {
// Returns the object itself.
void* ScriptCompiler_ctor(void* self) { return self; }
}   // namespace ns_ScriptCompiler_ctor

// @f4 0x1404e7ca0
namespace ns_ScriptCompiler_dtor {
// Does nothing (an empty override or callback).
void ScriptCompiler_dtor()
{
}
}   // namespace ns_ScriptCompiler_dtor

// @f4 0x1404e7cb0
namespace ns_ScriptCompiler_CompilePartialScript {
struct ScriptCompileData
{
    void* m0;
    char pad8[0x4];
    int m0c;
    bool m10[20];
    uint8_t m24;
    uint8_t pad25[0x4b];
    void* m70;
    unsigned char permtail[16];
};

extern uint64_t compilerNames[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
extern "C" void ScriptCompileData_ctor(ScriptCompileData*);
void ScriptCompileData_dtor(ScriptCompileData*);
uint8_t ScriptCompiler_Compile(void*, void*, ScriptCompileData*);

uint8_t ScriptCompiler_CompilePartialScript(void* a1, void* a2, uint64_t a3, int a4)
{
    __declspec(align(8)) ScriptCompileData compileData;
    void* saved = a2;

    ScriptCompileData_ctor(&compileData);
    compileData.m0c = a4;
    compileData.m24 = 1;
    compileData.m70 = saved;
    if (a4 != 1)
    {
        uint64_t vtable = *(uint64_t*)saved;
        if ((((int(*)(void*))((void**)vtable)[0x1c8 / 8])(saved)) != 0)
        {
            void** t1 = *(void***)compileData.m70;
            void* str = ((void*(*)(void*))t1[0x1d0 / 8])(compileData.m70);
            BSStringT_char_1_DynamicMemoryManagementPol_Set((&compileData.m10)[0], str, 0);
            goto done;
        }
    }
    int idx = compileData.m0c;
    void* str = (void*)compilerNames[idx];
    BSStringT_char_1_DynamicMemoryManagementPol_Set(compileData.m10, str, 0);
done:
    compileData.m0 = (void *)(*(uint64_t*)((uint8_t*)saved + 0x38));
    uint8_t result = ScriptCompiler_Compile(a1, saved, &compileData);
    ScriptCompileData_dtor(&compileData);
    return result;
}
}   // namespace ns_ScriptCompiler_CompilePartialScript

// @f4 0x1404e7d80
namespace ns_ScriptCompiler_CompileFullScript {
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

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
    Source* source;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void ScriptCompileData_ctor(Context* context);
bool ScriptCompiler_Compile(void* owner, Source* source, Context* context);
void ScriptCompileData_dtor(Context* context);

bool ScriptCompiler_CompileFullScript(void* owner, Source* source, uint32_t argument)
{
    Context context;
    ScriptCompileData_ctor(&context);
    context.object = source->unk38;
    context.argument = argument;
    context.source = source;
    context.flag = false;
    bool result = ScriptCompiler_Compile(owner, source, &context);
    ScriptCompileData_dtor(&context);
    return result;
}
}   // namespace ns_ScriptCompiler_CompileFullScript

// @f4 0x1404e7e00
namespace ns_ScriptCompiler_StandardCompile {
class TESForm;
class TESObjectREFR;
class TESFile;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy);
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
};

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

    uint8_t GetFormType() const { return formType; }

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t field_1b;
};

class TESObjectREFR : public TESForm
{
public:
    char field_20[0xc0];
    TESForm* objectReference;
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

class TESObject : public TESForm
{
};

class TESObjectBOOK : public TESObject
{
};

class TESActorBase : public TESObject
{
};

class EffectSetting : public TESForm
{
};

class TESPackage : public TESForm
{
};

class TESCombatStyle : public TESForm
{
};

class BGSListForm : public TESForm
{
};

class BGSMenuIcon : public TESForm
{
};

class BGSPerk : public TESForm
{
};

class BGSNote : public TESForm
{
};

class BGSEncounterZone : public TESForm
{
};

class TESIdleForm : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class BGSLocationRefType : public BGSKeyword
{
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct Script
{
    char field_0[0x58];
    TESQuest* ownerQuest;
    TESQuest* GetOwnerQuest() const { return ownerQuest; }
};

struct ScriptCompileData
{
    char field_0[0x70];
    Script* script;
};

struct ScriptLineBuffer
{
    uint32_t lineNumber;
    char line[0x200];
    uint32_t lineLength;
    uint32_t lineOffset;
    char output[0x200];
    uint32_t outputLength;
};

struct ScriptParameter
{
    const char* name;
    int type;
    bool optional;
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
        refIndex = 0;
        variableID = 0;
        variableType = 0;
        functionCode = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }

    char text[0x200];
    uint32_t refIndex;
    char variableType;
    uint32_t functionCode;
    uint32_t variableID;
    TESForm* form;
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

inline void WriteIdleState(ScriptLineBuffer* line, const MovementSelectIdleState& state)
{
    uint32_t* dest = reinterpret_cast<uint32_t*>(&line->output[line->outputLength]);
    dest[0] = state.field_0;
    dest[1] = state.field_4;
}

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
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
bool ScriptCompilerStandardCompile(unsigned short parameterCount, const ScriptParameter* parameters, ScriptLineBuffer* line,
                   ScriptCompileData* compileData)
{
    line->lineOffset = 0;
    char* countDestination = &line->output[line->outputLength];
    *reinterpret_cast<unsigned short*>(countDestination) = parameterCount;
    line->outputLength += 2;

    for (short index = 0; index < parameterCount; ++index)
    {
        bool lookForVariable = scriptParameterDefs[parameters[index].type].lookForVariable;
        SCRIPT_WORD word;
        int length = ScriptCompiler_GetNextWord(compileData, &word, line->line, &line->lineOffset, lookForVariable, false);
        if (!length)
        {
            if (!parameters[index].optional)
            {
                ScriptCompiler_ScriptError(compileData, "Missing parameter %s.\r\nCompiled script not saved!", parameters[index].name);
                return false;
            }
            *reinterpret_cast<unsigned short*>(countDestination) = index;
            return true;
        }

        if (!lookForVariable && (word.refIndex || word.variableType))
        {
            ScriptCompiler_ScriptError(compileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!",
                          parameters[index].name);
            return false;
        }

        bool isNullReference = false;
        if (scriptParameterDefs[parameters[index].type].isReference &&
            (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(compileData, &word, false, false) || !word.refIndex))
        {
            if (!parameters[index].optional || (_stricmp(word.text, "0") && _stricmp(word.text, "nullptr")))
            {
                char safeText[0x200];
                CopySafeText(safeText, word.text);
                ScriptCompiler_ScriptError(compileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!", safeText,
                              parameters[index].name);
                return false;
            }
            isNullReference = true;
        }

        if (scriptParameterDefs[parameters[index].type].isReference)
        {
            if (!isNullReference)
            {
                switch (parameters[index].type)
                {
                case 3:
                    if (!word.variableID && (!word.form || !TESContainer_ContainerCanHoldType(word.form->GetFormType())))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 53:
                    if (!word.variableID &&
                        (!word.form || (!TESContainer_ContainerCanHoldType(word.form->GetFormType()) && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 56:
                    if (!word.variableID && (!word.form || (!word.form->IsObject() && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 4:
                case 6:
                case 24:
                case 26:
                    if (!word.variableID)
                    {
                        TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(word.form);
                        if (!reference)
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            ScriptCompiler_ScriptError(compileData,
                                          "Invalid object reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                          safeText, parameters[index].name);
                            return false;
                        }

                        switch (parameters[index].type)
                        {
                        case 26:
                            if (!TESObjectREFR_HasContainer(reference))
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                ScriptCompiler_ScriptError(
                                    compileData,
                                    "Invalid container reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                    safeText, parameters[index].name);
                                return false;
                            }
                            break;

                        case 24:
                            if (reference->objectReference != pMapMarker)
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                ScriptCompiler_ScriptError(compileData,
                                              "Invalid map marker '%s' for parameter %s.\r\nCompiled script not saved!",
                                              safeText, parameters[index].name);
                                return false;
                            }
                            break;

                        case 6:
                            if (!AsActor(reference))
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                ScriptCompiler_ScriptError(compileData,
                                              "Invalid actor '%s' for parameter %s.\r\nCompiled script not saved!",
                                              safeText, parameters[index].name);
                                return false;
                            }
                            break;
                        }
                    }
                    break;

                case 7:
                    if (!word.variableID &&
                        (!word.form || (!dynamic_cast<SpellItem*>(word.form) && !dynamic_cast<TESObjectBOOK*>(word.form))))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid spell item '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 9: {
                    TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(word.form);
                    if (!word.variableID && (!cell || !cell->IsInterior()))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid interior cell '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 50: {
                    BGSEncounterZone* zone = dynamic_cast<BGSEncounterZone*>(word.form);
                    if (!word.variableID && !zone)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid encounter zone '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 59: {
                    BGSKeyword* keyword = dynamic_cast<BGSKeyword*>(word.form);
                    if (!word.variableID && !keyword)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid keyword '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 60: {
                    BGSLocationRefType* refType = dynamic_cast<BGSLocationRefType*>(word.form);
                    if (!word.variableID && !refType)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid location ref type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 51: {
                    TESIdleForm* idle = dynamic_cast<TESIdleForm*>(word.form);
                    if (!word.variableID && !idle)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Idle form'%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 37: {
                    BGSListForm* list = dynamic_cast<BGSListForm*>(word.form);
                    if (!word.variableID && !list)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid form list '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 38: {
                    BGSMenuIcon* icon = dynamic_cast<BGSMenuIcon*>(word.form);
                    if (!word.variableID && !icon)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid menu icon '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 39: {
                    BGSPerk* perk = dynamic_cast<BGSPerk*>(word.form);
                    if (!word.variableID && !perk)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid perk '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 40: {
                    BGSNote* note = dynamic_cast<BGSNote*>(word.form);
                    if (!word.variableID && !note)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid note '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 27:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x4a && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid worldspace or formlist '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 11:
                    if (!word.variableID && (!word.form || !dynamic_cast<MagicItem*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid magic item '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 31:
                    if (!word.variableID && (!word.form || !dynamic_cast<EffectSetting*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid effect setting '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 12:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x84))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid sound '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 57:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x71))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid music type '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 13: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x4e))
                    {
                        ScriptCompiler_ScriptError(compileData, "Invalid topic '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 14: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x50))
                    {
                        ScriptCompiler_ScriptError(compileData, "Invalid info '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 15: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x11))
                    {
                        ScriptCompiler_ScriptError(compileData, "Invalid race '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 16: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0d))
                    {
                        ScriptCompiler_ScriptError(compileData, "Invalid class '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 17:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0e))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid faction '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 19:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0b))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid global '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 20:
                    if (!word.variableID && (!word.form || (word.form->GetFormType() != 0x2a &&
                                                            word.form->GetFormType() != 0x37 &&
                                                            word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid furniture object/list '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 21:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESObject*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 25:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESActorBase*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid actor base '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 29:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESPackage*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid package '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 30:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESCombatStyle*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid combat style '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 33:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x39))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid weather '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 42:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x5d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Imagespace Modifier '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 43:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x5c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Imagespace '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 34:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x2d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid NPC '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 35:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x2d && word.form->GetFormType() != 0x0e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid owner '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 36:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x58))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Effect Shader '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 52:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x6c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 61:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x6b))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid location '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 62:
                case 78:
                    if (!word.variableID)
                    {
                        if (!word.form)
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            ScriptCompiler_ScriptError(compileData, "Invalid form '%s' for parameter %s.\r\nCompiled script not saved!",
                                          safeText, parameters[index].name);
                            return false;
                        }
                        if (word.form->IsReference())
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            ScriptCompiler_ScriptError(
                                compileData,
                                "Form '%s' for parameter %s is a reference, which is not allowed\r\nCompiled script not saved!",
                                safeText, parameters[index].name);
                            return false;
                        }
                    }
                    break;

                case 79:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x3d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData, "Invalid Region '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 84:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Damage Type '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 55:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid EquipSlot '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 67:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7e))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid BGSScene '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 69:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7f))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid BGSAssociationType '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 49:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x65 && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid VoiceType/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 75:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x3c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid BGSReferenceEffect '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 77:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x86))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid sound category type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 80:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x06))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid BGSAction '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 5:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x62))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid ActorValue '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 86:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x04 && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        ScriptCompiler_ScriptError(compileData,
                                      "Invalid Keyword/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                default:
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                                  "Param type '%d' (referenced object) unimplemented in ScriptCompiler::StandardCompile.",
                                  parameters[index].type);
                    return false;
                }
            }

            char* output = line->output;
            output[line->outputLength] = 'r';
            line->outputLength++;
            *reinterpret_cast<unsigned short*>(&output[line->outputLength]) = static_cast<unsigned short>(word.refIndex);
            line->outputLength += 2;
        }
        else
        {
            switch (parameters[index].type)
            {
            case 0:
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(length);
                line->outputLength += 2;
                memcpy(&line->output[line->outputLength], word.text, length);
                line->outputLength += length;
                break;

            case 1:
            case 2:
            case 23:
            case 85: {
                char* output = line->output;
                if (word.refIndex)
                {
                    if (word.variableType == 'G')
                    {
                        output[line->outputLength] = 'G';
                        line->outputLength++;
                    }
                    else
                    {
                        output[line->outputLength] = 'r';
                        line->outputLength++;
                    }
                    *reinterpret_cast<unsigned short*>(&output[line->outputLength]) =
                        static_cast<unsigned short>(word.refIndex);
                    line->outputLength += 2;
                }

                if (word.variableType != 'G')
                {
                    if (word.variableID > 0)
                    {
                        output[line->outputLength] = word.variableType;
                        line->outputLength++;
                        *reinterpret_cast<unsigned short*>(&output[line->outputLength]) =
                            static_cast<unsigned short>(word.variableID);
                        line->outputLength += 2;
                    }
                    else if (parameters[index].type == 1 || parameters[index].type == 23 || parameters[index].type == 85)
                    {
                        if (!TESScript_IsAnInteger(word.text))
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            ScriptCompiler_ScriptError(compileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                          parameters[index].name);
                            return false;
                        }
                        output[line->outputLength] = 'n';
                        line->outputLength++;
                        *reinterpret_cast<int*>(&output[line->outputLength]) = atol(word.text);
                        line->outputLength += 4;
                    }
                    else
                    {
                        if (!TESScript_IsAFloat(word.text))
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            ScriptCompiler_ScriptError(compileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                          parameters[index].name);
                            return false;
                        }
                        output[line->outputLength] = 'z';
                        line->outputLength++;
                        *reinterpret_cast<float*>(&output[line->outputLength]) = static_cast<float>(atof(word.text));
                        line->outputLength += 4;
                    }
                }
            }
            break;

            case 54: {
                short alignment;
                for (alignment = 0; alignment < 5; ++alignment)
                {
                    if (!_stricmp(TESActorBaseData_pAlignmentNames[alignment], word.text))
                        break;
                }
                if (alignment == 5)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData, "Invalid alignment '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = alignment;
                line->outputLength += 2;
            }
            break;

            case 58: {
                short stage;
                for (stage = 0; stage < 7; ++stage)
                {
                    if (!_stricmp(pCriticalStageNames[stage], word.text))
                        break;
                }
                if (stage == 7)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid CriticalStage '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                  parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = stage;
                line->outputLength += 2;
            }
            break;

            case 68: {
                int source = 4;
                for (unsigned int i = 0; i < 4 && source == 4; ++i)
                {
                    if (!_stricmp(word.text, MagicSystem_GetCastingSourceName(i)))
                        source = i;
                }
                if (source >= 4)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid Casting Source '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(source);
                line->outputLength += 2;
            }
            break;

            case 70: {
                int state = 3;
                for (unsigned int i = 0; i < 3 && state == 3; ++i)
                {
                    if (!_stricmp(word.text, MagicSystem_GetWardStateName(i)))
                        state = i;
                }
                if (state >= 3)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData, "Invalid Ward State '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(state);
                line->outputLength += 2;
            }
            break;

            case 87: {
                BSFixedString entryName;
                BSFixedString_ctor_char(&entryName, word.text);
                int entryType = BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(&entryName);
                if (!entryType)
                {
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid Furniture Entry Type '%s' for parameter %s.\r\nCompiled script not saved!",
                                  word.text, parameters[index].name);
                    BSFixedString_dtor(&entryName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(entryType);
                line->outputLength += 2;
                BSFixedString_dtor(&entryName);
            }
            break;

            case 66: {
                short rank;
                for (rank = 0; rank < 9; ++rank)
                {
                    if (!_stricmp(BGSRelationship_pRelationshipText[rank], word.text))
                        break;
                }
                if (rank == 9)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid Relationship Rank '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = rank;
                line->outputLength += 2;
            }
            break;

            case 63: {
                TESQuest* quest = compileData->script ? compileData->script->GetOwnerQuest() : nullptr;
                if (!quest)
                {
                    ScriptCompiler_ScriptError(compileData, "No owner quest on script for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                BSFixedString aliasName;
                BGSBaseAlias* alias = TESQuest_GetAlias_BSFixedString(quest, BSFixedString_ctor_char(&aliasName, word.text));
                BSFixedString_dtor(&aliasName);
                if (!alias)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid Alias '%s' for parameter %s in owner quest '%s'.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, quest->GetFormEditorID());
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(alias->aliasID);
                line->outputLength += 2;
            }
            break;

            case 41: {
                BSFixedString statName;
                BSFixedString_ctor_char(&statName, word.text);
                uint32_t stat = 0;
                if (!MiscStatManager_GetValue(&statName, &stat))
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData, "Invalid misc stat '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    BSFixedString_dtor(&statName);
                    return false;
                }
                uint32_t statHash = 0;
                BSCRC32_GenerateCRC_char_ForceCaseMode(&statHash, BSFixedString_QString(&statName), 0, 0);
                *reinterpret_cast<uint32_t*>(&line->output[line->outputLength]) = statHash;
                line->outputLength += 4;
                BSFixedString_dtor(&statName);
            }
            break;

            case 28: {
                if (!TESScript_IsAnInteger(word.text))
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, 6);
                    return false;
                }
                int crimeType = atol(word.text);
                if (crimeType < 0 || crimeType > 6)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, 6);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(crimeType);
                line->outputLength += 2;
            }
            break;

            case 8: {
                char axis = static_cast<char>(toupper(word.text[0]));
                if (axis != 'X' && axis != 'Y' && axis != 'Z')
                {
                    ScriptCompiler_ScriptError(compileData, "Axis (X,Y,Z) required for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                line->output[line->outputLength] = axis;
                line->outputLength++;
            }
            break;

            case 18: {
                int sex = 2;
                if (!_stricmp(word.text, sexName[0]))
                    sex = 0;
                else if (!_stricmp(word.text, sexName[1]))
                    sex = 1;
                if (sex == 2)
                {
                    ScriptCompiler_ScriptError(compileData,
                                  "Sex (Male, Female) required for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(sex);
                line->outputLength += 2;
            }
            break;

            case 10: {
                int group = 255;
                for (int i = 0; i < 3; ++i)
                {
                    if (!_stricmp(word.text, animGroupInfo[i]))
                    {
                        group = i;
                        break;
                    }
                }
                if (group == 255)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData,
                                  "Animation group \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(group);
                line->outputLength += 2;
            }
            break;

            case 32: {
                FindObjectTypeHelper helper;
                helper.vtable = FindObjectTypeHelper_vftable;
                helper.typeName = word.text;
                helper.formType = 0x7e;
                IFormFactory_VisitObjectFactories(&helper);
                if (helper.formType == 0x7e)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(compileData, "Form Type \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    IFormFactory_IFactoryVisitor_dtor(&helper);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(helper.formType);
                line->outputLength += 2;
                IFormFactory_IFactoryVisitor_dtor(&helper);
            }
            break;

            case 81: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, word.text);
                MovementLargeDelta_ForEachPossibleFromState(&helper);
                if (!helper.found)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(
                        compileData,
                        "Movement Select Idle From State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        safeText, parameters[index].name);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.fromState);
                line->outputLength += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            case 82: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, word.text);
                MovementLargeDelta_ForEachPossibleToState(&helper);
                if (!helper.found)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    ScriptCompiler_ScriptError(
                        compileData,
                        "Movement Select Idle To State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        safeText, parameters[index].name);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.toState);
                line->outputLength += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            default:
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Param type '%d' unimplemented in ScriptCompiler::StandardCompile.",
                              parameters[index].type);
                return false;
            }
        }
    }

    if (line->lineOffset < line->lineLength)
    {
        ScriptCompiler_ScriptError(compileData, "Expected end of line.\r\nCompiled script not saved!");
        return false;
    }
    return true;
}
}   // namespace ns_ScriptCompiler_StandardCompile

// @f4 0x1404eae70
namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageBoxCompile_TESScriptCompiler(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	ScriptCompiler_MessageBoxCompile_bool(auiArg0, auiArg1, auiArg2, auiArg3, 1, 0);
}
}   // namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler

// @f4 0x1404eae90
namespace ns_ScriptCompiler_MessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageCompile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	ScriptCompiler_MessageBoxCompile_bool(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0);
}
}   // namespace ns_ScriptCompiler_MessageCompile

// @f4 0x1404eaeb0
namespace ns_ScriptCompiler_OldMessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_OldMessageCompile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	ScriptCompiler_MessageBoxCompile_bool(auiArg0, auiArg1, auiArg2, auiArg3, 0, 1);
}
}   // namespace ns_ScriptCompiler_OldMessageCompile

// @f4 0x1404eb6a0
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

unsigned char ScriptCompiler_IsValidVariableName(Object* apThis)
{
	Localm228 kLocalm228;
	if (apThis)
	{
	if (apThis->u0)
	{
	unsigned __int64 r0 = TESForm_GetFormByEditorID_char();
	if (!r0)
	{
	kLocalm228.u200 = (unsigned int)r0;
	kLocalm228.u208 = r0;
	kLocalm228.u204 = (unsigned char)r0;
	kLocalm228.u210 = r0;
	memset(&kLocalm228, 0, 0x200);
	strcpy_s((char*)&kLocalm228, 0x200, (const char*)apThis);
	unsigned char r3 = ScriptCompiler_GetFunction(&kLocalm228);
	return !(unsigned char)r3;
	}
	}
	}
	return 0;
}
}   // namespace ns_ScriptCompiler_IsValidVariableName

// @f4 0x1404eb730
namespace ns_ScriptCompiler_ScriptError {
class ScriptCompileData;
class BSString;

extern const char str_empty[];
extern const char str_SCRIPTS_Script_s_line_u_s[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* imp_vsprintf;

int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* result, const char* format, ...);
void ConsoleLog_PrintLine(void* consoleLog, const char* text);
void MemoryManager_UpdateInitState(void* pool, unsigned int* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSString
{
public:
    char* data;
    unsigned int length;
};

class ScriptCompileData
{
public:
    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSString cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    uint8_t header[20];
    uint8_t listVariables[16];
    uint8_t listRefObjects[16];
    void* pCurrentScript;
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
    char cErrorMessage[0x110];

    ((int (__cdecl*)(char*, const char*, ...))imp_vsprintf)(cErrorMessage, text, (va_list)((uint8_t*)&text + 8));

    BSString result;
    result.data = nullptr;
    result.length = 0;

    const char* scriptName = apCompileData->cScriptName.data;
    const char* name = scriptName ? scriptName : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&result, str_SCRIPTS_Script_s_line_u_s, name, apCompileData->uiLastLineNumber, cErrorMessage);

    if (apCompileData->eCompilerIndex == 1)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, cErrorMessage);

    char* data = result.data;
    if (data) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
    }
}
}   // namespace ns_ScriptCompiler_ScriptError

// @f4 0x1404eb800
namespace ns_ScriptCompiler_GetFunctionDef {
struct RecordDescriptor;

extern RecordDescriptor scriptConsole[];
extern RecordDescriptor scriptFunctions_2[];

RecordDescriptor* ScriptCompiler_GetFunctionDef(int32_t recordId)
{
    if (recordId >= 0x100 && recordId <= 0x308)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptConsole) + static_cast<int64_t>(recordId - 0x100) * 0x50);
    if (recordId >= 0x1000 && recordId <= 0x1331)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptFunctions_2) + static_cast<int64_t>(recordId - 0x1000) * 0x50);
    return 0;
}
}   // namespace ns_ScriptCompiler_GetFunctionDef

// @f4 0x1404eb860
namespace ns_ScriptCompiler_Compile {
struct ListItem {
    int32_t id;
    char pad_04[0x40c];
    int32_t kind;
};

struct ListNode {
    ListItem* item;
    ListNode* next;
};

struct SourceInfo {
    char pad_00[0x2c];
    int32_t field_2c;
    uint8_t field_30;
    uint8_t field_31;
    uint8_t field_32;
};

struct TargetInfo {
    void* head;
    char pad_08[0x18];
    int32_t field_20;
    uint8_t field_24;
    char pad_25[3];
    int32_t field_28;
    char pad_2c[0xc];
    int32_t field_38;
    char pad_3c[8];
    int32_t field_44;
    int32_t field_48;
    uint8_t field_4c;
    uint8_t field_4d;
    char pad_4e[0x2a];
    ListNode list;
};

struct Context;

extern char str_You_need_to_start_scripts_with_scriptnam;
uint32_t ScriptCompiler_GetNextExpression(Context* context, TargetInfo* target);
bool ScriptCompiler_VerifyBlocks(Context* context, TargetInfo* target);
void ScriptCompiler_ScriptError(TargetInfo* target, const void* text);
bool ScriptCompiler_CompileLine(Context* context, SourceInfo* source, TargetInfo* target, ListItem* item);
bool ScriptCompileData_VerifyReferencedObjectList(TargetInfo* target);
void Script_Init(SourceInfo* source, TargetInfo* target);

bool ScriptCompiler_Compile(Context* context, SourceInfo* source, TargetInfo* target)
{
    if (!source || !target)
        return false;
    source->field_32 = 0;
    target->field_4c = source->field_30;
    target->field_4d = source->field_31;
    target->field_48 = source->field_2c;
    if (target->head) {
        while (ScriptCompiler_GetNextExpression(context, target) != 0xffff) {
        }
        if (target->field_20 > 0)
            return false;
        target->field_28 = 0;
        if (!target->field_24) {
            ListNode* node = &target->list;
            if (!node || (!node->next && !node->item)) {
                ScriptCompiler_ScriptError(target, &str_You_need_to_start_scripts_with_scriptnam);
                return false;
            }
            int32_t kind = node->item->kind;
            if (kind == 0xffff)
                return false;
            if (kind != 0x1d) {
                ScriptCompiler_ScriptError(target, &str_You_need_to_start_scripts_with_scriptnam);
                return false;
            }
            if (!ScriptCompiler_VerifyBlocks(context, target))
                return false;
        }
    }
    ListNode* node = &target->list;
    if (node) {
        do {
            if (!node->next && !node->item)
                break;
            ListItem* item = node->item;
            target->field_28 = item->id;
            if (!ScriptCompiler_CompileLine(context, source, target, item))
                return false;
            node = node->next;
        } while (node);
    }
    target->field_44 = target->field_38;
    if (!ScriptCompileData_VerifyReferencedObjectList(target))
        return false;
    Script_Init(source, target);
    source->field_32 = 1;
    return true;
}
}   // namespace ns_ScriptCompiler_Compile

// @f4 0x1404ec590
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace ns_ScriptCompiler_GetNextExpression {
#define BSSIMPLELIST_SPECIAL_MEMBERS

extern const char str_Syntax_Error_s_Could_not_parse_this_line[]; // format for the line-read error
extern const char str_Script_command_s_is_a_console_only_comma[]; // format for the console-only command error
extern const char str_Script_command_s_not_found[]; // format for the command-not-found error
extern const char str_Syntax_Error_Missing_script_name[]; // format for the missing script name error
extern const char str_Syntax_Error_No_condition_specified_for[]; // format for the empty script name error

class TESForm;
class Script;
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;

enum SCRIPT_OUTPUT {}; // src: PC_PDB_2019 0x1404ec590
enum SCRIPT_ERROR {};
enum COMPILER_NAME {};

class DynamicMemoryManagementPol {};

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
    int wordResult = GetNextWord(apCompileData, &currentWord, pLine, line->uiOffset, true, true);
    if (wordResult == 0)
    {
        char cleanedLine[512];
        CleanLineText(cleanedLine, line->pLine);
        ScriptError(apCompileData, str_Syntax_Error_s_Could_not_parse_this_line, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->uiRefObjectIndex = currentWord.uiRefObjectIndex;
    bool bIsFunctionCode = currentWord.cVariableType == 0x58; // tested again for the not-found branch below
    if (bIsFunctionCode && (uint32_t)currentWord.eFunctionCode - 0x100 <= 0x208 && apCompileData->eCompilerIndex != 1)
    {
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, str_Script_command_s_is_a_console_only_comma, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }
    if (!bIsFunctionCode)
    {
        ++apCompileData->uiLastLineNumber;
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, str_Script_command_s_not_found, cleanedLine);
        apCompileData->eLastError = (SCRIPT_ERROR)0xd;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->sExpression = currentWord.eFunctionCode;
    line->uiSize -= line->uiOffset;
    memmove_s(pLine, 0x200, line->pLine + line->uiOffset, line->uiSize + 1);
    apCompileData->uiLastLineNumber = line->uiLineNumber;

    if (line->sExpression == 0x1d)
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
            ScriptError(apCompileData, str_Syntax_Error_Missing_script_name);
            apCompileData->eLastError = (SCRIPT_ERROR)1;
            delete line;
            return (SCRIPT_OUTPUT)0xffff;
        }
    }

    if ((line->sExpression == 0x16 || line->sExpression == 0x18) && pLine[0] == 0)
    {
        ScriptError(apCompileData, str_Syntax_Error_No_condition_specified_for);
        apCompileData->eLastError = (SCRIPT_ERROR)6;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    AppendLine(&apCompileData->listLines, line);
    return line->sExpression;
}
}   // namespace ns_ScriptCompiler_GetNextExpression
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")

// @f4 0x1404eca70
namespace ns_ScriptCompiler_GetNextLine {
struct SCRIPT_LINE {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;
};
class ScriptCompileData {
public:
    const char* input;
    unsigned inputOffset;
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
    const char* pInput = apCompileData->input + apCompileData->inputOffset;
    int iLength = 0;
    bool bEmpty = true;
    for (;;) {
        char c = pInput[iLength++];

        switch (c) {
        case '\0':
        case '\n':
            break;
        case ';':
            while (c != '\0' && c != '\n')
                c = pInput[iLength++];
        case '\r':
            if (c != '\0' && pInput[iLength] == '\n')
                ++iLength;
            break;
        default:
            if (pScriptLine->size + 1 >= 512) {
                ScriptError(apCompileData, "Max script line length (%d characters) exceeded.", 512);
                pScriptLine->scriptError = 16;
                return 0;
            }
            if (isalnum((unsigned char)c) || c == '"')
                bEmpty = false;
            else if (bEmpty)
                continue;
            pScriptLine->line[pScriptLine->size++] = c;
            continue;
        }
        if (!bEmpty) {
            while (pScriptLine->size && (pScriptLine->line[pScriptLine->size - 1] == ' ' || pScriptLine->line[pScriptLine->size - 1] == '\t'))
                pScriptLine->line[--pScriptLine->size] = '\0';
            if (pScriptLine->size) {
                pScriptLine->line[pScriptLine->size] = '\0';
                return iLength;
            }
        } else if (c == '\0')
            return 0;
        ++pScriptLine->lineNumber;
        pScriptLine->size = 0;
        memset(pScriptLine->line, 0, sizeof(pScriptLine->line));
    }
}
}   // namespace ns_ScriptCompiler_GetNextLine

// @f4 0x1404ecc00
namespace ns_ScriptCompiler_VerifyBlocks {
// The error text for a line that sits outside every begin/end block.
extern const char str_All_script_commands_must_be_inside_a_beg[];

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
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t errorLine;  // src: reasoned name
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    BSSimpleList<ScriptLine*> lines;  // src: reasoned name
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
bool ScriptCompiler::VerifyBlocks(ScriptCompileData* data)
{
    bool inBlock = false;
    for (BSSimpleList<ScriptLine*>* node = &data->lines; node && (node->m_pkNext || node->m_item); node = node->m_pkNext) {
        ScriptLine* line = node->m_item;
        switch (line->statement) {
        case 0x10:
            if (inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, "Nested begin/end blocks are not allowed.");
                return false;
            }
            inBlock = true;
            break;
        case 0x11:
            if (!inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, "End without matching Begin.");
                return false;
            }
            inBlock = false;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x1D:
        case 0x1F:
            break;
        default:
            if (!inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, str_All_script_commands_must_be_inside_a_beg);
                return false;
            }
            break;
        }
    }
    return true;
}
}   // namespace ns_ScriptCompiler_VerifyBlocks

// @f4 0x1404ecd20
namespace ns_ScriptCompiler_CountBlockLines {
struct ScriptLine
{
    uint32_t number;
    uint8_t parsedText[0x40c];
    int32_t opcode;
};

struct ScriptLineNode
{
    ScriptLine* line;
    ScriptLineNode* next;
};

struct ScriptCompiler
{
    uint8_t compilerState[0x78];
    ScriptLineNode lines;
};

struct ScriptBlock;

void ScriptCompiler_ScriptError(ScriptCompiler* compiler, const char* message, ...);

int32_t ScriptCompiler_CountBlockLines(ScriptBlock* block, ScriptCompiler* compiler, const uint32_t& beginLine)
{
    int32_t statementCount = 0;
    int32_t foundEnd = 0;
    for (ScriptLineNode* node = &compiler->lines;
         node && (node->next || node->line); node = node->next)
    {
        if (foundEnd)
            return statementCount;

        ScriptLine* line = node->line;
        if (line->number > beginLine)
        {
            switch (line->opcode)
            {
            case 0x10:
                ScriptCompiler_ScriptError(compiler, "Nested begin/end blocks are not allowed.");
                return -1;
            case 0x11:
                foundEnd = 1;
                break;
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(compiler, "Begin without matching end starting on line %u.", beginLine);
                return -1;
            default:
                ++statementCount;
                break;
            }
        }
    }
    if (foundEnd)
        return statementCount;

    ScriptCompiler_ScriptError(compiler, "Mismatched begin/end block starting on line %u.", beginLine);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountBlockLines

// @f4 0x1404ecdf0
namespace ns_ScriptCompiler_CountIfLines {
// One compiled script line: its number, then its first token's type at +0x410.
struct ScriptLine {
    uint32_t lineNumber;
    uint8_t pad04[0x40c];
    int32_t token;
};

// A node of the singly linked list of script lines.
struct ScriptLineNode {
    ScriptLine* item;
    ScriptLineNode* next;
};

// The script compiler; its list of lines is at +0x78.
struct ScriptCompiler {
    uint8_t pad00[0x78];
    ScriptLineNode lines;
};

extern const char str_Mismatched_if_else_endif_block_starting[];

void ScriptCompiler_ScriptError(ScriptCompiler* compiler, const char* format, ...);

// Counts the lines after the given one up to the else/elseif/endif that closes its block, skipping nested
// if blocks (at most 10 deep) and lines of types 0x12-0x14. Reports an error and returns -1 when the block
// is never closed, nests too deep or meets a mismatched if/else/endif.
int ScriptCompiler_CountIfLines(void* unused, ScriptCompiler* compiler, const uint32_t* line)
{
    int count = 0;
    int depth = 0;
    int found = 0;
    for (ScriptLineNode* node = &compiler->lines; node && (node->next || node->item) && !found; node = node->next) {
        ScriptLine* current = node->item;
        if (current->lineNumber > *line) {
            switch (current->token) {
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0x16:
                ++depth;
                ++count;
                if (depth >= 10) {
                    ScriptCompiler_ScriptError(compiler, "Max nesting of %d exceeded.", 10);
                    return -1;
                }
                break;
            case 0x17:
            case 0x18:
                if (depth == 0)
                    found = 1;
                else
                    ++count;
                break;
            case 0x19:
                if (depth == 0) {
                    found = 1;
                } else {
                    --depth;
                    ++count;
                }
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(compiler, "Mismatched if/else/endif.");
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (found)
        return count;
    ScriptCompiler_ScriptError(compiler, str_Mismatched_if_else_endif_block_starting, *line);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountIfLines

// @f4 0x1404ecf00
namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions {
struct ScriptCompiler;
struct ScriptParameter;
struct ScriptCompileData {
    const char* input;
    unsigned inputOffset;
    int compilerIndex;
    struct { char* data; unsigned short length, capacity; } scriptName;
    int lastError;
    bool partial;
    unsigned lastLine;
    char* output;
    unsigned outputOffset;
    unsigned variables, references, dataSize, lastID;
    bool questScript;
};

struct ScriptLine {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;

    ScriptLine() : lineNumber(0), size(0), offset(0), outputSize(0), scriptError(0) {
        memset(line, 0, sizeof(line));
        memset(output, 0, sizeof(output));
    }
};

typedef bool (*CompileFunction)(unsigned short, const ScriptParameter*, ScriptLine*, ScriptCompileData*);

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

struct ScriptToken {
    char text[512];
    unsigned reference;
    char kind;
    int opcode;
    unsigned variable;
    void* form;

    ScriptToken() {
        reference = 0;
        opcode = 0;
        kind = 0;
        variable = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }
};

extern ScriptFunction scriptConsole[], scriptFunctions_2[];
extern int ScriptCompiler_GetNextWord(ScriptCompileData*, ScriptToken*, const char*, unsigned*, bool, bool);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, ScriptToken*, bool, bool);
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

unsigned ScriptCompiler_ReplaceVariablesAndFunctions(ScriptCompiler*, ScriptCompileData* data, const ScriptLine* line,
                       const char* input, char* output) {
    size_t length = strlen(input);
    unsigned written = 0;
    for (unsigned offset = 0; offset < length; ++offset) {
        if (isalpha(static_cast<unsigned char>(input[offset])) || input[offset] == '"') {
            ScriptToken token;
            if (!ScriptCompiler_GetNextWord(data, &token, input, &offset, true, true))
                return 0;
            if (token.reference) {
                if (token.kind == 'G')
                    output[written++] = token.kind;
                else
                    output[written++] = 'r';
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.reference);
                written += 2;
            }
            if (token.variable > 0) {
                output[written++] = token.kind;
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.variable);
                written += 2;
            } else if (token.kind == 'X') {
                output[written++] = token.kind;
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.opcode);
                written += 2;
                ScriptFunction* function = 0;
                if (token.opcode >= 0x100 && token.opcode < 0x309)
                    function = &scriptConsole[token.opcode - 0x100];
                else if (token.opcode >= 0x1000 && token.opcode < 0x1332)
                    function = &scriptFunctions_2[token.opcode - 0x1000];
                if (!function) {
                    ScriptCompiler_ScriptError(data, "Syntax Error.  Undefined function '%s'.", DiagnosticName(token.text).text);
                    return 0;
                }
                if (function->referenceFunction && data->questScript && !token.reference) {
                    ScriptCompiler_ScriptError(data, "Reference function '%s' requires explicit reference in quest script.", DiagnosticName(token.text).text);
                    return 0;
                }
                if (function->parameters) {
                    const ScriptParameter* parameters = function->parameters;
                    CompileFunction compile = function->compile;
                    unsigned short paramCount = function->paramCount;
                    ScriptLine arguments;
                    strcpy_s(arguments.line, sizeof(arguments.line), input + offset);
                    arguments.outputSize = 0;
                    arguments.lineNumber = line->lineNumber;
                    if (!compile(paramCount, parameters, &arguments, data))
                        return 0;
                    unsigned size = arguments.outputSize;
                    *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(size);
                    written += 2;
                    memcpy(output + written, arguments.output, size);
                    written += size;
                    offset += arguments.offset;
                } else {
                    *reinterpret_cast<unsigned short*>(output + written) = 0;
                    written += 2;
                }
            } else if (token.kind != 'G') {
                if (token.reference || !ScriptCompileData_GetReferencedObject_SCRIPT_WORD(data, &token, false, false)) {
                    ScriptCompiler_ScriptError(data, "Syntax Error.  Unknown command '%s'.", DiagnosticName(token.text).text);
                    return 0;
                }
                output[written++] = 'Z';
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.reference);
                written += 2;
            }
        }
        if (offset < length)
            output[written++] = input[offset];
    }
    output[written + 1] = 0;
    return written;
}
}   // namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions

// @f4 0x1404ed390
namespace ns_ScriptCompiler_GetFunction {
extern "C" __declspec(dllimport) int _stricmp(const char *string1, const char *string2);

// A word of the script being compiled.
struct SCRIPT_WORD
{
    char pText[0x200];              // 0x000, NUL-terminated word text
    unsigned int uiRefObjectIndex;  // 0x200
    char cVariableType;             // 0x204
    int eFunctionCode;              // 0x208, the SCRIPT_OUTPUT of the function
    unsigned int uiVariableID;      // 0x20C
    void *pForm;                    // 0x210
};

// One entry of a script-function table: the long and the short name of the function,
// its output code and the callbacks that run it.
struct SCRIPT_FUNCTION
{
    const char *pFunctionName;      // 0x00, long name
    const char *pShortName;         // 0x08, short name
    int eOutput;                    // 0x10
    const char *pHelpString;        // 0x18
    bool bReferenceFunction;        // 0x20
    unsigned __int16 sParamCount;   // 0x22
    void *pParameters;              // 0x28
    void *pExecuteFunction;         // 0x30
    void *pCompileFunction;         // 0x38
    void *pConditionFunction;       // 0x40
    bool bEditorFilter;             // 0x48
    bool bInvalidatesCellList;      // 0x49
};

// flow[], scriptFunctions[] and scriptConsole[] are contiguous tables of entries:
// each DAT_...d0 names a table, the DAT_...d8 symbols name the short-name cells the
// loops walk.
extern SCRIPT_FUNCTION flow_2[];
extern SCRIPT_FUNCTION scriptFunctions_2[];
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

    pName = &flow_2[0].pShortName;
    do
    {
        if (_stricmp(pName[-1], apWord->pText) == 0 || _stricmp(pName[0], apWord->pText) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = flow_2[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)scriptFunctions_0_pShortName);

    i = 0;
    pName = &scriptFunctions_2[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = scriptFunctions_2[i].eOutput;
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

// @f4 0x1404ed510
namespace ns_ScriptCompiler_GetNextWord {
class TESForm;
class TESFile;
class TBO_InstanceData;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
enum ENUM_FORM_ID : unsigned char;
enum CHUNK_ID : unsigned;
template<class K, class V> class BSTHashMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* a_copy);
    virtual void CopyComponent(BaseFormComponent* a_copy, TESForm* a_owner);
};
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* a_file);
    virtual bool LoadPartial(TESFile* a_file);
    virtual bool LoadEdit(TESFile* a_file);
    virtual TESForm* CreateDuplicateForm(bool a_createEditorID, BSTHashMap<TESForm*, TESForm*>* a_copyMap);
    virtual bool AddChange(uint32_t a_changeFlags);
    virtual void RemoveChange(uint32_t a_changeFlags);
    virtual bool FindInFileFast(TESFile* a_file);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* a_saveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* a_saveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* a_dest, uint32_t a_size) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* a_data) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool a_val);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool a_deleted);
    virtual void SetAltered(bool a_altered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* a_file);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile* a_file);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual uint32_t GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& a_subTag) const;
    virtual void Copy(TESForm* a_copy);
    virtual bool BelongsInGroup(FORM* a_groupFORM, bool a_allowParentGroups, bool a_currentOnly);
    virtual void CreateGroupData(FORM* a_outGroupFORM, FORM_GROUP* a_parentGroup);
    virtual uint32_t GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
};
class TESQuest : public TESForm {};

struct ScriptToken {
    char text[512];
    unsigned referenceIndex;
    char kind;

    // Replace percent signs before including a token in an error message.
    void diagnosticText(char (&buffer)[512]) const {
        char* dst = buffer;
        const char* src = text;
        while (*src && static_cast<unsigned>(src - text) < sizeof(buffer) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompileData;
struct ScriptReference {
    char editorID[0x10];
    TESForm* form;
};
extern bool ScriptCompileData_GetVariable(ScriptCompileData*, ScriptToken*);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, ScriptToken*, bool, bool);
extern ScriptReference* ScriptCompileData_GetReferencedObject_uint(ScriptCompileData*, unsigned);
extern bool ScriptCompiler_GetFunction(ScriptToken*);
extern void ScriptCompiler_ScriptError(ScriptCompileData*, const char*, ...);
extern const char str_Syntax_Error_Mismatched_quotes[], str_Syntax_Error_Reference_not_allowed_in_th[], str_Syntax_Error_Invalid_reference_syntax[], str_Unknown_object_s[];
extern const char str_Unknown_variable_or_function_s[], str_Syntax_error_Invalid_reference_s_only_qu[], str_Syntax_error_Functions_may_not_be_called[];

int ScriptCompiler_GetNextWord(ScriptCompileData* context, ScriptToken* token, char* input,
                  unsigned& offset, bool allowReference, bool allowBase) {
    while (input[offset] == ' ' || input[offset] == '\t' || input[offset] == ',')
        ++offset;
    int length = 0;
    if (input[offset] == '"') {
        int quotes = 0;
        for (int i = static_cast<int>(offset); input[i]; ++i)
            if (input[i] == '"')
                ++quotes;
        if (quotes < 2 || (quotes & 1)) {
            ScriptCompiler_ScriptError(context, str_Syntax_Error_Mismatched_quotes);
            return 0;
        }
        char* open = strchr(input + offset, '"');
        *open = ' ';
        char* close = strchr(input + offset, '"');
        *close = 0;
        strcpy_s(token->text, sizeof(token->text), open + 1);
        length = static_cast<int>(strlen(token->text));
        *open = '"';
        *close = '"';
        offset += length + 2;
        // A dot after a quoted name starts a qualified reference.
        if (input[offset] == '.') {
            if (!allowReference) {
                ScriptCompiler_ScriptError(context, str_Syntax_Error_Reference_not_allowed_in_th);
                return 0;
            }
            if (token->referenceIndex > 0) {
                ScriptCompiler_ScriptError(context, str_Syntax_Error_Invalid_reference_syntax);
                return 0;
            }
            ++offset;
            if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(context, token, false, allowBase)) {
                char display[512];
                token->diagnosticText(display);
                ScriptCompiler_ScriptError(context, str_Unknown_object_s, display);
                return 0;
            }
            return ScriptCompiler_GetNextWord(context, token, input, offset, true, allowBase);
        }
        token->text[length] = 0;
    }

    if (length == 0) {
        while (isalnum(static_cast<unsigned char>(input[offset])) ||
               input[offset] == '-' || input[offset] == '.' || input[offset] == '_') {
            token->text[length++] = input[offset++];
            if (token->text[length - 1] == '.') {
                if (isalpha(static_cast<unsigned char>(token->text[0]))) {
                    if (!allowReference) {
                        ScriptCompiler_ScriptError(context, str_Syntax_Error_Reference_not_allowed_in_th);
                        return 0;
                    }
                    if (token->referenceIndex != 0) {
                        ScriptCompiler_ScriptError(context, str_Syntax_Error_Invalid_reference_syntax);
                        return 0;
                    }
                    token->text[length - 1] = 0;
                    if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(context, token, false, allowBase)) {
                        char display[512];
                        token->diagnosticText(display);
                        ScriptCompiler_ScriptError(context, str_Unknown_object_s, display);
                        return 0;
                    }
                    return ScriptCompiler_GetNextWord(context, token, input, offset, true, allowBase);
                }
                if (isdigit(static_cast<unsigned char>(token->text[0])) && allowReference &&
                    token->referenceIndex == 0 && !isdigit(static_cast<unsigned char>(input[offset]))) {
                    token->text[length - 1] = 0;
                    if (ScriptCompileData_GetReferencedObject_SCRIPT_WORD(context, token, false, allowBase))
                        return ScriptCompiler_GetNextWord(context, token, input, offset, true, allowBase);
                    token->text[length - 1] = '.';
                }
            }
            token->text[length] = 0;
        }
    }

    if (allowReference) {
        if (token->referenceIndex > 0) {
            if (!ScriptCompileData_GetVariable(context, token) && !ScriptCompiler_GetFunction(token)) {
                char display[512];
                token->diagnosticText(display);
                ScriptCompiler_ScriptError(context, str_Unknown_variable_or_function_s, display);
                return 0;
            }
            ScriptReference* ref = ScriptCompileData_GetReferencedObject_uint(context, token->referenceIndex);
            TESObjectREFR* object = dynamic_cast<TESObjectREFR*>(ref->form);
            TESQuest* quest = dynamic_cast<TESQuest*>(ref->form);
            if (!object && !quest && !allowBase) {
                if (ref->form)
                    ScriptCompiler_ScriptError(context, str_Syntax_error_Invalid_reference_s_only_qu, ref->form->GetFormEditorID());
                return 0;
            }
            if (quest && token->kind == 'X') {
                ScriptCompiler_ScriptError(context, str_Syntax_error_Functions_may_not_be_called);
                return 0;
            }
        }
        if (token->kind == 0 && !ScriptCompileData_GetVariable(context, token))
            ScriptCompiler_GetFunction(token);
    }
    return length;
}
}   // namespace ns_ScriptCompiler_GetNextWord

// @f4 0x1404ed9b0
namespace ns_ScriptCompiler_SkipWhiteSpace {
// src: parser caller and the tab, space and comma delimiters.
void SkipArgumentSeparators(const char* text, uint32_t& position)
{
    for (;;) {
        switch (text[position]) {
        case '\t':
        case ' ':
        case ',':
            ++position;
            break;
        default:
            return;
        }
    }
}
}   // namespace ns_ScriptCompiler_SkipWhiteSpace

// @f4 0x1404ed9f0
namespace ns_ScriptCompiler_CheckQuotes {
// src: reasoned balanced-quote check
bool CheckQuotes(const char* base, int offset) {
    int quotes = 0;
    const char* p = base + (long long)offset;
    if (*(base + offset) == quotes) goto fail;
loop:
    if (*p == '"') ++quotes;
    ++p;
    if (*p != 0) goto loop;
    if (quotes < 2) goto fail;
    if ((quotes & 1) != 0) goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_ScriptCompiler_CheckQuotes

// @f4 0x1404eda30
namespace ns_ScriptCompiler_CheckParentheses {
// Returns true when the parentheses from pos to the end of the
// null-terminated string form a balanced sequence.
bool AreParenthesesBalanced(const char* str, int pos) // src: reasoned (balances '(' and ')' from an index to end of string; parser helper near script argument parsing)
{
    int balance = 0;
    for (int i = pos; str[i]; ++i)
    {
        switch (str[i])
        {
        case '(':
            ++balance;
            break;
        case ')':
            --balance;
            break;
        }
    }
    if (balance == 0) return true;
    return false;
}
}   // namespace ns_ScriptCompiler_CheckParentheses

// @f4 0x1404eda80
namespace ns_TESScriptCompiler_lambda_0da86e2f_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESScriptCompiler_lambda_0da86e2f_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESScriptCompiler_lambda_0da86e2f_operator_call

// @f4 0x1404edab0
namespace ns_TESScriptCompiler_lambda_0da86e2f_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESScriptCompiler_lambda_0da86e2f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESScriptCompiler_lambda_0da86e2f_helper_func_cdecl

// @f4 0x1404edb50
namespace ns_axtoi {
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
	n = 0;
	while (n < count) {
		intValue = intValue | (digit[n] << (m << 2));
		m--;
		n++;
	}
	return intValue;
}
}   // namespace ns_axtoi

// @f4 0x1404edc00
namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_70a65a26_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call

// @f4 0x1404edc80
namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_c54b83fc_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call

// @f4 0x1404edd00
namespace ns_TESScriptCompiler_lambda_b2238477_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_b2238477_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_b2238477_operator_call

// @f4 0x1404edd90
namespace ns_TESScriptCompiler_lambda_cb9107cb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptCompiler_lambda_cb9107cb_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_cb9107cb_operator_call

// @f4 0x1404eddb0
namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl

// @f4 0x1404ede00
namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_9d1976e6_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call

// @f4 0x1404ede50
namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl

// @f4 0x1404edeb0
namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_8189c6e1_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call

// @f4 0x1404edf00
namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl

// @f4 0x1404ee030
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_579124e7 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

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
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_579124e7

// @f4 0x1404ee0b0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde

// @f4 0x1404ee200
namespace ns_SCRIPT_LINE_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t SCRIPT_LINE_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x204) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40c) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x418) = 0;
    memset_2((arg1 + 4), 0, 0x200);
    memset_2(arg1 + 0x20c, 0, 0x200);
    return arg1;
}
}   // namespace ns_SCRIPT_LINE_ctor

// @f4 0x1404ee250
namespace ns_SCRIPT_WORD_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t SCRIPT_WORD_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x200) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x208) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x204) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x210) = static_cast<uint64_t>(0);
    memset_2(arg1, 0, 0x200);
    return arg1;
}
}   // namespace ns_SCRIPT_WORD_ctor

// @f4 0x1404ee290
namespace ns_BSSimpleList_SCRIPT_LINE_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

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
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_dtor

// @f4 0x1404ee350
namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	char pad10[0x8];
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void MovementLargeDelta_GenerateIdleSelectionString_CurrentState(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_CurrentState(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	MovementLargeDelta_GenerateIdleSelectionString_CurrentState(apArg1, &kLocalm118, 0x104);
	unsigned int r1 = (unsigned int)_stricmp((const char*)&kLocalm118, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)r1;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u8 = apArg1->u0;
	unsigned int v1 = apArg1->u4;
	apThis->uc = v1;
	return 0;
	}
	return 1;
}
}   // namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState

// @f4 0x1404ee3d0
namespace ns_FindMovementIdleEnumHelper_operator_call_DesiredState {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void MovementLargeDelta_GenerateIdleSelectionString_DesiredState(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_DesiredState(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	MovementLargeDelta_GenerateIdleSelectionString_DesiredState(apArg1, &kLocalm118, 0x104);
	unsigned int r1 = (unsigned int)_stricmp((const char*)&kLocalm118, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)r1;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u10 = apArg1->u0;
	unsigned int v1 = apArg1->u4;
	apThis->u14 = v1;
	return 0;
	}
	return 1;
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
    void* vtbl;             // +0x00 (unused here; shape-compatible)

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
struct MovementIdleEnumHelper
{
    MovementIdleEnumHelper* FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags);
};

void MovementLargeDelta_IEnumVisitor_dtor(MovementIdleEnumHelper* helper);

// Deleting destructor: runs the base destructor and frees the object when asked to.
MovementIdleEnumHelper* MovementIdleEnumHelper::FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags)
{
    MovementLargeDelta_IEnumVisitor_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_FindMovementIdleEnumHelper_scalar_deleting_dtor

// @f4 0x1404ee510
namespace ns_FindObjectTypeHelper_scalar_deleting_dtor {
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
}   // namespace ns_FindObjectTypeHelper_scalar_deleting_dtor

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

// @f4 0x1404ee5d0
namespace ns_BSSimpleList_SCRIPT_LINE_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_SCRIPT_LINE_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_SCRIPT_LINE_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_AddTail

// @f4 0x1404ee6f0
namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty {
class StandInClass {
public:
    bool BSSimpleList_SCRIPT_LINE_IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::BSSimpleList_SCRIPT_LINE_IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty

// @f4 0x1404ee710
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_SCRIPT_LINE_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_SCRIPT_LINE_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_SCRIPT_LINE_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll

// @f4 0x1404ee7e0
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_SCRIPT_LINE_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_SCRIPT_LINE_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_SCRIPT_LINE_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead

// @f4 0x1404ee8d0
namespace ns_FindObjectTypeHelper_VisitFactory {
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FindObjectTypeHelper_VisitFactory(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(arg2)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value3), reinterpret_cast<const char*>(callResult1)));
    if (!(callResult2 != 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_30*>(arg2)->Invoke();
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(callResult3);
        return 0;
    }
    return 1;
}
}   // namespace ns_FindObjectTypeHelper_VisitFactory

// @f4 0x1429d17e0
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

// @f4 0x1429d1810
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptCompiler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptCompiler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptCompiler

// @f4 0x1429d1820
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler

// @f4 0x1429d1830
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler

// @f4 0x1429d1840
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x1429d1850
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x1429d1860
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler

// @f4 0x1429d1870
namespace ns_init_DEG_15_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float real_41700000;
extern float DEG_15_TESScriptCompiler;

void init_DEG_15_TESScriptCompiler()
{
	DEG_15_TESScriptCompiler = real_41700000 * DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_DEG_15_TESScriptCompiler

// @f4 0x1429d1890
namespace ns_init_DEG_1_TESScriptCompiler {
extern float DEG_TO_RAD_TESScriptCompiler;
extern float DEG_1_TESScriptCompiler;

void init_DEG_1_TESScriptCompiler()
{
    DEG_1_TESScriptCompiler = DEG_TO_RAD_TESScriptCompiler;
}
}   // namespace ns_init_DEG_1_TESScriptCompiler

// @f4 0x1429d18b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptCompiler {
extern unsigned char EmptyIdentifierSC_TESScriptCompiler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptCompiler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptCompiler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptCompiler

// @f4 0x1429d18c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptCompiler {
extern float fHk2BSScaleSC_TESScriptCompiler;
extern float fBS2HkScaleSC_TESScriptCompiler;

float init_bhkConvert_fBS2HkScaleSC_TESScriptCompiler()
{
    fBS2HkScaleSC_TESScriptCompiler = 1.0f / fHk2BSScaleSC_TESScriptCompiler;
    return 1.0f / fHk2BSScaleSC_TESScriptCompiler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptCompiler

// @f4 0x1429d18e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler {
extern float DEG_15_TESScriptCompiler;
extern float fMaxAngleToConsiderForwardC_TESScriptCompiler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler()
{
    fMaxAngleToConsiderForwardC_TESScriptCompiler = DEG_15_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler

// @f4 0x1429d1900
namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleS_TESScriptCompiler()
{
    fSmallAngleS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler

// @f4 0x1429d1920
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleSpeedS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler()
{
    fSmallAngleSpeedS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler

// @f4 0x1429d1940
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptCompiler {
extern "C" float fBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESScriptCompiler;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESScriptCompiler()
{
    float v = fBS2HkScaleSC_TESScriptCompiler;
    vBS2HkScaleSC_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_1_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_2_TESScriptCompiler = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptCompiler

// @f4 0x1429d1970
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler {
extern "C" float fHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESScriptCompiler;

// src: reasoned name - copies the source float into the three component globals.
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
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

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
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler

// @f4 0x142b6c660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler

// @f4 0x142b6c670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x142b6c680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x142b6c690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler
