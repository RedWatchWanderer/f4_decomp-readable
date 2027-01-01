// CombatObjectT.h: CombatObjectT<Object, Manager, SaveBuffer, LoadBuffer>, the part of a combat object that saves and loads
// objects and pointers to them; the base of CombatObject and CombatSharedObject.
// src: PC_PDB_2019 (the type records: base and methods)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "combat/CombatObjectBase.h"

template<class Object, class Manager, class SaveBuffer, class LoadBuffer> class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer) = 0;
    static void Save(SaveBuffer* apSaveGameBuffer, Object* apObject);
    static Object* Load(LoadBuffer* apLoadGameBuffer);
    template<class T> static void Load(LoadBuffer* apLoadGameBuffer, NiPointer<T>& arspObject)
    {
        arspObject = static_cast<T*>(Load(apLoadGameBuffer));
    }
    static void SkipLoad(LoadBuffer* apLoadGameBuffer);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, Object* apObject);
    static Object* LoadPointer(LoadBuffer* apLoadGameBuffer);
};
