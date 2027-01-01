// Functions of shared/tesforms/character/BGSBodyPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSFixedString.h"
#include "fields/BGSBodyPart.h"
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/ModelReferenceEffect.h"
#include "types/BGSBodyPart.h"
#include "enums/BSVisit.h"
#include "types/BSGeometry.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "shared/BGSPreloadable.h"

// @f4 0x14055b7d0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBodyPart_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14055b7f0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSBodyPart_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSBodyPart_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x14055b830  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSBodyPart_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14055b840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBodyPart_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSBodyPart_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSBodyPart_lambda_3917b636_operator_call

// @f4 0x14055b890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSBodyPart_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_4b841932_operator_call

// @f4 0x14055b970  shared/tesforms/character/BGSBodyPart.cpp:74
namespace ns_PART_DATA_Initialize {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

class BGSExplosion;
class ActorValueInfo;
class BGSArtObject;

struct PART_DATA
{
    float fDamageMult;
    BGSDebris* pExplosionGenericDebris;
    BGSExplosion* pExplosion;
    float fExplosionGenericDebrisScale;
    BGSDebris* pDismemberGenericDebris;
    BGSExplosion* pDismemberExplosion;
    float fDismemberGenericDebrisScale;
    BGSDebris* pOnCrippleGenericDebris;
    BGSExplosion* pOnCrippleExplosion;
    float fOnCrippleGenericDebrisScale;
    NiPoint3 kGoreTranslate;
    NiPoint3 kGoreRotate;
    BGSImpactDataSet* pDismemberImpactDataSet;
    BGSImpactDataSet* pExplosionImpactDataSet;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    ActorValueInfo* pActorValue;
    BGSArtObject* pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags;
    unsigned char cType;
    unsigned char cHealthPercent;
    unsigned char cToHitChance;
    unsigned char cExplosionChance;
    unsigned char ucNonLethalDismembermentChance;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    unsigned char cOnCrippleDecalCount;
    unsigned char cExplosionDecalCount;
    unsigned char cGeometrySegmentIndex;

    void Initialize();
};

// src: PC_PDB_2019 0x14055b970
void PART_DATA::Initialize()
{
    fDamageMult = 1.0f;
    pExplosionGenericDebris = 0;
    pExplosion = 0;
    fExplosionGenericDebrisScale = 1.0f;
    pDismemberGenericDebris = 0;
    pDismemberExplosion = 0;
    fDismemberGenericDebrisScale = 1.0f;
    pOnCrippleGenericDebris = 0;
    pOnCrippleExplosion = 0;
    fOnCrippleGenericDebrisScale = 1.0f;
    kGoreTranslate = NiPoint3_ZERO;
    kGoreRotate = NiPoint3_ZERO;
    pDismemberImpactDataSet = 0;
    pExplosionImpactDataSet = 0;
    pOnCrippleImpactDataSet = 0;
    fExplosionSpecialDebrisScale = 1.0f;
    cFlags = 0;
    cType = 0xff;
    cHealthPercent = 5;
    cToHitChance = 100;
    pActorValue = 0;
    pArtObject = 0;
    cExplosionChance = 0;
    ucNonLethalDismembermentChance = 0;
    cDismemberGenericDebrisCount = 0;
    cOnCrippleGenericDebrisCount = 0;
    cExplosionGenericDebrisCount = 0;
    cDismemberDecalCount = 0;
    cOnCrippleDecalCount = 0;
    cExplosionDecalCount = 0;
    cGeometrySegmentIndex = 0;
}
}   // namespace ns_PART_DATA_Initialize

// @f4 0x14055ba40  shared/tesforms/character/BGSBodyPart.cpp:111
namespace ns_PART_DATA_LoadFrom {
struct ScrapStreamer {
    const unsigned char* BufferA;
    const unsigned char* bufferEnd;
    const unsigned char* pLoc;
    uint16_t usVersion;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *pLoc;
            ++pLoc;
        }
    }
};

struct PART_DATA {
    uint32_t fDamageMult;
    uint64_t headerForms[2];
    uint32_t fExplosionGenericDebrisScale;
    uint64_t typeForms[2];
    uint32_t fDismemberGenericDebrisScale;
    uint64_t extraForms[2];
    uint32_t fOnCrippleGenericDebrisScale;
    uint32_t attributes[6];
    uint64_t relatedForms[2];
    uint64_t pOnCrippleImpactDataSet, pActorValue, pArtObject;
    uint32_t fExplosionSpecialDebrisScale;
    unsigned char flags[13];

    void PART_DATA_LoadFrom(ScrapStreamer* reader);
};

void PART_DATA::PART_DATA_LoadFrom(ScrapStreamer* reader) {
    uint32_t uiexplosionGenericDebris = 0;
    uint32_t uiexplosion = 0;
    uint32_t uidismemberGenericDebris = 0;
    uint32_t uidismemberExplosion = 0;
    uint32_t uidismemberImpactDataSet = 0;
    uint32_t uiexplosionImpactDataSet = 0;
    uint32_t uiactorValue = 0;
    uint32_t uiartObject = 0;
    uint32_t extraID = 0;
    uint32_t uionCrippleExplosion = 0;
    uint32_t uionCrippleImpactDataSet = 0;
    reader->ReadBytes(&fDamageMult, 4);
    reader->ReadBytes(&uiexplosionGenericDebris, 4);
    reader->ReadBytes(&uiexplosion, 4);
    reader->ReadBytes(&fExplosionGenericDebrisScale, 4);
    reader->ReadBytes(&uidismemberGenericDebris, 4);
    reader->ReadBytes(&uidismemberExplosion, 4);
    reader->ReadBytes(&fDismemberGenericDebrisScale, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&uidismemberImpactDataSet, 4);
    reader->ReadBytes(&uiexplosionImpactDataSet, 4);
    reader->ReadBytes(&fExplosionSpecialDebrisScale, 4);
    reader->ReadBytes(&flags[0], 1);
    reader->ReadBytes(&flags[1], 1);
    reader->ReadBytes(&flags[2], 1);
    reader->ReadBytes(&uiactorValue, 4);
    reader->ReadBytes(&flags[3], 1);
    reader->ReadBytes(&flags[4], 1);
    if (reader->usVersion >= 100)
        reader->ReadBytes(&flags[5], 1);
    reader->ReadBytes(&flags[6], 1);
    reader->ReadBytes(&flags[8], 1);
    reader->ReadBytes(&flags[9], 1);
    reader->ReadBytes(&flags[11], 1);
    reader->ReadBytes(&flags[12], 1);
    if (reader->usVersion >= 95) {
        reader->ReadBytes(&uiartObject, 4);
        reader->ReadBytes(&extraID, 4);
        reader->ReadBytes(&uionCrippleExplosion, 4);
        reader->ReadBytes(&uionCrippleImpactDataSet, 4);
        reader->ReadBytes(&fOnCrippleGenericDebrisScale, 4);
        reader->ReadBytes(&flags[7], 1);
        reader->ReadBytes(&flags[10], 1);
    }
    headerForms[0] = uiexplosionGenericDebris;
    headerForms[1] = uiexplosion;
    typeForms[0] = uidismemberGenericDebris;
    typeForms[1] = uidismemberExplosion;
    relatedForms[0] = uidismemberImpactDataSet;
    relatedForms[1] = uiexplosionImpactDataSet;
    pActorValue = uiactorValue;
    pArtObject = uiartObject;
    extraForms[0] = extraID;
    extraForms[1] = uionCrippleExplosion;
    pOnCrippleImpactDataSet = uionCrippleImpactDataSet;
}
}   // namespace ns_PART_DATA_LoadFrom

