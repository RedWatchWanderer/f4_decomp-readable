// Functions of shared/tesforms/character/TESIdleForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "types/IDLE_ANIM_ROOT.h"
#include "types/TESIdleManager.h"
#include "types/TESConditionItem.h"

// @f4 0x1405a8de0  shared/tesforms/character/TESIdleForm.cpp:384
namespace ns_TESIdleForm_InitParents {
class NiFormArray;
class TESForm;
class TESIdleForm;
extern class NiFormArray * TESIdleManager_GetLooseIdleArray(TESIdleManager const *self, class TESForm * apForm);
extern class IDLE_ANIM_ROOT * TESIdleManager_AddIdleAnimRoot_TESIdleForm(TESIdleManager *self, class TESIdleForm * apForm);
extern void NiFormArray_InsertFormAt(NiFormArray *self, unsigned int aiIndex, class TESForm * apForm);
extern class NiFormArray * TESIdleForm_CreateChildArray(TESIdleForm *self);
extern unsigned int NiFormArray_GetIndexForForm(NiFormArray const *self, class TESForm * apForm);
extern void TESIdleForm_FixNextIdles(TESIdleForm *self, class NiFormArray * apArray);
extern class TESForm * NiFormArray_GetFormAt(NiFormArray const *self, unsigned int aiIndex);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
class TESForm {
public:
    char formBase[16];
    unsigned iFormFlags;
    char formIDAndType[12];
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};
class NiFormArray {
public:
    char arrayStorage[20];
    unsigned m_uiSize;
};
struct IDLE_DATA {
    unsigned char cLoopMin, cLoopMax, cFlags;
};
class TESIdleForm : public TESForm {
public:
    TESConditionItem* Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    bool InitParents(bool abForcePrevOnNext);
};

// src: PC_PDB_2019 0x1405a8de0
bool TESIdleForm::InitParents(bool abForcePrevOnNext)
{
    MemoryContextScope context(0x62);
    bool success = true;
    TESIdleForm* parent = pParentIdle;
    TESIdleForm* previous = pPrevIdle;
    if (data.cFlags & 1) {
        NiFormArray* parray = TESIdleManager_GetLooseIdleArray(BSTSingletonSDMBase_pinstanceS_TESIdleManager, this);
        if (!parray) {
            TESIdleManager_AddIdleAnimRoot_TESIdleForm(BSTSingletonSDMBase_pinstanceS_TESIdleManager, this);
            parray = TESIdleManager_GetLooseIdleArray(BSTSingletonSDMBase_pinstanceS_TESIdleManager, this);
        }
        if (parray)
            NiFormArray_InsertFormAt(parray, parray->m_uiSize, this);
        else
            success = false;
        return success;
    }
    unsigned index = 0;
    if (parent) {
        NiFormArray* parray = TESIdleForm_CreateChildArray(parent);
        if (parray) {
            if (previous) {
                unsigned previousIndex = NiFormArray_GetIndexForForm(parray, previous);
                if (previousIndex != unsigned(-1))
                    ++previousIndex;
                index = previousIndex;
            }
            if (index == unsigned(-1) || IsDeleted())
                index = parray->m_uiSize + 1;
            NiFormArray_InsertFormAt(parray, index, this);
            TESIdleForm_FixNextIdles(this, parray);
            if (abForcePrevOnNext) {
                TESIdleForm* pnextidle = static_cast<TESIdleForm*>(NiFormArray_GetFormAt(parray, index + 1));
                if (pnextidle)
                    pnextidle->pPrevIdle = this;
            }
        }
    }
    return true;
}
}   // namespace ns_TESIdleForm_InitParents

// @f4 0x142b6e390
namespace ns_atexit_sIdleFactory {
// Destroys the global ConcreteFormFactory<TESIdleForm, 81>: clears the factory slot of form type 81 (0x51), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESIdleForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESIdleForm (form type 81).
extern ConcreteFormFactory<TESIdleForm, 81> sIdleFactory;

// Destroys the global factory at shutdown.
void atexit_sIdleFactory()
{
    sIdleFactory.ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sIdleFactory
