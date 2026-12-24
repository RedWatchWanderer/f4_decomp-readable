// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404e4170
namespace ns_Script_GetValue {
// src: PC_PDB_2019
class DynamicMemoryManagementPol;

// src: PC_PDB_2019
template <class CharT, int InlineCapacity, class AllocatorPolicy>
struct BSStringT
{
    CharT* pString;
    unsigned short usCapacity;
    unsigned short usSize;
};

// src: PC_PDB_2019
struct SCRIPT_REFERENCED_OBJECT
{
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;
    TESForm* pForm;
    unsigned int uiVariableID;
};

// src: PC_PDB_2019
enum SCRIPT_OUTPUT : int;

// src: RTTI, with fields named for the global variable form
class TESGlobal : public TESForm
{
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> sFormula;
    float fValue;
};

// src: PC_PDB_2019
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int auiIndex, ScriptLocals* apScriptLocals); // src: PC_PDB_2019 0x1404e36a0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledData,
                                unsigned int& auiDataOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                ...); // src: PC_PDB_2019 0x1404e37d0
    static bool GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                         ScriptLocals* apScriptLocals, bool abEndian);
};

// src: PC_PDB_2019
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* pFunctionName;
    const char* pShortName;
    SCRIPT_OUTPUT eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    unsigned short sParamCount;
    const SCRIPT_PARAMETER* pParameters;
    Execute pExecuteFunction;
};

// src: PC_PDB_2019
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeOutput); // src: PC_PDB_2019 0x1404eb800
};

// src: PC_PDB_2019 ScriptLocals::GetVariable
float ScriptLocals_GetVariable(const ScriptLocals* apScriptLocals, unsigned int auiVariableID, const Script* apScript);

// src: PC_PDB_2019 0x1404e4170
bool Script::GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                      ScriptLocals* apScriptLocals, bool abEndian)
{
    if (!apScriptLocals)
        return false;

    SCRIPT_REFERENCED_OBJECT* pReferencedObject = nullptr;
    if (abEndian)
    {
        const unsigned char scriptFlags = static_cast<unsigned char>(apScript->iFormFlags >> 3);
        abEndian = (scriptFlags & 1) ? false : abEndian;
    }

    // Q14: Keep the floating-point literal's operand offset separate from the script cursor.
    char valueType = apCompiledData[auiDataOffset];
    const size_t operandOffset = auiDataOffset + 1;
    ++auiDataOffset;
    switch (valueType)
    {
    default:
        if (valueType == 'z')
        {
            memcpy(&adValue, apCompiledData + operandOffset, sizeof(adValue));
            auiDataOffset += sizeof(adValue);
            return true;
        }
        if (valueType != 'X')
            goto readVariable;
        break;

    case 'n':
        adValue = static_cast<float>(*reinterpret_cast<const int*>(apCompiledData + auiDataOffset));
        auiDataOffset += sizeof(int);
        return true;

    case 'G':
    case 'Z':
    case 'r':
    {
        const short refIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += sizeof(refIndex);
        pReferencedObject = apScript->GetReferencedObject(refIndex, apScriptLocals);

        // Q14: Keep the resolved-reference branch as a single block.
        if (pReferencedObject)
        {
            TESForm* pForm = pReferencedObject->pForm;
            if (!pForm && !abEndian)
            {
                if (!pReferencedObject->uiVariableID)
                    return false;
                adValue = 0.0f;
                return true;
            }

            if (valueType == 'G')
            {
                if (pForm)
                    adValue = static_cast<TESGlobal*>(pForm)->fValue;
                return true;
            }

            if (valueType == 'Z')
            {
                if (pForm)
                    memcpy(&adValue, &pForm->iFormID, sizeof(adValue));
                return true;
            }

            valueType = apCompiledData[auiDataOffset++];
            if (valueType != 'X')
                goto readVariable;
        }
        else
        {
            return false;
        }
        break;
    }
    }

    {
        const short opcode = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += 2 * sizeof(short);
        SCRIPT_FUNCTION* pFunction = ScriptCompiler::GetFunctionDef(static_cast<SCRIPT_OUTPUT>(opcode));
        if (!pFunction)
            return false;

        if (pReferencedObject && pReferencedObject->pForm)
        {
            TESForm* pForm = pReferencedObject->pForm;
            const unsigned int formType = pForm->cFormType;
            // src: reasoned bounds for reference form types
            const unsigned int firstReferenceForm = 0x40;
            const unsigned int lastReferenceForm = 0x49;
            apRefObject = formType >= firstReferenceForm && formType <= lastReferenceForm
                ? static_cast<TESObjectREFR*>(pForm)
                : nullptr;
        }

        const SCRIPT_PARAMETER* pParameters = pFunction->pParameters;
        if (abEndian)
        {
            if (pParameters)
                ParseParameters(pParameters, apCompiledData, auiDataOffset, apRefObject,
                                apContainer, apScript, apScriptLocals);
            return false;
        }

        if ((!pFunction->bReferenceFunction || apRefObject) && pFunction->pExecuteFunction &&
            pFunction->pExecuteFunction(pParameters, apCompiledData, apRefObject, apContainer,
                                        apScript, apScriptLocals, adValue, auiDataOffset))
            return true;
        return false;
    }

readVariable:
    const short variableIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
    auiDataOffset += sizeof(variableIndex);
    switch (valueType)
    {
    case 'f':
    case 'l':
    case 's':
        adValue = ScriptLocals_GetVariable(apScriptLocals, variableIndex, apScript);
        return true;
    default:
        return false;
    }
}
}   // namespace ns_Script_GetValue