// @f4 0x14055c1b0  shared/tesforms/character/BGSBodyPart.cpp:185
namespace ns_BGSBodyPart_dtor {
// src: RTTI
struct BSFixedString {
    ~BSFixedString();
    uint64_t pData;
};

void TESModel_dtor(void* obj);
void BSFixedStringCS_dtor(void* obj);

struct Sub {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    uint64_t ExplosionSpecialDebris_cModel;
    uint64_t ExplosionSpecialDebris_pTexturesA;
    uint64_t ExplosionSpecialDebris_pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t Data_pExplosionGenericDebris;
    uint64_t Data_pExplosion;
    uint64_t unk48;
    uint64_t Data_pDismemberGenericDebris;
    uint64_t Data_pDismemberExplosion;
    uint64_t unk60;
    uint64_t Data_pOnCrippleGenericDebris;
    uint64_t Data_pOnCrippleExplosion;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Data_pDismemberImpactDataSet;
    uint64_t Data_pExplosionImpactDataSet;
    uint64_t Data_pOnCrippleImpactDataSet;
    uint64_t Data_pActorValue;
    uint64_t Data_pArtObject;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pDismemberBlood;
    uint64_t pBloodImpactMaterial;
    uint64_t pOnCrippleBloodImpactMaterial;
    uint64_t pMeatCapTextureSet;
    uint64_t pMeatCollarTextureSet;
};

struct BGSBodyPart {
    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BSFixedString RuntimeHitReactionData;
    BSFixedString RuntimeHitReactionData_ChainEnd;
    BSFixedString RuntimeHitReactionData_VariableX;
    BSFixedString RuntimeHitReactionData_VariableY;
    BSFixedString RuntimeHitReactionData_VariableZ;
    uint64_t PartName;
    BSFixedString GoreObjectName;
    Sub ExplosionSpecialDebris;
};

void BGSBodyPart_dtor(BGSBodyPart* self)
{
    self->ExplosionSpecialDebris.ClearDataComponent();
    self->ExplosionSpecialDebris.pMeatCapTextureSet = 0;
    self->ExplosionSpecialDebris.pMeatCollarTextureSet = 0;
    TESModel_dtor(&self->ExplosionSpecialDebris);
    self->GoreObjectName.~BSFixedString();
    BSFixedStringCS_dtor(&self->PartName);
    self->RuntimeHitReactionData_VariableZ.~BSFixedString();
    self->RuntimeHitReactionData_VariableY.~BSFixedString();
    self->RuntimeHitReactionData_VariableX.~BSFixedString();
    self->RuntimeHitReactionData_ChainEnd.~BSFixedString();
    self->RuntimeHitReactionData.~BSFixedString();
    self->HitReactionVariablePrefix.~BSFixedString();
    self->TargetName.~BSFixedString();
    self->NodeName.~BSFixedString();
}
}   // namespace ns_BGSBodyPart_dtor

// @f4 0x14055c250  shared/tesforms/character/BGSBodyPart.cpp:191
namespace ns_BGSBodyPart_InitializeData {
struct TESModel
{
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
};

class BGSArtObject;
class BGSMaterialType;
class BGSTextureSet;
struct BGSBodyPart
{
    uint8_t unknown000[0x50];
    TESModel ExplosionSpecialDebris;
    uint8_t unknown058[0xd0];
    BGSArtObject* pDismemberBlood;
    BGSMaterialType* pBloodImpactMaterial;
    BGSMaterialType* pOnCrippleBloodImpactMaterial;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    void InitializeData();
};

void BGSBodyPart::InitializeData()
{
    ExplosionSpecialDebris.InitializeDataComponent();
    pBloodImpactMaterial = nullptr;
    pOnCrippleBloodImpactMaterial = nullptr;
    pDismemberBlood = nullptr;
    pMeatCapTextureSet = nullptr;
    pMeatCollarTextureSet = nullptr;
}
}   // namespace ns_BGSBodyPart_InitializeData

// @f4 0x14055c2a0  shared/tesforms/character/BGSBodyPart.cpp:207
namespace ns_BGSBodyPart_ClearData {
// The sub-object's vtable; slot 3 is called here.  src: reasoned name
struct SubVtbl
{
    void* m_pad00[3];
    void (*slot3)(void* self);   // +0x18
};

// The polymorphic sub-object at +0x50.  src: reasoned name
struct TESModel
{
    SubVtbl* m_pVtable;   // +0x00
};

// The object holding the sub-object and two pointers.  src: reasoned name
struct BGSBodyPart
{
    uint8_t pad000[0x50];
    TESModel     ExplosionSpecialDebris;        // +0x50
    uint8_t pad058[0xe8];
    uint64_t pMeatCapTextureSet;  // +0x140
    uint64_t pMeatCollarTextureSet;  // +0x148
    void ClearData();
};

// Calls the sub-object's slot and clears two pointers.  src: reasoned name
void BGSBodyPart::ClearData()
{
    ExplosionSpecialDebris.m_pVtable->slot3(&ExplosionSpecialDebris);
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}
}   // namespace ns_BGSBodyPart_ClearData

// @f4 0x14055cae0  shared/tesforms/character/BGSBodyPart.cpp:217
namespace ns_BGSBodyPart_InitItem {
class BGSExplosion : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class ActorValueInfo : public TESForm {};

struct PluginFile;
struct FormSource {
    void* formTable;
    void* SourceFiles;
    uint32_t iFormFlags;
    bool IsDeleted() const { return ((iFormFlags >> 3) & 1) != 0; }
};

PluginFile* TESForm_GetFile(FormSource* source, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, const PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);

// Before the record is linked, each reference holds a file-local form ID.
template<class Form>
union FormReference {
    uint32_t id;
    Form* form;

    void Resolve(FormSource* source, uint32_t& formID) {
        formID = id;
        if (formID) {
            TESForm_AddCompileIndex(&formID, TESForm_GetFile(source, -1));
            form = dynamic_cast<Form*>(TESForm_GetFormByNumericID(formID));
        }
    }
};

struct DestructionEffect {
    FormReference<BGSDebris> debris;
    FormReference<BGSExplosion> explosion;
    uint64_t settings;
};

struct BodyPart {
    unsigned char modelAndNodes[0x88];
    DestructionEffect effects[3];
    unsigned char damageSettings[0x18];
    FormReference<BGSImpactDataSet> impactSets[3];
    FormReference<ActorValueInfo> Data_pActorValue;
    FormReference<BGSArtObject> Data_pArtObject;
    unsigned char artSettings[0x18];
    FormReference<BGSArtObject> pDismemberBlood;
    FormReference<BGSMaterialType> materials[2];
    FormReference<BGSTextureSet> textures[2];
};

void BGSBodyPart_InitItem(BodyPart* part, FormSource* apParentForm)
{
    if (!apParentForm || apParentForm->IsDeleted())
        return;
    uint32_t uitempInt;
    part->effects[0].explosion.Resolve(apParentForm, uitempInt);
    part->effects[0].debris.Resolve(apParentForm, uitempInt);
    part->effects[1].explosion.Resolve(apParentForm, uitempInt);
    part->effects[2].explosion.Resolve(apParentForm, uitempInt);
    part->effects[1].debris.Resolve(apParentForm, uitempInt);
    part->impactSets[0].Resolve(apParentForm, uitempInt);
    part->effects[2].debris.Resolve(apParentForm, uitempInt);
    part->impactSets[2].Resolve(apParentForm, uitempInt);
    part->impactSets[1].Resolve(apParentForm, uitempInt);
    part->materials[0].Resolve(apParentForm, uitempInt);
    part->materials[1].Resolve(apParentForm, uitempInt);
    part->pDismemberBlood.Resolve(apParentForm, uitempInt);
    part->textures[0].Resolve(apParentForm, uitempInt);
    part->textures[1].Resolve(apParentForm, uitempInt);
    part->Data_pActorValue.Resolve(apParentForm, uitempInt);
    part->Data_pArtObject.Resolve(apParentForm, uitempInt);
}
}   // namespace ns_BGSBodyPart_InitItem

