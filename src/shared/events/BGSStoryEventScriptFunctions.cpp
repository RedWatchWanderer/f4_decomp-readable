// Functions of shared/events/BGSStoryEventScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407ee320
namespace ns_BGSStoryEventScriptFunctions_QFunctionName {
extern void* pEventDataFunctionNames[];

void* BGSStoryEventScriptFunctions_QFunctionName(int32_t index)
{
    return pEventDataFunctionNames[index];
}
}   // namespace ns_BGSStoryEventScriptFunctions_QFunctionName

// @f4 0x1407ee340
namespace ns_BGSStoryEventScriptFunctions_GetEventData {
class TESForm;
class BGSKeyword;
class BGSListForm { public: int GetItemIndex(const TESForm*) const; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword*,unsigned) const=0; };
class BGSKeywordForm { public: virtual ~BGSKeywordForm(); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); };
class BGSStoryEvent { public: unsigned uiID, uiIndex; unsigned QValue(unsigned) const; };
extern TESForm* BGSStoryEvent_QBaseForm(const BGSStoryEvent*,unsigned);
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> { public: unsigned GetEventMemberIndex(unsigned,unsigned) const; };
class BGSStoryEventScriptFunctions { public: enum FUNCTION { IsID, IsInList, GetValue, HasKeyword, Count }; static unsigned GetEventData(const BGSStoryEvent*, FUNCTION, unsigned, void*); };
// src: PC_PDB_2019 0x1407ee340
unsigned BGSStoryEventScriptFunctions::GetEventData(const BGSStoryEvent* event,FUNCTION function,unsigned memberID,void* data) {
    if (!event || function>=Count) return 0;
    unsigned eventIndex=event->uiIndex;
    unsigned result=0;
    unsigned index=BGSStoryEventManager::QInstance().GetEventMemberIndex(eventIndex,memberID);
    if (index!=~0u) {
        switch (function) {
        case IsID: if (BGSStoryEvent_QBaseForm(event,index)==data) result=1; break;
        case IsInList: {
            TESForm* form=BGSStoryEvent_QBaseForm(event,index);
            if (data && static_cast<BGSListForm*>(data)->GetItemIndex(form)>=0) result=1;
            break;
        }
        case GetValue: result=event->QValue(index); break;
        case HasKeyword: {
            BGSKeywordForm* form=BGSKeywordForm::GetFormAsKeywordForm(BGSStoryEvent_QBaseForm(event,index));
            if (form && form->Keywords()->HasKeyword(static_cast<BGSKeyword*>(data),0)) result=1;
            break;
        }
        }
    }
    return result;
}
}   // namespace ns_BGSStoryEventScriptFunctions_GetEventData
