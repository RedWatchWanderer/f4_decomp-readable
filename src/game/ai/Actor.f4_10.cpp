// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140d81990
namespace ns_Actor_InitiateKeepAnEyeOnPackage {
class TESCustomPackageData;
class IPackageDataAIWorldLocationHandle;

enum PTYPE { PTYPE_KEEP_AN_EYE_ON = 0x12 };

class TESPackage {
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    TESCustomPackageData* GetCustomPackageData() const;

    void* vtbl;                 // +0x00
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iPackFlags;        // +0x20
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;             // +0x68
    uint64_t unk70;             // +0x70
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t unkc0;             // +0xc0
};

void TESPackage_SetOwnerQuest(TESPackage* apPackage, uint64_t aValue);

class TESCustomPackageData {
public:
    void BuildKeepAnEyeOnProcedureTree();
    void InitKeepAnEyeOnPackageData(class Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);
};

struct ActorPackage {
    BSSpinLock PackageLock;     // +0x00
    TESPackage* pPackage;       // +0x08
};

class Actor;
class TESObjectREFR;

class AIProcess {
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);

    void* pMiddleLow;           // +0x00
    void* pMiddleHigh;          // +0x08
    void* pHigh;                // +0x10
    ActorPackage CurrentPackage; // +0x18
};

class TESObjectREFR {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b();
    virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b(); virtual void v01c(); virtual void v01d();
    virtual void v01e(); virtual void v01f(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v02a(); virtual void v02b(); virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v03a(); virtual void v03b();
    virtual void v03c(); virtual void v03d(); virtual void v03e(); virtual void v03f(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v04a(); virtual void v04b(); virtual void v04c(); virtual void v04d();
    virtual void v04e(); virtual void v04f(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v05a(); virtual void v05b(); virtual void v05c(); virtual void v05d(); virtual void v05e(); virtual void v05f();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v06a(); virtual void v06b();
    virtual void v06c(); virtual void v06d(); virtual void v06e(); virtual void v06f(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v07a(); virtual void v07b(); virtual void v07c(); virtual void v07d();
    virtual void v07e(); virtual void v07f(); virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v08a(); virtual void v08b(); virtual void v08c(); virtual void v08d(); virtual void v08e(); virtual void v08f();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v09a(); virtual void v09b();
    virtual void v09c(); virtual void v09d(); virtual void v09e(); virtual void v09f(); virtual void v0a0(); virtual void v0a1();
    virtual void v0a2(); virtual void v0a3(); virtual void v0a4(); virtual void v0a5(); virtual void v0a6(); virtual void v0a7();
    virtual void v0a8(); virtual void v0a9(); virtual void v0aa(); virtual void v0ab(); virtual void v0ac(); virtual void v0ad();
    virtual void v0ae(); virtual void v0af(); virtual void v0b0(); virtual void v0b1(); virtual void v0b2(); virtual void v0b3();
    virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void v0b7(); virtual void v0b8(); virtual void v0b9();
    virtual void v0ba(); virtual void v0bb(); virtual void v0bc(); virtual void v0bd(); virtual void v0be(); virtual void v0bf();
    virtual void v0c0(); virtual void v0c1(); virtual void v0c2(); virtual void v0c3(); virtual void v0c4(); virtual void v0c5();
    virtual void v0c6(); virtual void v0c7(); virtual void v0c8(); virtual void v0c9(); virtual void v0ca(); virtual void v0cb();
    virtual void v0cc(); virtual void v0cd(); virtual void v0ce(); virtual void v0cf(); virtual void v0d0(); virtual void v0d1();
    virtual void v0d2(); virtual void v0d3(); virtual void v0d4(); virtual void v0d5(); virtual void v0d6(); virtual void v0d7();
    virtual void v0d8(); virtual void v0d9(); virtual void v0da(); virtual void v0db(); virtual void v0dc(); virtual void v0dd();
    virtual void v0de(); virtual void v0df(); virtual void v0e0(); virtual void v0e1(); virtual void v0e2(); virtual void v0e3();
    virtual void v0e4(); virtual void v0e5(); virtual void v0e6(); virtual void v0e7(); virtual void v0e8(); virtual void v0e9();
    virtual void v0ea(); virtual void v0eb(); virtual void v0ec(); virtual void v0ed(); virtual void v0ee(); virtual void v0ef();
    virtual void v0f0(); virtual void v0f1(); virtual void v0f2(); virtual void v0f3(); virtual void v0f4(); virtual void v0f5();
    virtual void v0f6(); virtual void v0f7(); virtual void v0f8(); virtual void v0f9();
};

class Actor : public TESObjectREFR {
public:
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);

    void InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);

    uint8_t unk08[0x2f8];
    AIProcess* pCurrentProcess; // +0x300
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) { uiPrevious = etMemContextS_2; etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140d81990
void Actor::InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                       const IPackageDataAIWorldLocationHandle* apUntilWithinLoc)
{
    MemoryContextScope Context(0x6d);

    AIProcess* pProcess = pCurrentProcess;
    TESPackage* pCurrent = pProcess ? pProcess->CurrentPackage.pPackage : 0;

    TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_KEEP_AN_EYE_ON);
    pPackage->SetPackType(PTYPE_KEEP_AN_EYE_ON);
    pPackage->iPackFlags |= 6;
    if (pCurrent) {
        pPackage->unk68 = pCurrent->unk68;
        if ((uint8_t)(pCurrent->iPackFlags >> 23) & 1)
            pPackage->iPackFlags |= 0x800000;
        else
            pPackage->iPackFlags &= ~0x800000u;
        TESPackage_SetOwnerQuest(pPackage, pCurrent->unk70);
    }
    pPackage->unkc0 = 0x30;
    pPackage->GetCustomPackageData()->BuildKeepAnEyeOnProcedureTree();
    pPackage->GetCustomPackageData()->InitKeepAnEyeOnPackageData(apActorToPursue, apWhileWithinLoc, apUntilWithinLoc);
    PutCreatedPackage(pPackage, true, true, false);
    if (pProcess)
        pProcess->SetActionHeadTrackTarget(this, apActorToPursue);

}
}   // namespace ns_Actor_InitiateKeepAnEyeOnPackage