// @f4 0x14055d030  shared/tesforms/character/BGSBodyPart.cpp:694
struct UnknownData
{
    uint8_t unknown000[0x170];
    uint32_t eAVType;
};

struct ObjectData
{
    uint8_t unknown000[0x100];
    UnknownData* Data_pActorValue;
};

bool BGSBodyPart_IsDamageable(ObjectData* object)
{
    UnknownData* data = object->Data_pActorValue;
    bool bresult = false;
    if (data != nullptr && data->eAVType == 5)
        bresult = true;
    return bresult;
}

// @f4 0x14055d060  shared/tesforms/character/BGSBodyPart.cpp:766

class NiAVObject;
void BSVisit_TraverseScenegraphGeometries_lambda_692286e6(void* object, uint8_t** valuePtr);

void BGSBodyPart::HideLimb(uint8_t auIndex, NiAVObject* apObj)
{
    if (apObj != nullptr)
    {
        uint8_t* valuePtr = &auIndex;
        BSVisit_TraverseScenegraphGeometries_lambda_692286e6(apObj, &valuePtr);
    }
}


// @f4 0x14055d0a0  shared/tesforms/character/BGSBodyPart.cpp:793

class NiAVObject;
// The wrapper carrying the value pointer.  src: reasoned name
struct ValueRef {
    const uint32_t* auIndex;   // +0x00
};

// Runs the operation on the object with the value.  src: traced callee
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_85893f47(void* pObject, ValueRef* pRef);

// Runs the operation when the object is present.  src: reasoned name
void BGSBodyPart::HideOnCrippleGeometry(uint32_t auIndex, NiAVObject* apObj)
{
    if (apObj == NULL)
        return;

    ValueRef ref;
    ref.auIndex = &auIndex;

    BSVisit_TraverseScenegraphGeometries_lambda_85893f47(apObj, &ref);
}


// @f4 0x14055d0e0  shared/tesforms/character/BGSBodyPart.cpp:869

class NiAVObject;
void BSVisit_TraverseScenegraphGeometries_lambda_472c18a3(void* object, uint8_t** valuePtr);

void BGSBodyPart::ShowLimb(uint8_t auIndex, NiAVObject* apObj)
{
    if (apObj != nullptr)
    {
        uint8_t* valuePtr = &auIndex;
        BSVisit_TraverseScenegraphGeometries_lambda_472c18a3(apObj, &valuePtr);
    }
}


// @f4 0x14055d120  shared/tesforms/character/BGSBodyPart.cpp:900
namespace ns_BGSBodyPart_HideShowMeatcap {
struct NiAVObject { char pad[8]; };

void BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad(NiAVObject* self, void** args);

void BGSBodyPart_HideShowMeatcap(NiAVObject* apObj, uint32_t aiShowIndex, uint32_t aiShowSubindex, bool abDisableOthers, uint64_t abRecurse)
{
    if (apObj) {
        void* args[4] = { &aiShowIndex, &aiShowSubindex, &abDisableOthers, &abRecurse };
        BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad(apObj, args);
    }
}
}   // namespace ns_BGSBodyPart_HideShowMeatcap

// @f4 0x14055d2f0  shared/tesforms/character/BGSBodyPart.cpp:712
typedef void vcall_t(uint8_t *, uint8_t *, uint32_t, uint8_t *, uint8_t *);

class TESModel;
namespace BSModelDB {
namespace DBTraits {
struct ArgsType;
}
}
namespace TESModelDB {
class TESQueuedHandles;
}
void BGSBodyPart_QueueModels(uint8_t *self, uint8_t *a1,uint32_t a2,uint8_t *a3);
namespace TESModelDB {
class TESQueuedHandles {
public:
    void AddRequest(TESModel *, BSModelDB::DBTraits::ArgsType const &);
};
}

uint8_t * BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(uint8_t *);

void BGSBodyPart_QueueModels(uint8_t *self, uint8_t *arQueued,uint32_t aePriority,uint8_t *apParent)
{
    int64_t v1;
    uint32_t v2;
    uint8_t *animationSystemUtils;
    int64_t *v4;
    struct { uint32_t f0; uint32_t f4; uint8_t f1; } m_s18;

    v2 = ((BSFixedString *)((uint8_t *)(self + 0x58)))->QLength();
    if (v2 != 0) {
        m_s18.f0 = 1;
        m_s18.f4 = 0;
        m_s18.f1 = m_s18.f1 & 0xed | 0x2d;
        animationSystemUtils = BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(arQueued);
        ((TESModelDB::TESQueuedHandles *)(*(uint8_t **)animationSystemUtils))->AddRequest((TESModel *)((uint8_t *)(self + 0x50)), *(BSModelDB::DBTraits::ArgsType const *)((uint8_t *)&m_s18.f0));
    }
    v1 = *(int64_t *)&((fields::BGSBodyPart *)self)->Data_pExplosionGenericDebris;
    if (v1 != 0) {
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v1 + 0x20))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    if (*(int64_t *)&((fields::BGSBodyPart *)self)->Data_pExplosion != 0) {
        v4 = (int64_t *)(*(int64_t *)&((fields::BGSBodyPart *)self)->Data_pExplosion + 0xc0);
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v4))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    v1 = *(int64_t *)&((fields::BGSBodyPart *)self)->Data_pDismemberGenericDebris;
    if (v1 != 0) {
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v1 + 0x20))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    if (*(int64_t *)&((fields::BGSBodyPart *)self)->Data_pDismemberExplosion != 0) {
        v4 = (int64_t *)(*(int64_t *)&((fields::BGSBodyPart *)self)->Data_pDismemberExplosion + 0xc0);
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v4))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    v1 = *(int64_t *)&((fields::BGSBodyPart *)self)->Data_pDismemberImpactDataSet;
    if (v1 != 0) {
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v1 + 0x20))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    v1 = *(int64_t *)&((fields::BGSBodyPart *)self)->Data_pExplosionImpactDataSet;
    if (v1 != 0) {
        reinterpret_cast<BGSPreloadable*>((uint8_t *)(v1 + 0x20))->QueueModelsImpl(reinterpret_cast<void *>(arQueued), aePriority, reinterpret_cast<QueuedFile *>(apParent), 0);
    }
    return;
}

// @f4 0x14055d460  shared/tesforms/character/BGSBodyPart.cpp:736
namespace ns_BGSBodyPart_TestHavokLayer {
class TESModel
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* GetModel();    // 0x38
    uint8_t cModel[8];               // 0x8
};

void BGSDebris_TestHavokLayer(void* p);
void BGSDebris_TestHavokLayer_char(void* p);
void BGSExplosion_TestHavokLayer(void* p);
void BGSImpactDataSet_TestHavokLayer(void* p);
int BSFixedString_QLength(void* p);

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
struct BGSBodyPart
{
    uint8_t pad[0x50];
    TESModel provider;      // 0x50
    uint8_t pad58[0x30 - 8];
    BGSDebris* Data_pExplosionGenericDebris;                // 0x88
    BGSExplosion* Data_pExplosion;                // 0x90
    uint8_t pad98[8];
    BGSDebris* Data_pDismemberGenericDebris;                // 0xa0
    BGSExplosion* Data_pDismemberExplosion;                // 0xa8
    uint8_t padb0[0x38];
    BGSImpactDataSet* Data_pDismemberImpactDataSet;                // 0xe8
    BGSImpactDataSet* Data_pExplosionImpactDataSet;                // 0xf0