// @f4 0x1404e4400
namespace ns_Script_PutNumericIDInFloat {
// Script_PutNumericIDInFloat: copies the 32-bit value stored at src to the location dst points at.
void Script_PutNumericIDInFloat(uint32_t* src, uint32_t* dst) {
    *dst = *src;
}
}   // namespace ns_Script_PutNumericIDInFloat

// @f4 0x1404e4410
namespace ns_Script_GetNumericIDFromFloat {
// Script_GetNumericIDFromFloat: copy one 32-bit value from the source into the
// destination.
void Script_GetNumericIDFromFloat(int* dst, const int* src) {
  *dst = *src;
}
}   // namespace ns_Script_GetNumericIDFromFloat

// @f4 0x1404e4670
namespace ns_Script_AddPendingEnabledReference {
struct Script {
    static void AddPendingEnabledReference(TESObjectREFR* apRef);
};
struct CRITICAL_SECTION { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* list, void* fn, void* arg);   // RemoveAll
extern "C" bool Script_IsPendingEnabledReference(TESObjectREFR* ref);                                      // IsPendingEnabledReference
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int flags, bool clear);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool clear);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);

extern "C" CRITICAL_SECTION Script_ScriptRefListCrit;
extern "C" BSSimpleList<TESObjectREFR*> Script_ReferencesToDisable;
extern "C" BSSimpleList<TESObjectREFR*>* Script_ReferencesToDisable_m_pkNext;
extern "C" TESObjectREFR* Script_ReferencesToEnable;
extern "C" BSSimpleList<TESObjectREFR*>* Script_ReferencesToEnable_m_pkNext;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

