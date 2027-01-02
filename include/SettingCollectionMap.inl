// SettingCollectionMap.inl: reading and writing all settings of a SettingCollectionMap (bsmain/Setting.h).
// Every source file that includes the original header has its own copy of the two lambda expressions; the lines
//     template bool SettingCollectionMap<Setting>::WriteSettings();
//     template bool SettingCollectionMap<Setting>::ReadSettings();
// in a source file ask for them; #define AUTOMEMCONTEXT_SPECIAL_MEMBERS before the first #include.
// src: PDB 1.10.155 (names, types and signatures); the bodies are equal to the game's copies of them (0x140026da0, 0x140024fa0)
#pragma once
#include "BSFixedString.h"
#include "BSTBTree.h"
#include "Setting.h"
#include "types/AutoMemContext.h"

template <class T> struct SettingCollectionMap<T>::Entry
{
    const BSFixedString& QKey() const { return K; }
    T* QValue() const { return pV; }

    BSFixedString K;
    T* pV;
};

template <class T> bool SettingCollectionMap<T>::WriteSettings()
{
    typedef BSTBTree<BSFixedString, T*, Entry, BSTObjectArenaHeapAlloc, 128, 0> SettingMap;

    bool bres = this->pHandle != nullptr;
    if (bres)
    {
        reinterpret_cast<const SettingMap&>(this->Settings).ForEach([&bres, this](const BSFixedString&, T* apSetting) -> BSContainer::ForEachResult
        {
            if (apSetting)
                bres &= this->WriteSetting(*apSetting);
            return BSContainer::Continue;
        });
    }
    return bres;
}

template <class T> bool SettingCollectionMap<T>::ReadSettings()
{
    typedef BSTBTree<BSFixedString, T*, Entry, BSTObjectArenaHeapAlloc, 128, 0> SettingMap;

    AutoMemContext context(MC_GAME_SETTINGS);
    bool bres = this->pHandle != nullptr;
    if (bres)
    {
        reinterpret_cast<const SettingMap&>(this->Settings).ForEach([&bres, this](const BSFixedString&, T* apSetting) -> BSContainer::ForEachResult
        {
            if (apSetting)
                bres &= this->ReadSetting(*apSetting);
            return BSContainer::Continue;
        });
    }
    return bres;
}