    void BGSBodyPart_TestHavokLayer();
};

void BGSBodyPart::BGSBodyPart_TestHavokLayer()
{
    if (BSFixedString_QLength(provider.cModel))
        BGSDebris_TestHavokLayer_char(provider.GetModel());
    if (Data_pExplosionGenericDebris)
        BGSDebris_TestHavokLayer(Data_pExplosionGenericDebris);
    if (Data_pExplosion)
        BGSExplosion_TestHavokLayer(Data_pExplosion);
    if (Data_pDismemberGenericDebris)
        BGSDebris_TestHavokLayer(Data_pDismemberGenericDebris);
    if (Data_pDismemberExplosion)
        BGSExplosion_TestHavokLayer(Data_pDismemberExplosion);
    if (Data_pDismemberImpactDataSet)
        BGSImpactDataSet_TestHavokLayer(Data_pDismemberImpactDataSet);
    if (Data_pExplosionImpactDataSet)
        BGSImpactDataSet_TestHavokLayer(Data_pExplosionImpactDataSet);
}
}   // namespace ns_BGSBodyPart_TestHavokLayer

// @f4 0x14055d510  shared/tesforms/character/BGSBodyPart.cpp:771
namespace ns_BGSBodyPart_lambda_692286e6_operator_call {
struct lambda_692286e6 { unsigned char* auIndex; };   // the members used here

typedef uint64_t code_t(...);

uint32_t BSGeometrySegmentData_GetNumSegments(int64_t a1);
void BSGeometrySegmentData_DisableSegment(int64_t a1, uint32_t a2, uint32_t a3, char a4);

int64_t BGSBodyPart_lambda_692286e6_operator_call(lambda_692286e6* self, int64_t* apGeometry)
{
    uint32_t subCount;
    int64_t geometry = (**(code_t **)(*apGeometry + 0x1d8))(apGeometry);
    if (geometry != 0)
    {
        uint32_t uisegmentIndex = 0;
        subCount = BSGeometrySegmentData_GetNumSegments(geometry);
        if (subCount == 0)
            return BSVisit::Continue;
        do
        {
            if (*(uint8_t*)self->auIndex == uisegmentIndex)
            {
                BSGeometrySegmentData_DisableSegment(geometry, *(uint8_t*)self->auIndex, 0xff, 1);
            }
            ++uisegmentIndex;
            subCount = BSGeometrySegmentData_GetNumSegments(geometry);
        } while (uisegmentIndex < subCount);
        return BSVisit::Continue;
    }
    return geometry;
}
}   // namespace ns_BGSBodyPart_lambda_692286e6_operator_call

// @f4 0x14055d5a0  shared/tesforms/character/BGSBodyPart.cpp:798
namespace ns_BGSBodyPart_lambda_85893f47_operator_call {
struct lambda_85893f47 { unsigned int* auIndex; };   // the members used here

int BSGeometrySegmentData_GetNumSegments(__int64);
void BSGeometrySegmentData_DisableSegment(__int64, int, int, int);
int BSGeometrySegmentData_GetSubSegmentCount(__int64, int);
int BSGeometrySegmentData_GetUserIndex(__int64, int, int);

__int64 BGSBodyPart_lambda_85893f47_operator_call(lambda_85893f47* self, __int64 apGeometry)
{
    lambda_85893f47* v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    unsigned int uisegmentIndex;
    unsigned int numSegments;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    unsigned int uisubSegmentCount;
    unsigned int v1054;
    unsigned int uisubSegmentIndex;
    unsigned int uiuserIndex;
    __int64 v1089;
    unsigned int numSegments2;
    v1007 = self;
    v1008 = (__int64)((__int64)(apGeometry));
    v1013 = (__int64)(__int64)((BSGeometry *)v1008)->GetSegmentData();
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        v1023 = (__int64)(v1013);
        uisegmentIndex = (unsigned int)((unsigned int)0);
        numSegments = (int)BSGeometrySegmentData_GetNumSegments((__int64)(v1023));
        if (numSegments != (unsigned int)0) {
            do {
                v1038 = (__int64)(v1007->auIndex);
                if ((int)*(int*)((char*)(v1038)) == (int)(uisegmentIndex)) {
                    v1039 = (unsigned int)(uisegmentIndex);
                    v1040 = (__int64)(v1022);
                    uisubSegmentCount = (int)BSGeometrySegmentData_GetSubSegmentCount((__int64)(v1040), (int)((int)(v1039)));
                    v1054 = (unsigned int)(uisubSegmentCount);
                    if (uisubSegmentCount != (unsigned int)0) {
                        for (uisubSegmentIndex = (unsigned int)0; uisubSegmentIndex < v1054; uisubSegmentIndex = (unsigned int)(uisubSegmentIndex + (unsigned int)1)) {
                            uiuserIndex = (int)BSGeometrySegmentData_GetUserIndex((__int64)(v1022), (int)((int)(uisegmentIndex)), (int)((int)(uisubSegmentIndex)));
                            if (uiuserIndex == (unsigned int)102) {
                                BSGeometrySegmentData_DisableSegment((__int64)(v1022), (int)((int)(uisegmentIndex)), (int)((int)(uisubSegmentIndex)), 0);
                            }
                        }
                    }
                }
                v1089 = (__int64)(v1022);
                uisegmentIndex = (unsigned int)(uisegmentIndex + (unsigned int)1);
                numSegments2 = (int)BSGeometrySegmentData_GetNumSegments((__int64)(v1089));
            } while (uisegmentIndex < numSegments2);
            return (__int64)((int)(unsigned int)0);
        }
        return (__int64)((int)(unsigned int)0);
    }
    return (__int64)(v1013);
}
}   // namespace ns_BGSBodyPart_lambda_85893f47_operator_call

// @f4 0x14055d6a0  shared/tesforms/character/BGSBodyPart.cpp:840

// Reference with a virtual type query in slot 47 and a parent pointer at +0xb8.
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual int32_t GetType();  // slot 47

    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0xb8); }
};

// Object whose parent pointer sits at +0x108.
struct ParentHolder {
    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0x108); }
};

struct ReferenceList {
    void BSTList_ModelReferenceEffect_BSTListScrapAllocator_AddFront(TESObjectREFR* const* reference);
};

TESForm* ReferenceEffect_GetTargetActor(TESObjectREFR* reference);

// Collects references of kind 9 with the wanted base form and the holder's parent.
struct ReferenceCollector {
    TESForm* const* apActor;
    const ParentHolder* __this;
    ReferenceList* premoveTempEffectA;

    int32_t BGSBodyPart_lambda_7b2d1e90_operator_call(TESObjectREFR* reference);
};

int32_t ReferenceCollector::BGSBodyPart_lambda_7b2d1e90_operator_call(TESObjectREFR* reference) {
    if (reference->GetType() == 9) {
        TESObjectREFR* candidate = reference;
        if (ReferenceEffect_GetTargetActor(reference) == *apActor && reference->GetParent() == __this->GetParent())
            premoveTempEffectA->BSTList_ModelReferenceEffect_BSTListScrapAllocator_AddFront(&candidate);
    }
    return 1;
}