void Script::AddPendingEnabledReference(TESObjectREFR* apRef)
{
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (apRef) {
        BSSimpleList<TESObjectREFR*>* node = &Script_ReferencesToDisable;
        BSSimpleList<TESObjectREFR*>* nextNode = Script_ReferencesToDisable_m_pkNext;
        if (nextNode || Script_ReferencesToDisable.m_item) {
            node = &Script_ReferencesToDisable;
            BSSimpleList<TESObjectREFR*>* previous = node;
            do {
                if (node->m_item == apRef)
                    break;
                previous = node;
                node = node->m_pkNext;
            } while (node);
            if (!node)
                goto afterRemove;
            if (node == &Script_ReferencesToDisable) {
                if (nextNode) {
                    Script_ReferencesToDisable_m_pkNext = nextNode->m_pkNext;
                    Script_ReferencesToDisable.m_item = nextNode->m_item;
                    nextNode->m_pkNext = 0;
                    BSSimpleList_TESObjectREFR_RemoveAll(nextNode, 0, 0);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, nextNode, false);
                }
                else
                    Script_ReferencesToDisable.m_item = 0;
            }
            else {
                previous->m_pkNext = node->m_pkNext;
                node->m_pkNext = 0;
                BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
        }

    afterRemove:
        if (!Script_IsPendingEnabledReference(apRef)) {
            if (Script_ReferencesToEnable) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                BSSimpleList<TESObjectREFR*>* fresh = static_cast<BSSimpleList<TESObjectREFR*>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false));
                if (fresh) {
                    fresh->m_item = Script_ReferencesToEnable;
                    fresh->m_pkNext = 0;
                }
                else
                    fresh = 0;
                fresh->m_pkNext = Script_ReferencesToEnable_m_pkNext;
                Script_ReferencesToEnable_m_pkNext = fresh;
            }
            Script_ReferencesToEnable = apRef;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
}
}   // namespace ns_Script_AddPendingEnabledReference

