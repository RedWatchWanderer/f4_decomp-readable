#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);

struct MemoryContextScope
{
    uint32_t saved;
    MemoryContextScope(uint32_t ctx)
    {
        saved = etMemContextS;
        etMemContextS = ctx;
    }
    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }
};

void SettingCollectionList<Setting>::Add(Setting* apSetting)
{
    MemoryContextScope scope(0x63);

    BSSimpleList<Setting*>* list = &SettingsA;
    BSSimpleList<Setting*>* pIter = (list->m_pkNext != 0 || list->m_item != 0) ? &SettingsA : 0;
    while (pIter != 0)
    {
        const char* k1 = (&pIter->m_item)[0]->pKey;
        const char* k2 = (&apSetting->pKey)[0];
        if (_stricmp(k1, k2) == 0)
            return;
        pIter = pIter->m_pkNext;
    }

    if (apSetting != 0)
    {
        if (list->m_item != 0)
        {
            void* memory = MemoryManager::Instance().Allocate(0x10, 0, false);
            BSSimpleList<Setting*>* newNode;
            if (memory != 0)
            {
                newNode = (BSSimpleList<Setting*>*)memory;
                newNode->m_item = list->m_item;
                newNode->m_pkNext = 0;
            }
            else
            {
                newNode = 0;
            }
            newNode->m_pkNext = list->m_pkNext;
            list->m_pkNext = newNode;
        }
        list->m_item = apSetting;
    }
}