// @f4 0x14055d720  shared/tesforms/character/BGSBodyPart.cpp:874
namespace ns_BGSBodyPart_lambda_472c18a3_operator_call {
// BGSBodyPart_lambda_472c18a3_operator_call: name unknown, no shared symbol binds this address.
// The first argument points at a byte flag; the second yields a per-instance list
// through a virtual method, which is walked and updated by index.

extern "C" unsigned int BSGeometrySegmentData_GetNumSegments(void* a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* a, unsigned int index, unsigned int count, bool flag);
// The source object's virtual table; the list accessor sits at a fixed slot.
struct BSGeometry {
    virtual void slot0() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void IsNode() = 0;
    virtual void slot4() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled() = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass() = 0;
    virtual void UpdateSelectedDownwardPass() = 0;
    virtual void UpdateRigidDownwardPass() = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void UpdateTransformAndBounds() = 0;
    virtual void UpdateTransforms() = 0;
    virtual void PreAttachUpdate() = 0;
    virtual void PostAttachUpdate() = 0;
    virtual void OnVisible() = 0;
    virtual void UpdatePropertyControllers() = 0;
    virtual void* GetSegmentData() = 0;
};
int BGSBodyPart_lambda_472c18a3_operator_call(unsigned char** holder, BSGeometry* apGeometry)
{
    void* pseg = apGeometry->GetSegmentData();
    if (pseg) {
        unsigned int uisegmentIndex = 0;
        if (BSGeometrySegmentData_GetNumSegments(pseg) == 0) return BSVisit::SkipChildren;
        do {
            if (**holder != uisegmentIndex) BSGeometrySegmentData_DisableSegment(pseg, uisegmentIndex, 0xFF, true);
            ++uisegmentIndex;
        } while (uisegmentIndex < BSGeometrySegmentData_GetNumSegments(pseg));
        return BSVisit::SkipChildren;
    }
    return BSVisit::SkipChildren;
}
}   // namespace ns_BGSBodyPart_lambda_472c18a3_operator_call

// @f4 0x14055d7d0  shared/tesforms/character/BGSBodyPart.cpp:905
namespace ns_BGSBodyPart_lambda_74dd28ad_operator_call {
struct BSGeometrySegmentData;

uint32_t BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData* list);
uint32_t BSGeometrySegmentData_GetSubSegmentCount(BSGeometrySegmentData* list, uint32_t index);
uint32_t BSGeometrySegmentData_GetUserIndex(BSGeometrySegmentData* list, uint32_t index, uint32_t subIndex);
void BSGeometrySegmentData_EnableSegment(BSGeometrySegmentData* list, uint32_t index, uint32_t subIndex, bool flag);
void BSGeometrySegmentData_DisableSegment(BSGeometrySegmentData* list, uint32_t index, uint32_t subIndex, bool flag);

struct BSGeometry {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData();
};

struct Context {
    uint32_t* aiShowIndex;
    uint32_t* aiShowSubindex;
    uint8_t* abDisableOthers;
    uint8_t* abRecurse;
};

int BGSBodyPart_lambda_74dd28ad_operator_call(Context* context, BSGeometry* apGeometry)
{
    BSGeometrySegmentData* pseg = apGeometry->GetSegmentData();
    if (pseg != 0) {
        for (uint32_t uisegmentIndex = 0; uisegmentIndex < BSGeometrySegmentData_GetNumSegments(pseg); ++uisegmentIndex) {
            uint32_t uisubSegmentCount = BSGeometrySegmentData_GetSubSegmentCount(pseg, uisegmentIndex);
            if (uisubSegmentCount != 0) {
                if (uisegmentIndex == *context->aiShowIndex) {
                    for (uint32_t uisubSegmentIndex = 0; uisubSegmentIndex < uisubSegmentCount; ++uisubSegmentIndex) {
                        uint32_t uiuserIndex = BSGeometrySegmentData_GetUserIndex(pseg, uisegmentIndex, uisubSegmentIndex);
                        if (uiuserIndex == *context->aiShowSubindex)
                            BSGeometrySegmentData_EnableSegment(pseg, uisegmentIndex, uisubSegmentIndex, false);
                        else if (*context->abDisableOthers != 0 || (*context->aiShowSubindex - 100 <= 1 && uiuserIndex == 0x66))
                            BSGeometrySegmentData_DisableSegment(pseg, uisegmentIndex, uisubSegmentIndex, false);
                    }
                } else if (*context->aiShowSubindex == 100) {
                    for (uint32_t uisubSegmentIndex = 0; uisubSegmentIndex < uisubSegmentCount; ++uisubSegmentIndex) {
                        if (BSGeometrySegmentData_GetUserIndex(pseg, uisegmentIndex, uisubSegmentIndex) == 101)
                            BSGeometrySegmentData_DisableSegment(pseg, uisegmentIndex, uisubSegmentIndex, false);
                    }
                }
            } else {
                if (*context->abDisableOthers != 0)
                    BSGeometrySegmentData_DisableSegment(pseg, uisegmentIndex, 0xff, true);
            }
        }
    }
    int result = 2;
    if (*context->abRecurse != 0)
        result = 0;
    return result;
}
}   // namespace ns_BGSBodyPart_lambda_74dd28ad_operator_call

// @f4 0x14055d960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBodyPart_lambda_2d950ffb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSBodyPart_lambda_2d950ffb_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSBodyPart_lambda_2d950ffb_operator_call

// @f4 0x14055d9e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBodyPart_lambda_e5216d89_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSBodyPart_lambda_e5216d89_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSBodyPart_lambda_e5216d89_operator_call

// @f4 0x14055da60  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSBodyPart_lambda_f1331f31_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x14055daf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_b1354c4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSBodyPart_lambda_b1354c4f_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_b1354c4f_operator_call

// @f4 0x14055db10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_b1354c4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSBodyPart_lambda_b1354c4f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_b1354c4f_helper_func_cdecl

// @f4 0x14055db40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_52601282_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSBodyPart_lambda_52601282_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_52601282_operator_call

// @f4 0x14055db90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_52601282_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBodyPart_lambda_52601282_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_52601282_helper_func_cdecl

// @f4 0x14055dc10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_adb759bc_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSBodyPart_lambda_adb759bc_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_adb759bc_operator_call

// @f4 0x14055dc60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBodyPart_lambda_adb759bc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBodyPart_lambda_adb759bc_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBodyPart_lambda_adb759bc_helper_func_cdecl

// @f4 0x14055de00  game/ai/ProcessLists.h:496
// ProcessLists_ForEachMagicTempEffect_lambda_7b2d1e90: runs the update on the list at +0x118 while holding the spin lock at +0x130.

void BSSpinLock_Lock(BSSpinLock* a_lock, const char* a_name) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct GuardedList
{
    void BSTArray_ForEach_lambda_7b2d1e90(void* a_arg) throw();
};

struct LockedListOwner
{
    void ProcessLists_ForEachMagicTempEffect_lambda_7b2d1e90(void* a_arg);

    unsigned char pad000[0x118];
    GuardedList list;
    unsigned char pad119[0x17];
    BSSpinLock MagicEffectsLock;
};

void LockedListOwner::ProcessLists_ForEachMagicTempEffect_lambda_7b2d1e90(void* a_arg)
{
    ScopedSpinLock locker(&MagicEffectsLock);
    list.BSTArray_ForEach_lambda_7b2d1e90(a_arg);
}

// @f4 0x14055df80  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_472c18a3 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BGSBodyPart_lambda_472c18a3_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_472c18a3(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BGSBodyPart_lambda_472c18a3_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_472c18a3(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_472c18a3

