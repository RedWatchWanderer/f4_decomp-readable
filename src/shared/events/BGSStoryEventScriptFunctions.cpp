// Functions of shared/events/BGSStoryEventScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"
#include "types/BGSStoryEvent.h"

// @f4 0x1407ee320  shared/events/BGSStoryEventScriptFunctions.cpp:31
extern void* pEventDataFunctionNames[];

void* BGSStoryEventScriptFunctions_QFunctionName(int32_t aeFunction)
{
    return pEventDataFunctionNames[aeFunction];
}

// @f4 0x1407ee340  shared/events/BGSStoryEventScriptFunctions.cpp:42
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword*,unsigned) const=0; };  // original: bool HasKeyword(const BGSKeyword *, const TBO_InstanceData *) const
class BGSKeywordForm { public: virtual ~BGSKeywordForm(); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); };
extern TESForm* BGSStoryEvent_QBaseForm(const BGSStoryEvent*,unsigned);
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> { public: unsigned GetEventMemberIndex(unsigned,unsigned) const; };
class BGSStoryEventScriptFunctions { public: enum FUNCTION { GET_IS_ID, IS_IN_LIST, GET_VALUE, HAS_KEYWORD, FUNCTION_COUNT }; static unsigned GetEventData(const BGSStoryEvent*, FUNCTION, unsigned, void*); };
// src: PC_PDB_2019 0x1407ee340
unsigned BGSStoryEventScriptFunctions::GetEventData(const BGSStoryEvent* apEvent,FUNCTION aeFunction,unsigned auiMemberID,void* apData) {
    if (!apEvent || aeFunction>=FUNCTION_COUNT) return 0;
    unsigned eventIndex=apEvent->uiIndex;
    unsigned uiresult=0;
    unsigned uimemberIndex=BGSStoryEventManager::QInstance().GetEventMemberIndex(eventIndex,auiMemberID);
    if (uimemberIndex!=~0u) {
        switch (aeFunction) {
        case GET_IS_ID: if (BGSStoryEvent_QBaseForm(apEvent,uimemberIndex)==apData) uiresult=1; break;
        case IS_IN_LIST: {
            TESForm* pform=BGSStoryEvent_QBaseForm(apEvent,uimemberIndex);
            if (apData && static_cast<BGSListForm*>(apData)->GetItemIndex(pform)>=0) uiresult=1;
            break;
        }
        case GET_VALUE: uiresult=apEvent->QValue(uimemberIndex); break;
        case HAS_KEYWORD: {
            BGSKeywordForm* pkeywordForm=BGSKeywordForm::GetFormAsKeywordForm(BGSStoryEvent_QBaseForm(apEvent,uimemberIndex));
            if (pkeywordForm && pkeywordForm->Keywords()->HasKeyword(static_cast<BGSKeyword*>(apData),0)) uiresult=1;
            break;
        }
        }
    }
    return uiresult;
}
