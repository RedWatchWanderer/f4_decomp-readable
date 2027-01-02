// CombatViewController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatObject.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class NiPoint3;

class CombatViewController : public CombatObject
{
public:
    enum FLAGS
    {
        ACTIVE = 1,
        DISABLED,
    };

    enum PRIORITY
    {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };

    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatViewController(CombatController *, PRIORITY);
    CombatViewController();
    virtual ~CombatViewController();
    bool CheckShouldUpdate() const;
    virtual void Update();
    void SetView(const NiPoint3 &);
    void ClearView();
    const NiPoint3 &QViewLocation() const;
    PRIORITY QPriority() const;
    bool QActive() const;
    void Enable();
    void Disable();
    bool QEnabled() const;
    void SetCombatController(CombatController *);
    virtual void ClearCombatController();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPoint3 ViewLocation;   // 0x10
    CombatController *pCombatController;   // 0x20
    PRIORITY ePriority;   // 0x28
    CombatFlagsT<int> Flags;   // 0x2c
};   // 0x30
