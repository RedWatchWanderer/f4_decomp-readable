// CombatFlagsT: class template, a set of bits in an integer of type T (the original has it for char, short and int)
// src: PDB 1.10.155 type records; the inline bodies compile to the kept copies of CombatFlagsT<char>, whose addresses stand beside them
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}   // 0x1401ba410
    operator T() { return Flags; }   // 0x140864560
    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }   // 0x14086bfc0
    bool CheckAll(T aFlags) const { return (Flags & aFlags) == aFlags; }   // 0x1408aaf40
    T GetMasked(T aMask) const { return Flags & aMask; }   // 0x1408aafa0
    T GetValue(unsigned int auiOffset, T aMask) const { return Flags >> auiOffset & aMask; }   // 0x1408aafc0
    T QFlags() const { return Flags; }   // 0x140879500
    void Set(T aFlags, bool abSet)   // 0x14087d160
    {
        if (abSet)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetValue(unsigned int, T, T);   // 0x1408ab150
    void Clear() { Flags = 0; }   // 0x1408aaf70
    void SaveGame(BGSSaveGameBuffer *) const;   // 0x1408ab060
    void LoadGame(BGSLoadGameBuffer *);   // 0x1408aafe0

    T Flags;   // 0x0
};