// @f4 0x14055e040  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_692286e6 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BGSBodyPart_lambda_692286e6_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_692286e6(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BGSBodyPart_lambda_692286e6_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_692286e6(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_692286e6

// @f4 0x14055e100  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BGSBodyPart_lambda_74dd28ad_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BGSBodyPart_lambda_74dd28ad_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_74dd28ad

// @f4 0x14055e1c0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_85893f47 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BGSBodyPart_lambda_85893f47_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_85893f47(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BGSBodyPart_lambda_85893f47_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_85893f47(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_85893f47

// @f4 0x14055e2d0
// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor(void* pString);

// The object holding five strings.  src: reasoned name
namespace BGSBodyPartDefs {
struct HitReactionData {
    uint64_t ChainStart;   // +0x00
    uint64_t ChainEnd;   // +0x08
    uint64_t VariableX;   // +0x10
    uint64_t VariableY;   // +0x18
    uint64_t VariableZ;   // +0x20
};
}

// Constructs the five strings.  src: reasoned name
BGSBodyPartDefs::HitReactionData* BGSBodyPartDefs_HitReactionData_ctor(BGSBodyPartDefs::HitReactionData* self)
{
    BSFixedString_ctor(&self->ChainStart);
    BSFixedString_ctor(&self->ChainEnd);
    BSFixedString_ctor(&self->VariableX);
    BSFixedString_ctor(&self->VariableY);
    BSFixedString_ctor(&self->VariableZ);
    return self;
}

// @f4 0x14055e3c0
namespace ns_BSScrapList_ModelReferenceEffect_dtor {
class BSTListNode_ModelReferenceEffect;
struct BSScrapList_ModelReferenceEffect_ptr { BSTListNode_ModelReferenceEffect* pList; };   // the members used here

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSScrapList_ModelReferenceEffect_dtor(BSScrapList_ModelReferenceEffect_ptr* self)

{
  BSTListNode_ModelReferenceEffect* value1;
  uint64_t threadScrapHeap;

  BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear();
  value1 = self->pList;
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
    ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value1));
    self->pList = nullptr;
  }
  return;
}
}   // namespace ns_BSScrapList_ModelReferenceEffect_dtor

// @f4 0x14055e420  bscore/bstlist.inl:138
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

struct ScrapHeap
{
    void ScrapHeap_Deallocate(void* block); // frees a block
};

void                 MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager); // the thread's scrap heap

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator
{
    void BSTList_ModelReferenceEffect_BSTListScrapAllocator_dtor();
    void BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear(); // releases the contents

    void* pList; // 0x00
};

// Releases the contents and returns the block to the thread's scrap heap.
void BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator::BSTList_ModelReferenceEffect_BSTListScrapAllocator_dtor()
{
    BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear();
    void* b = pList;
    if (b)
    {
        MemoryManager_GetThreadScrapHeap(&MemoryManager::GetSingleton())->ScrapHeap_Deallocate(b);
        pList = NULL;
    }
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_dtor

// @f4 0x14055e4a0
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BGSBodyPartDefs_HitReactionData_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x20));
    BSFixedString_dtor(self + 0x18);
    BSFixedString_dtor(self + 0x10);
    BSFixedString_dtor(self + 0x8);
    return BSFixedString_dtor(self);
}

// @f4 0x14055e540  bscore/bstlist.inl:156
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_AddFront {
// src: PC_PDB_2019 0x14055e540

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);


struct BSTListNode_ModelReferenceEffect_ptr
{
    BSTListNode_ModelReferenceEffect_ptr* pNext;      // 0x00
    BSTListNode_ModelReferenceEffect_ptr* pPrev;      // 0x08
    ModelReferenceEffect* Data;    // 0x10
};

struct BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator
{
    BSTListNode_ModelReferenceEffect_ptr* pList;      // 0x00
};

bool BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateList(BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator* list);

bool BSTList_ModelReferenceEffect_BSTListScrapAllocator_AddFront(BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator* list, ModelReferenceEffect* const& aValue)
{
    bool result = false;
    if (list->pList || BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateList(list))
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        BSTListNode_ModelReferenceEffect_ptr* pNode = (BSTListNode_ModelReferenceEffect_ptr*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), sizeof(BSTListNode_ModelReferenceEffect_ptr), 8);
        if (pNode)
        {
            new (&pNode->Data) ModelReferenceEffect*(aValue);
            pNode->pPrev = list->pList;
            pNode->pNext = list->pList->pNext;
            list->pList->pNext->pPrev = pNode;
            list->pList->pNext = pNode;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_AddFront

// @f4 0x14055e5f0  bscore/bsscraplist.h:51
namespace ns_BSTListScrapAllocator_ModelReferenceEffect_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_ModelReferenceEffect_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace ns_BSTListScrapAllocator_ModelReferenceEffect_Allocate

// @f4 0x14055e660  bscore/bstlist.inl:970
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear {
// One node of a circular doubly linked list.  src: reasoned name
struct BSTListNode_ModelReferenceEffect_ptr {
    BSTListNode_ModelReferenceEffect_ptr* pNext;          // 0x00
    BSTListNode_ModelReferenceEffect_ptr* pPrev;          // 0x08
};

// The owner: its head is a sentinel node.  src: reasoned name
struct BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator {
    BSTListNode_ModelReferenceEffect_ptr* pList;          // 0x00
};

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* mode);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* manager);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

// Frees every node of the list and re-links the sentinel to itself.
// src: reasoned name
void BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear(BSTList_ModelReferenceEffect_ptr_BSTListScrapAllocator* self)
{
    if (self->pList != 0) {
        BSTListNode_ModelReferenceEffect_ptr* pcurrent = self->pList->pNext;
        while (pcurrent != self->pList) {
            BSTListNode_ModelReferenceEffect_ptr* pnext = pcurrent->pNext;

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), pcurrent);
            pcurrent = pnext;
        }

        self->pList->pPrev = self->pList;
        self->pList->pNext = self->pList;
    }
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_Clear

// @f4 0x14055e6f0  shared/tesforms/character/BGSBodyPart.cpp:450
// Copies a decal record (a different layout) into the object that owns the decal state, field by field. The two
// layouts do not line up, so every field is copied on its own; the last field is the result of a lookup by one of the
// source flags, and only the id of that result is kept.

// src: the field offsets come from the machine code; the record is not in include/ yet (Q5).
struct OLD_PART_DATA
{
    float    fDamageMult;         // 0x00
    char        unknown_04[4];
    const void* pExplosionGenericDebris;            // 0x08
    const void* pExplosion;             // 0x10
    float    fExplosionGenericDebrisScale;         // 0x18
    char        unknown_1c[4];
    const void* pDismemberGenericDebris;         // 0x20
    const void* pDismemberExplosion;         // 0x28
    float    fDismemberGenericDebrisScale;         // 0x30
    float    kGoreTranslate_x;         // 0x34
    float    kGoreTranslate_y;         // 0x38
    float    kGoreTranslate_z;         // 0x3c
    float    kGoreRotate_x;         // 0x40
    float    kGoreRotate_y;         // 0x44
    float    kGoreRotate_z;         // 0x48
    char        unknown_4c[4];
    const void* pDismemberImpactDataSet;         // 0x50
    const void* pExplosionImpactDataSet;         // 0x58
    float    fExplosionSpecialDebrisScale;         // 0x60
    uint8_t     cFlags;         // 0x64
    uint8_t     cType;         // 0x65
    uint8_t     cHealthPercent;         // 0x66
    uint8_t     cActorValue;          // 0x67
    uint8_t     cToHitChance;         // 0x68
    uint8_t     cExplosionChance;         // 0x69
    uint8_t     cDismemberGenericDebrisCount;         // 0x6a
    uint8_t     cExplosionGenericDebrisCount;         // 0x6b
    uint8_t     cDismemberDecalCount;         // 0x6c
    uint8_t     cExplosionDecalCount;         // 0x6d
    uint8_t     cGeometrySegmentIndex;         // 0x6e
};

