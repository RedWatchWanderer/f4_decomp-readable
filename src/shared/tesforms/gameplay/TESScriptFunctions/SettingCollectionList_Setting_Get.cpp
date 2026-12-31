#include "Setting.h"

// SettingCollectionList<Setting>::Get
// src: PC_PDB_2019 0x140516b70
template <class T>
bool SettingCollectionList<T>::Get(const char* apID, T*& arpGS)
{
    if (!apID)
        return false;

    for (BSSimpleList<T*>* pIter = &SettingsA; pIter != NULL; pIter = pIter->m_pkNext)
    {
        if (!pIter->m_pkNext && !pIter->m_item)
            break;

        T* pSetting = pIter->m_item;
        if (!_stricmp(pSetting->pKey, apID))
        {
            arpGS = pSetting;
            return true;
        }
    }

    return false;
}

template bool SettingCollectionList<Setting>::Get(const char* apID, Setting*& arpGS);
