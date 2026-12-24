// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x140410140
namespace ns_TESObjectREFR_IsCrimeToActivate {
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESBoundObject : public TESForm {};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

struct REFR_LOCK
{
    uint8_t pad0[0x8];
    TESBoundObject* key; // +0x08
    uint8_t flags;       // +0x10
};

class ExtraDataList
{
public:
    bool GetOwnedNoCrime() const;
};

class TESObjectCELL
{
public:
    uint8_t pad0[0x40];
    uint8_t m_flags40; // +0x40
    TESForm* GetOwner() const;
    bool GetPublicState();
    bool IsActorCellOwner(class TESObjectREFR* apActor);
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct OBJ_REFR
{
    TESBoundObject* objectReference; // +0x00 (at TESObjectREFR+0xE0)
    uint8_t pad08[0x18];
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual void v8e();
    virtual void v8f();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v9a();
    virtual void v9b();
    virtual void v9c();
    virtual void v9d();
    virtual void v9e();
    virtual void v9f();
    virtual void va0();
    virtual void va1();
    virtual void va2();
    virtual void va3();
    virtual void va4();
    virtual void va5();
    virtual void va6();
    virtual void va7();
    virtual void va8();
    virtual void va9();
    virtual void vaa();
    virtual void vab();
    virtual void vac();
    virtual void vad();
    virtual void vae();
    virtual void vaf();
    virtual void vb0();
    virtual void vb1();
    virtual void vb2();
    virtual void vb3();
    virtual void vb4();
    virtual void vb5();
    virtual void vb6();
    virtual void vb7();
    virtual void vb8();
    virtual void vb9();
    virtual void vba();
    virtual void vbb();
    virtual void vbc();
    virtual void vbd();
    virtual void vbe();
    virtual void vbf();
    virtual bool vf600(uint32_t aUnk); // +0x600

    uint8_t pad20[0xc0];
    OBJ_REFR data;              // +0xe0
    ExtraDataList* spExtraList; // +0x100

    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor* apActor, bool ab1, bool ab2) const;
    DoorTeleportData* GetTeleport() const;
    bool GetHasOwner() const;

    // src: PC_PDB_2019 0x140410140
    bool IsCrimeToActivate();
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& arOutType) const;
    bool IsSneaking() const;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
};

class TESObjectDOOR
{
public:
    static bool CanActorIgnoreLock(TESObjectREFR* apRef, Actor* apActor, bool ab1, bool ab2);
};

extern "C" PlayerCharacter* pPlayer_2;

__forceinline TESObjectREFR* AsType41(TESObjectREFR* p)
{
    return (p->formType == 0x41) ? p : 0;
}

// src: PC_PDB_2019 0x140410140
bool TESObjectREFR::IsCrimeToActivate()
{
    bool bRes = false;
    REFR_LOCK* pLock = GetLock();
    Actor* pCommandActor = pPlayer_2->GetActorDoingPlayerCommand();

    if (!spExtraList->GetOwnedNoCrime() && !AsType41(this))
    {
        uint8_t baseType = data.objectReference->formType;
        if (baseType == 0x20)
        {
            PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
            if (IsAnOwner(pPlayer_2, true, false) || (pCommandActor && IsAnOwner(pCommandActor, true, false)))
            {
                DoorTeleportData* pTeleport = GetTeleport();
                if (pTeleport)
                {
                    TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                    bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState() && !pCell->IsActorCellOwner(pPlayer_2) &&
                        (!pLock || !pLock->key || !pPlayer_2->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem));
                }
                else
                {
                    bRes = false;
                }
            }
            else
            {
                if (TESObjectDOOR::CanActorIgnoreLock(this, pPlayer_2, false, false))
                    return false;

                if (pLock && (pLock->flags & 1))
                {
                    if (!pLock->key || !pPlayer_2->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem))
                        bRes = true;
                }
                else
                {
                    DoorTeleportData* pTeleport = GetTeleport();
                    if (pTeleport)
                    {
                        TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                        bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState();
                    }
                }
            }
        }
        else if (baseType == 0x2a)
        {
            bRes = static_cast<TESFurniture*>(data.objectReference)->CanSleepOn() && !IsAnOwner(pPlayer_2, true, false);
        }
        else if (baseType == 0x37)
        {
            bRes = GetHasOwner() && !IsAnOwner(pPlayer_2, true, false);
        }
        else if (baseType == 0x2d && pPlayer_2->IsSneaking() && !vf600(0) &&
            !IsAnOwner(pPlayer_2, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
        else if (!IsAnOwner(pPlayer_2, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
    }

    return bRes;
}
}   // namespace ns_TESObjectREFR_IsCrimeToActivate
