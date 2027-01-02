// CombatFlagsT.h: CombatFlagsT<T>, a set of flags kept in one number of type T (char, int or __int64).
// src: PC_PDB_2019 (the type records: member and methods)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

template<class T> class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) {}

    operator T() { return Flags; }
    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }
    bool CheckAll(T aFlags) const;
    T GetMasked(T aMask) const;
    T GetValue(unsigned int auiOffset, T aMask) const { return Flags >> auiOffset & aMask; }
    T QFlags() const;
    void Set(T aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetValue(unsigned int auiOffset, T aMask, T aValue);
    void Clear();
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    T Flags;
};