// The object the record is copied into; it is in include/ under its class name, which RTTI does not give for this
// address, so the fields are laid out here instead (Q5).
struct DecalState
{
    float    fDamageMult;         // 0x00
    char        unknown_04[4];
    const void* pExplosionGenericDebris;            // 0x08
    const void* pExplosion;             // 0x10
    float    fExplosionGenericDebrisScale;         // 0x18
    char        unknown_1c[4];
    const void* pDismemberGenericDebris;         // 0x20
    const void* pDismemberExplosion;         // 0x28
    float    fDismemberGenericDebrisScale;         // 0x30
    char        unknown_34[0x18];
    float    kGoreTranslate_x;         // 0x4c
    float    kGoreTranslate_y;         // 0x50
    float    kGoreTranslate_z;         // 0x54
    float    kGoreRotate_x;         // 0x58
    float    kGoreRotate_y;         // 0x5c
    float    kGoreRotate_z;         // 0x60
    char        unknown_64[4];
    const void* pDismemberImpactDataSet;         // 0x68
    const void* pExplosionImpactDataSet;         // 0x70
    char        unknown_78[8];
    uintptr_t   pActorValue;            // 0x80
    char        unknown_88[8];
    float    fExplosionSpecialDebrisScale;         // 0x90
    uint8_t     cFlags;         // 0x94
    uint8_t     cType;         // 0x95
    uint8_t     cHealthPercent;         // 0x96
    uint8_t     cToHitChance;         // 0x97
    uint8_t     cExplosionChance;         // 0x98
    char        unknown_99[1];
    uint8_t     cDismemberGenericDebrisCount;         // 0x9a
    char        unknown_9b[1];
    uint8_t     cExplosionGenericDebrisCount;         // 0x9c
    uint8_t     cDismemberDecalCount;         // 0x9d
    char        unknown_9e[1];
    uint8_t     cExplosionDecalCount;         // 0x9f
    uint8_t     cGeometrySegmentIndex;         // 0xa0
};

// Looks up a form by the decal's form type; its id is the last value the decal keeps.
struct DecalForm
{
    char     unknown_00[0x14];
    uint32_t iFormID;               // 0x14
};

DecalForm* ActorValue_RemapActorValueIndex(uint8_t formType);

void OLD_PART_DATA_CopyTo(const OLD_PART_DATA* record, DecalState* arData)
{
    arData->fDamageMult = record->fDamageMult;
    arData->pExplosionGenericDebris = record->pExplosionGenericDebris;
    arData->pExplosion = record->pExplosion;
    arData->fExplosionGenericDebrisScale = record->fExplosionGenericDebrisScale;
    arData->pDismemberGenericDebris = record->pDismemberGenericDebris;
    arData->pDismemberExplosion = record->pDismemberExplosion;
    arData->fDismemberGenericDebrisScale = record->fDismemberGenericDebrisScale;
    arData->kGoreTranslate_x = record->kGoreTranslate_x;
    arData->kGoreTranslate_y = record->kGoreTranslate_y;
    arData->kGoreTranslate_z = record->kGoreTranslate_z;
    arData->kGoreRotate_x = record->kGoreRotate_x;
    arData->kGoreRotate_y = record->kGoreRotate_y;
    arData->kGoreRotate_z = record->kGoreRotate_z;
    arData->pDismemberImpactDataSet = record->pDismemberImpactDataSet;
    arData->pExplosionImpactDataSet = record->pExplosionImpactDataSet;
    arData->fExplosionSpecialDebrisScale = record->fExplosionSpecialDebrisScale;
    arData->cFlags = record->cFlags;
    arData->cType = record->cType;
    arData->cHealthPercent = record->cHealthPercent;
    arData->cToHitChance = record->cToHitChance;
    arData->cExplosionChance = record->cExplosionChance;
    arData->cDismemberGenericDebrisCount = record->cDismemberGenericDebrisCount;
    arData->cExplosionGenericDebrisCount = record->cExplosionGenericDebrisCount;
    arData->cDismemberDecalCount = record->cDismemberDecalCount;
    arData->cExplosionDecalCount = record->cExplosionDecalCount;
    arData->cGeometrySegmentIndex = record->cGeometrySegmentIndex;

    DecalForm* pinfo = ActorValue_RemapActorValueIndex(record->cActorValue);
    arData->pActorValue = pinfo ? pinfo->iFormID : 0;
}

// @f4 0x14055e800  bscore/bstlist.inl:1057
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateList {
// The scrap heap the small blocks come from.  src: reasoned name
class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};

// The engine heap tag and its once-only initialisation state.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// Brings the memory manager up.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* pManager, uint32_t* pState);

// Allocates a block from the scrap heap.  src: reasoned name
extern "C" void* ScrapHeap_Allocate(ScrapHeap* pHeap, uint64_t uiBytes, uint32_t uiAlign);

// One self-linked list node.  src: reasoned name
struct ListNode {
    ListNode* pNext;  // +0x00
    ListNode* pPrev;  // +0x08
};

// Allocates a self-linked list head from the thread's scrap heap.
// src: reasoned name
bool BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateList(ListNode** ppHead)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* pHeap = ((MemoryManager*)MemoryManager_Instance_cbuffer)->GetThreadScrapHeap();
    *ppHead = (ListNode*)ScrapHeap_Allocate(pHeap, 0x18, 8);

    if (*ppHead != NULL)
    {
        (*ppHead)->pNext = *ppHead;
        (*ppHead)->pPrev = *ppHead;
    }

    return *ppHead != NULL;
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateList

// @f4 0x14055e870  bscore/bstlist.inl:1095
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateNode {
struct ScrapHeap;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(void* cbuffer);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

struct ModelReferenceEffect;

// Payload slot of a list node. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    ModelReferenceEffect* Data;
};

// Intrusive list head, a sentinel node of the same type. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
BSTListNode* BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateNode(BSTList* self, ModelReferenceEffect** aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTListNode* node = (BSTListNode*)ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer),
        sizeof(BSTListNode), __alignof(BSTListNode));
    if (node)
    {
        ModelReferenceEffect** ppData = &node->Data;
        if (ppData)
            *ppData = *aP0;
    }
    return node;
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_CreateNode

// @f4 0x14055e8d0  bscore/bsscraplist.h:58
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_ModelReferenceEffect_Deallocate(ScrapAllocator*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apNode);
}

// @f4 0x14055e920  bscore/bstlist.inl:1077
namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_DestroyList {
// Memory-manager state and the notifier that brings it up.
// src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Returns a block to a scrap heap.  src: reasoned name
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;

// A slot owning one scrap-heap block:  src: reasoned name
typedef struct
{
    void* block;   // 0x00
} PtrHolder;

// Returns the held block to the thread's scrap heap and clears the slot;
// src: reasoned name
void ResetPtr(PtrHolder* self)
{
    void* block = self->block;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(((MemoryManager*)MemoryManager_Instance_cbuffer)->GetThreadScrapHeap(), block);
    self->block = 0;
}
}   // namespace ns_BSTList_ModelReferenceEffect_BSTListScrapAllocator_DestroyList