// @f4 0x1404e4820
namespace ns_Script_IsPendingEnabledReference {
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern Node Script_ReferencesToEnable;

bool Script_IsPendingEnabledReference(void* object)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (object != NULL)
    {
        Node* node = &Script_ReferencesToEnable;
        while (node != NULL)
        {
            if (node->value == object)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingEnabledReference

// @f4 0x1404e4890
namespace ns_Script_IsPendingDisabledReference {
struct RegistryObject;
struct CriticalSection;

extern CriticalSection Script_ScriptRefListCrit;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

struct RegistryLink
{
    RegistryObject* object;
    RegistryLink* next;
};

extern RegistryLink Script_ReferencesToDisable;

bool Script_IsPendingDisabledReference(RegistryObject* object)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (object) {
        RegistryLink* link = &Script_ReferencesToDisable;
        do {
            if (link->object == object) {
                found = true;
                break;
            }
            link = link->next;
        } while (link);
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingDisabledReference

// @f4 0x1404e4900
namespace ns_Script_IsPendingFadeDisabledReference {
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern Node Script_ReferencesToFadeDisable;

bool Script_IsPendingFadeDisabledReference(void* object)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (object != NULL)
    {
        Node* node = &Script_ReferencesToFadeDisable;
        while (node != NULL)
        {
            if (node->value == object)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingFadeDisabledReference

// @f4 0x1404e4970
namespace ns_Script_RemoveDelayedScriptActionReference {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection Script_ScriptRefListCrit;
extern int MemoryManager_Instance_uiinitFence;
struct GameHeap;
extern GameHeap MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(GameHeap *, int *);
extern void MemoryManager_Deallocate(GameHeap *, void *, bool);
struct ObjectList;
extern void BSSimpleList_TESObjectREFR_RemoveAll(ObjectList *, void *, void *);
struct ObjectList {
  void *object;
  ObjectList *next;
  ~ObjectList() { BSSimpleList_TESObjectREFR_RemoveAll(this, 0, 0); }
  void operator delete(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
  }
};
extern ObjectList Script_ReferencesToEnable, Script_ReferencesToDisable, Script_ReferencesToFadeDisable, Script_ReferencesToDelete;

void Script_RemoveDelayedScriptActionReference(void *object) {
  if (object) {
    EnterCriticalSection(&Script_ScriptRefListCrit);
    {
      ObjectList &head = Script_ReferencesToEnable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToDisable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToFadeDisable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToDelete;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
  }
}
}   // namespace ns_Script_RemoveDelayedScriptActionReference

// @f4 0x1404e4d40
namespace ns_Script_RunDelayedScriptActionsOnReferences {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection Script_ScriptRefListCrit;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);

struct SceneState;
struct SceneTable {
  void (*base[6])();
  SceneState *(*getRoot)(SceneState *);
};
struct SceneState {
  SceneTable *methods;
  char objectState[0x100];
  unsigned flags;
  char fadeState[0x94];
  float fade;
  bool testFlag(unsigned bit) const {
    __int64 const &word = flags;
    return (word & (static_cast<size_t>(1) << bit)) != 0;
  }
};
struct TESObjectREFR;
struct ReferenceTable {
  void (*base[140])();
  SceneState *(*get3D)(TESObjectREFR *);
  void (*more[35])();
  void (*disable)(TESObjectREFR *);
};
struct TESObjectREFR {
  ReferenceTable *methods;
};
void TESObjectREFR_Enable(TESObjectREFR *, bool);
unsigned *TESObjectREFR_GetHandle(TESObjectREFR *, unsigned *);
void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const unsigned *);
extern bool BSFadeNode_bFadeEnabled;

typedef BSSimpleList<TESObjectREFR *> ReferenceList;
extern ReferenceList Script_ReferencesToEnable, Script_ReferencesToDisable, Script_ReferencesToFadeDisable, Script_ReferencesToDelete;
void BSSimpleList_TESObjectREFR_RemoveAll(ReferenceList *, void *, void *);

static inline void releaseNode(ReferenceList *node) {
  node->m_pkNext = 0;
  BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(node, false);
}
static inline void popFront(ReferenceList &head) {
  ReferenceList *second = head.m_pkNext;
  if (second) {
    head.m_pkNext = second->m_pkNext;
    head.m_item = second->m_item;
    releaseNode(second);
  } else {
    head.m_item = 0;
  }
}
static inline void removeReference(ReferenceList &head, TESObjectREFR *ref) {
  if (head.m_pkNext || head.m_item) {
    ReferenceList *node = &head;
    ReferenceList *previous = &head;
    do {
      if (node->m_item == ref) {
        if (node == &head) {
          ReferenceList *second = head.m_pkNext;
          if (second) {
            head.m_pkNext = second->m_pkNext;
            head.m_item = second->m_item;
            releaseNode(second);
          } else {
            head.m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          releaseNode(node);
        }
        break;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}
struct Script {
  static void RunDelayedScriptActionsOnReferences();
};
// src: PC_PDB_2019 0x1404e4d40
void Script::RunDelayedScriptActionsOnReferences() {
  EnterCriticalSection(&Script_ScriptRefListCrit);
  while (Script_ReferencesToEnable.m_pkNext || Script_ReferencesToEnable.m_item) {
    TESObjectREFR *ref = Script_ReferencesToEnable.m_item;
    popFront(Script_ReferencesToEnable);
    TESObjectREFR_Enable(ref, true);
  }
  while (Script_ReferencesToDisable.m_pkNext || Script_ReferencesToDisable.m_item) {
    TESObjectREFR *ref = Script_ReferencesToDisable.m_item;
    popFront(Script_ReferencesToDisable);
    ref->methods->disable(ref);
  }
  for (ReferenceList *node = &Script_ReferencesToFadeDisable; node;) {
    ReferenceList *next = node->m_pkNext;
    if (!next && !node->m_item)
      break;
    TESObjectREFR *ref = node->m_item;
    SceneState *scene = ref->methods->get3D(ref);
    if (!scene || !scene->testFlag(14) ||
        !(scene = scene->methods->getRoot(scene)) ||
        (!scene->testFlag(15) && BSFadeNode_bFadeEnabled && scene->fade <= 0.0f)) {
      ref->methods->disable(ref);
      removeReference(Script_ReferencesToFadeDisable, ref);
      next = node != &Script_ReferencesToFadeDisable ? next : &Script_ReferencesToFadeDisable;
    }
    node = next;
  }
  while (Script_ReferencesToDelete.m_pkNext || Script_ReferencesToDelete.m_item) {
    TESObjectREFR *ref = Script_ReferencesToDelete.m_item;
    popFront(Script_ReferencesToDelete);
    unsigned handle;
    DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TESObjectREFR_GetHandle(ref, &handle));
  }
  LeaveCriticalSection(&Script_ScriptRefListCrit);
}
}   // namespace ns_Script_RunDelayedScriptActionsOnReferences
