// Functions of game/interface/menus/TutorialMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142acf3d0  game/interface/menus/TutorialMenu.cpp:30
extern unsigned char TutorialMenu_TutorialsShownA[];
extern unsigned char TutorialMenu_TutorialsShownA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TutorialMenu_TutorialsShownA();

void init_TutorialMenu_TutorialsShownA()
{
    BSTArrayHeapAllocator_ctor(TutorialMenu_TutorialsShownA);
    BSTArrayBase_ctor(TutorialMenu_TutorialsShownA_iSize);
    atexit_atonexit(atexit_TutorialMenu_TutorialsShownA);
}

// @f4 0x142acf400  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TutorialMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TutorialMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TutorialMenu, 0);
}

// @f4 0x142acf470  game/interface/menus/TutorialMenu.cpp:26
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu();

void init_g_TutorialMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TutorialMenu", (void*)&TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu, 0);
}

// @f4 0x142bf56a0
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bf5720
namespace ns_atexit_TutorialMenu_TutorialsShownA {
struct ArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};

extern ArrayStorage TutorialMenu_TutorialsShownA;
extern uint32_t TutorialMenu_TutorialsShownA_iSize;

void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_DestructItems(ArrayStorage* storage, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void atexit_TutorialMenu_TutorialsShownA()
{
    if (TutorialMenu_TutorialsShownA.pBuffer)
    {
        BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_DestructItems(&TutorialMenu_TutorialsShownA, 0, TutorialMenu_TutorialsShownA_iSize);
        BSTArrayHeapAllocator_Deallocate(&TutorialMenu_TutorialsShownA);
        TutorialMenu_TutorialsShownA_iSize = 0;
    }
    BSTArrayBase_dtor(&TutorialMenu_TutorialsShownA_iSize);
    return BSTArrayHeapAllocator_dtor(&TutorialMenu_TutorialsShownA);
}
}   // namespace ns_atexit_TutorialMenu_TutorialsShownA