// @f4 0x14055ea30  shared/tesforms/character/BGSBodyPart.cpp:424
namespace ns_OLD_PART_DATA_LoadFrom {
struct ScrapStreamer {
    const unsigned char* BufferA;
    const unsigned char* bufferEnd;
    const unsigned char* pLoc;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *pLoc;
            ++pLoc;
        }
    }
};

struct OLD_PART_DATA {
    uint32_t fDamageMult;
    uint64_t headerForms[2];
    uint32_t fExplosionGenericDebrisScale;
    uint64_t typeForms[2];
    uint32_t attributes[7];
    uint64_t relatedForms[2];
    uint32_t fExplosionSpecialDebrisScale;
    unsigned char flags[11];

    void OLD_PART_DATA_LoadFrom(ScrapStreamer* reader);
};

void OLD_PART_DATA::OLD_PART_DATA_LoadFrom(ScrapStreamer* arStreamer) {
    uint32_t uiexplosionGenericDebris = 0, uiexplosion = 0, uidismemberGenericDebris = 0, uidismemberExplosion = 0;
    uint32_t uidismemberImpactDataSet = 0, uiexplosionImpactDataSet = 0;
    arStreamer->ReadBytes(&fDamageMult, 4);
    arStreamer->ReadBytes(&uiexplosionGenericDebris, 4);
    arStreamer->ReadBytes(&uiexplosion, 4);
    arStreamer->ReadBytes(&fExplosionGenericDebrisScale, 4);
    arStreamer->ReadBytes(&uidismemberGenericDebris, 4);
    arStreamer->ReadBytes(&uidismemberExplosion, 4);
    arStreamer->ReadBytes(&attributes[0], 4);
    arStreamer->ReadBytes(&attributes[1], 4);
    arStreamer->ReadBytes(&attributes[2], 4);
    arStreamer->ReadBytes(&attributes[3], 4);
    arStreamer->ReadBytes(&attributes[4], 4);
    arStreamer->ReadBytes(&attributes[5], 4);
    arStreamer->ReadBytes(&attributes[6], 4);
    arStreamer->ReadBytes(&uidismemberImpactDataSet, 4);
    arStreamer->ReadBytes(&uiexplosionImpactDataSet, 4);
    arStreamer->ReadBytes(&fExplosionSpecialDebrisScale, 4);
    arStreamer->ReadBytes(&flags[0], 1);
    arStreamer->ReadBytes(&flags[1], 1);
    arStreamer->ReadBytes(&flags[2], 1);
    arStreamer->ReadBytes(&flags[3], 1);
    arStreamer->ReadBytes(&flags[4], 1);
    arStreamer->ReadBytes(&flags[5], 1);
    arStreamer->ReadBytes(&flags[6], 1);
    arStreamer->ReadBytes(&flags[7], 1);
    arStreamer->ReadBytes(&flags[8], 1);
    arStreamer->ReadBytes(&flags[9], 1);
    arStreamer->ReadBytes(&flags[10], 1);
    headerForms[0] = uiexplosionGenericDebris;
    headerForms[1] = uiexplosion;
    typeForms[0] = uidismemberGenericDebris;
    typeForms[1] = uidismemberExplosion;
    relatedForms[0] = uidismemberImpactDataSet;
    relatedForms[1] = uiexplosionImpactDataSet;
}
}   // namespace ns_OLD_PART_DATA_LoadFrom

// @f4 0x1429d2b40  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSBodyPart {
void atexit_BSAttachTechniques_AttachTechniqueM_BGSBodyPart();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_BGSBodyPart()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_BGSBodyPart);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSBodyPart

// @f4 0x1429d2b50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSBodyPart {
extern float DEG_1_BGSBodyPart;
extern float DEG_15_BGSBodyPart;

void init_DEG_15_BGSBodyPart()
{
	DEG_15_BGSBodyPart = 15.0f * DEG_1_BGSBodyPart;
}
}   // namespace ns_init_DEG_15_BGSBodyPart

// @f4 0x1429d2b70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSBodyPart {
extern float DEG_TO_RAD_BGSBodyPart;
extern float DEG_1_BGSBodyPart;

void init_DEG_1_BGSBodyPart()
{
    DEG_1_BGSBodyPart = DEG_TO_RAD_BGSBodyPart;
}
}   // namespace ns_init_DEG_1_BGSBodyPart

// @f4 0x1429d2b90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBodyPart[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBodyPart()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBodyPart, 0);
}

// @f4 0x1429d2ba0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBodyPart {
extern float fHk2BSScaleSC_BGSBodyPart;
extern float fBS2HkScaleSC_BGSBodyPart;

float init_bhkConvert_fBS2HkScaleSC_BGSBodyPart()
{
    fBS2HkScaleSC_BGSBodyPart = 1.0f / fHk2BSScaleSC_BGSBodyPart;
    return 1.0f / fHk2BSScaleSC_BGSBodyPart;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBodyPart

// @f4 0x1429d2bc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBodyPart {
extern float DEG_15_BGSBodyPart;
extern float fMaxAngleToConsiderForwardC_BGSBodyPart;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBodyPart()
{
    fMaxAngleToConsiderForwardC_BGSBodyPart = DEG_15_BGSBodyPart;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBodyPart

// @f4 0x1429d2be0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSBodyPart {
extern float DEG_1_BGSBodyPart;
extern float fSmallAngleS_BGSBodyPart;

void init_Movement_Constants_fSmallAngleS_BGSBodyPart()
{
    fSmallAngleS_BGSBodyPart = DEG_1_BGSBodyPart;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSBodyPart

// @f4 0x1429d2c00  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSBodyPart;
extern float fSmallAngleSpeedS_BGSBodyPart;

void init_Movement_Constants_fSmallAngleSpeedS_BGSBodyPart()
{
    fSmallAngleSpeedS_BGSBodyPart = DEG_1_BGSBodyPart;
}

// @f4 0x1429d2c20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBodyPart {
extern float fBS2HkScaleSC_BGSBodyPart;
extern float vBS2HkScaleSC_BGSBodyPart;
extern float vBS2HkScaleSC_m128_f32_1_BGSBodyPart;
extern float vBS2HkScaleSC_m128_f32_2_BGSBodyPart;

void init_bhkConvert_vBS2HkScaleSC_BGSBodyPart()
{
	vBS2HkScaleSC_BGSBodyPart = fBS2HkScaleSC_BGSBodyPart;
	vBS2HkScaleSC_m128_f32_1_BGSBodyPart = fBS2HkScaleSC_BGSBodyPart;
	vBS2HkScaleSC_m128_f32_2_BGSBodyPart = fBS2HkScaleSC_BGSBodyPart;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBodyPart

// @f4 0x1429d2c50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBodyPart {
extern float fHk2BSScaleSC_BGSBodyPart;
extern float vHk2BSScaleSC_BGSBodyPart;
extern float vHk2BSScaleSC_m128_f32_1_BGSBodyPart;
extern float vHk2BSScaleSC_m128_f32_2_BGSBodyPart;

void init_bhkConvert_vHk2BSScaleSC_BGSBodyPart()
{
	vHk2BSScaleSC_BGSBodyPart = fHk2BSScaleSC_BGSBodyPart;
	vHk2BSScaleSC_m128_f32_1_BGSBodyPart = fHk2BSScaleSC_BGSBodyPart;
	vHk2BSScaleSC_m128_f32_2_BGSBodyPart = fHk2BSScaleSC_BGSBodyPart;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBodyPart

// @f4 0x142b6d070
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6d100
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSBodyPart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BGSBodyPart;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_BGSBodyPart() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BGSBodyPart); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSBodyPart
