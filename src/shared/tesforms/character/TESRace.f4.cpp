// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1405fe110
namespace ns_TESRace_dtor {
class BSFixedString { public: const char* data; ~BSFixedString(); };
class BSFixedStringCS { public: const char* data; ~BSFixedStringCS(); };
class BaseFormComponent { public: virtual ~BaseFormComponent() {} };
class TESForm { public: virtual ~TESForm(); char formData[24]; };
class TESFullName : public BaseFormComponent { public: BSFixedStringCS cFullName; };
class TESDescription : public BaseFormComponent { public: char descriptionData[16]; };
class TESSpellList { public: virtual ~TESSpellList(); void* spellData; };
class BGSSkinForm : public BaseFormComponent { public: void* pSkin; };
class BGSBipedObjectForm { public: virtual ~BGSBipedObjectForm(); unsigned bipedObjectSlots; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase() {} };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual ~BGSKeywordForm();
    void** keywords;
    unsigned keywordCount;
};
class BGSAttackDataForm { public: virtual ~BGSAttackDataForm(); void* attackData; };
class BGSPropertySheet { public: virtual ~BGSPropertySheet(); void* properties; };
class BGSPreloadable : public BaseFormComponent {};
class TESModel { public: virtual ~TESModel(); char modelData[40]; };
class BGSTextureModel : public TESModel {};
class BGSBehaviorGraphModel : public TESModel {};
class BGSSoundTagComponent { public: virtual ~BGSSoundTagComponent(); };
class BGSAttachParentArray { public: virtual ~BGSAttachParentArray(); void* keywords; unsigned count; };
class TESTexture { public: virtual ~TESTexture(); const char* texture; };

extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray() {
        T* items = static_cast<T*>(this->data);
        if (items) {
            if (size) {
                size_t left = size;
                do {
                    items->~T();
                    ++items;
                } while (--left);
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct EquipSlotData;
template <> BSTArray<EquipSlotData>::~BSTArray();

struct MorphSliderTable;
extern void BSTScatterTableBase_dtor_TESRace(MorphSliderTable*);
struct MorphSliderTable {
    char tableData[40];
    ~MorphSliderTable() { BSTScatterTableBase_dtor_TESRace(this); }
};
struct MorphSlidersMap { void* allocatorState; MorphSliderTable table; };
struct RACE_DATA { char data[256]; };
class BGSMovementType;
namespace Movement { struct MaxSpeeds { float speeds[7][4]; }; }
class TESRace : public TESForm, public TESFullName, public TESDescription,
                public TESSpellList, public BGSSkinForm, public BGSBipedObjectForm,
                public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable {
public:
    struct MOVEMENT_SPEED_OVERRIDE { BGSMovementType* moveType; Movement::MaxSpeeds overrideData; };
    TESModel pSkeletonModel[2];
    TESModel pSkeletonChargenModel[2];
    RACE_DATA Data;
    float fClampFaceGeoValue, fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[2];
    BGSBehaviorGraphModel pBehaviorGraph[2];
    BSFixedString pRootBehaviorGraphName[2], pBehaviorGraphProjectName[2];
    class BGSVoiceType* pDefaultVoiceType[2];
    class BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    class BGSMaterialType* pBloodImpactMaterial;
    class BGSArtObject* pDismemberBlood;
    class BGSTextureSet *pMeatCapTextureSet, *pMeatCollarTextureSet;
    class BGSSoundDescriptorForm *pCorpseOpenSound, *pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    class ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData> EquipSlotArray;
    unsigned uiValidEquipTypes;
    class TESObjectWEAP* pUnarmedWeapon;
    TESRace *pMorphRace, *pArmorParentRace;
    class TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;
    BSTArray<BSFixedString> pPhonemeTargetsA;
    MorphSlidersMap MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    struct FaceRelatedData* pFaceRelatedData[2];
    struct BodyMorphData* pBodyMorphData[2];
    TESTexture HairColorLookupTexture, HairColorLookupTextureExt;
    virtual ~TESRace();
};
static_assert(sizeof(TESRace) == 0x6d8, "TESRace layout");
extern void TESRace_ClearData(TESRace* self);

// src: PC_PDB_2019 0x1405fe110
TESRace::~TESRace() {
    TESRace_ClearData(this);
}
}   // namespace ns_TESRace_dtor

// @f4 0x1406009e0
namespace ns_TESRace_InitItemImpl {
class TESForm {
public:
    virtual ~TESForm();
    char header[8];
    uint32_t flags, formID;
    uint16_t version;
    uint8_t type;
};
class BGSVoiceType : public TESForm {};
class BGSBodyPartData : public TESForm {};
class BGSSoundDescriptorForm : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSMovementType : public TESForm {};
class TESObjectWEAP : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSDebris : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class TESQuest : public TESForm {};
struct RecordFile;
struct FixedString { const char* text; };
class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
};
void BSFixedString_QLength(FixedString*);
void BSFixedString_ctor_void(FixedString*);
void BSFixedString_ctor_char(FixedString*, const char*);
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
void BSFixedString_operator_assign_BSFixedString_2(FixedString*, const BSFixedString&);
void BSFixedString_ctor_BSFixedString(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
void BSFixedString_operator_shl(FixedString*, const char*);
void FilePathUtilities_SplitPath(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FilePathUtilities_SplitExt(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FilePathUtilities_Join(const char*, const char*, FixedStringBuffer260*);
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
RecordFile* TESForm_GetFile(TESForm*, int);
void TESForm_AddCompileIndex(uint32_t*, RecordFile*);
TESForm* TESForm_GetFormByNumericID(uint32_t);

template <class T> struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    void Add(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t i = AddUninitialized(allocator, capacity, sizeof(T));
        if (i != uint32_t(-1)) {
            T* item = Items() + i;
            if (item) *item = value;
        }
    }
};
struct DamageEffects {
    BGSExplosion* explosion;
    BGSDebris* debris;
    BGSImpactDataSet* impacts;
    uint64_t settings;
};
struct Model;
struct ModelMethods { void* reserved[7]; const char* (*Path)(Model*); };
struct Model { ModelMethods* methods; char values[40]; };
class TESRace;
struct Component;
struct ComponentMethods { void* reserved[4]; void (*Link)(Component*, TESRace*); };
struct Component { ComponentMethods* methods; char fields[24]; };
struct FixedString;
void BSFixedString_ctor_void(FixedString*);
extern float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct FaceData {
    void* lists[10];
    float origin[3];
    FixedString name;
    FaceData() {
        for (unsigned i = 0; i < 10; ++i) lists[i] = 0;
        origin[0] = NiPoint3_ZERO_2;
        origin[1] = NiPoint3_ZERO_y;
        origin[2] = NiPoint3_ZERO_z;
        BSFixedString_ctor_void(&name);
    }
};
struct MorphPair { FixedString first,second; };
struct MorphMap;
struct MorphEntry {
    unsigned id; MorphPair* value; MorphEntry* next;
    void Set(unsigned key, MorphPair* pair, MorphEntry* link) { id=key; value=pair; next=link; }
};
struct MorphMap {
    unsigned state, capacity, freeCount, cursor;
    unsigned Size() const { return capacity - freeCount; }
    MorphEntry* sentinel; void* allocator; MorphEntry* entries;
};
struct MovementEntry { TESForm* movement; char values[112]; };
struct NamedSound { TESForm* sound; FixedString name; };
struct MorphGroup { char fields[32]; RaceArray<unsigned> indices; };

class TESRace : public TESForm {
public:
    char formData[0x60];
    char graphData[0x120];
    unsigned raceFlags;
    char fields1[0x34];
    unsigned raceFlags2;
    char fields2[0x2c];
    DamageEffects effects[3];
    BGSExplosion* deathExplosion;
    uint64_t effectsData;
    float defaultGraphValue;
    char fields3[0x6c];
    Model skeletons[2];
    char fields4[0x10];
    FixedString skeletonNames[2];
    BGSVoiceType* voices[2];
    BGSBodyPartData* bodyParts;
    char fields5[8];
    Component component;
    TESForm* material;
    BGSArtObject* bloodArt;
    BGSTextureSet* textures[2];
    BGSSoundDescriptorForm* sounds[2];
    FixedString slots[32];
    ActorValueInfo* slotValues[32];
    RaceArray<NamedSound> namedSounds;
    uint64_t soundData;
    TESObjectWEAP* weapon;
    TESRace* relatedRaces[2];
    TESQuest* quest;
    RaceArray<MovementEntry> movements;
    char fields6[0x20];
    MorphMap morphs;
    BGSMovementType* movementTypes[4];
    FaceData* faceData[2];
};
static_assert(offsetof(TESRace,voices)==0x368,"voice field");
static_assert(offsetof(TESRace,morphs)==0x650,"morph table");
void TESRace_FaceRelatedData_InitItem(FaceData*, TESRace*, unsigned);
void TESRace_FaceRelatedData_ValidateData(FaceData*, TESRace*, unsigned);
void TESRace_ReadFacialBoneRegions(TESRace*, unsigned);
void TESForm_SetInitialized(TESForm*, bool);
MorphPair* TESRace_CreateMorphSlider(TESRace*, unsigned);
MorphGroup* TESRace_GetMorphGroup(TESRace*, unsigned, FixedString*, bool);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned*, unsigned, unsigned);
void BSTScatterTableBase_Rehash_TESRace(MorphMap*);
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

inline TESForm* ResolveForm(TESRace* race, uint32_t id) {
    TESForm_AddCompileIndex(&id, TESForm_GetFile(race,-1));
    return TESForm_GetFormByNumericID(id);
}
inline TESForm* ResolveFormID(TESRace* race, uint32_t& id) {
    TESForm_AddCompileIndex(&id, TESForm_GetFile(race,-1));
    return TESForm_GetFormByNumericID(id);
}
template<class T> inline void Link(TESRace* race,T*& form, uint32_t& id) {
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (id) {
        TESForm_AddCompileIndex(&id,TESForm_GetFile(race,-1));
        form=dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
    }
}
template<class T> inline void LinkPointer(TESRace* race,T*& form) {
    if (form) form = dynamic_cast<T*>(ResolveForm(race,static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form))));
}
struct GraphID { uint64_t value; };
__declspec(align(16)) typedef __m128i LookupBounds;
struct GraphLookup {
    uint64_t state;
    void* first;
    void** tail;
    uint64_t count;
    LookupBounds bounds;
    void* current;
    unsigned index;
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct ScratchList;
void BSScrapArrayAllocator_Deallocate(ScratchList*);
struct ScratchList {
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;
    ScratchList() {
        allocator = 0; heap.data = 0; heap.capacity = 0;
        BSTArrayBase_ctor(&entries);
    }
    ~ScratchList() {
        if (heap.data) { BSScrapArrayAllocator_Deallocate(this); entries.size = 0; }
        BSTArrayBase_dtor(&entries);
    }
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSScrapArrayAllocator_Deallocate(ScratchList*);

void SubgraphIdentifier_ctor_void(GraphID*);
void BSTObjectArenaScrapAllocBase_ctor(GraphLookup*);
void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(GraphLookup*);
extern void* BSTSingletonSDMBase_pinstanceS_12;
bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(void*, unsigned, const int&, void*, const ScratchList&, bool, GraphID*, FixedString*, GraphLookup*);
const char* AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath();
FixedString* AnimationStanceDataSingleton_GetStanceDataTypeName();
struct OpenOptions {
    bool* available; FixedString type;
    OpenOptions(bool* flag, const FixedString* source) : available(flag) {
        BSFixedString_ctor_BSFixedString(&type, source);
        if (available) *available = false;
    }
};
struct GraphArchive;
void BShkbHkxDB_Demand(const char*, GraphArchive**, unsigned, OpenOptions*);
struct GraphProperty { unsigned id; char prefix[8]; float value; char rest[24]; };
struct GraphResource;
struct GraphMethods {
    void (*Destroy)(GraphResource*,unsigned);
    void* reserved[3];
    void (*Properties)(GraphResource*,unsigned,RaceArray<GraphProperty>*);
};
struct GraphResource { GraphMethods* methods; long references; };
bool AnimationStanceDataSingleton_GetStanceDataForSubgraph(GraphID*,GraphResource**);
unsigned GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(unsigned,unsigned);
void AnimationStanceNodeLocationData_NiPoint3_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(GraphArchive*);
struct ReleaseQueue { char data[24]; };
struct ResourceManager { char header[0x22700]; ReleaseQueue queues[32]; unsigned frame; };
extern ResourceManager* BSTSingletonSDMBase_pinstanceS;
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(ReleaseQueue*,GraphArchive*);

inline unsigned HashKey(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash,key,0);
    return hash;
}

void TESRace_InitItemImpl(TESRace* race) {
    if ((bool)((race->flags >> 3) & 1)) return;
    for (unsigned i=0;i<32;++i) BSFixedString_QLength(&race->slots[i]);
    uint32_t voice1ID, bodyID, materialID, movementID, entryID, soundID;
    LinkPointer(race,race->voices[0]);
    if (race->voices[1]) { voice1ID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->voices[1])); race->voices[1]=dynamic_cast<BGSVoiceType*>(ResolveFormID(race,voice1ID)); }
    if (race->bodyParts) {
        Link(race,race->bodyParts,bodyID);
    }
    if (race->material) {
        materialID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->material));
        TESForm* form=ResolveFormID(race,materialID);
        if (form && form->type==0x66) race->material=form;
        else race->material=0;
    }
    uint32_t assetID;
    Link(race,race->sounds[0],assetID);
    Link(race,race->sounds[1],assetID);
    Link(race,race->bloodArt,assetID);
    Link(race,race->textures[0],assetID);
    Link(race,race->textures[1],assetID);
    if (race->faceData[0]) {
        TESRace_FaceRelatedData_InitItem(race->faceData[0],race,0);
        TESRace_FaceRelatedData_ValidateData(race->faceData[0],race,0);
    }
    if (race->faceData[1]) {
        TESRace_FaceRelatedData_InitItem(race->faceData[1],race,1);
        TESRace_FaceRelatedData_ValidateData(race->faceData[1],race,1);
    }
    for (unsigned i=0;i<4;++i) {
        Link(race,race->movementTypes[i],movementID);
    }
    for (unsigned i=0, count=race->movements.size; i<count; ++i) {
        RaceArray<MovementEntry>& a=race->movements;
        entryID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].movement)); TESForm* f=ResolveFormID(race,entryID);
        if (f && f->type==0x83) a.Items()[i].movement=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            a.MoveItems(a.data,i,a.size-n,n,sizeof(MovementEntry));
            --a.size; --i; --count;
        }
    }
    for (unsigned i=0, count=race->namedSounds.size; i<count; ++i) {
        RaceArray<NamedSound>& a=race->namedSounds;
        soundID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].sound)); TESForm* f=ResolveFormID(race,soundID);
        if (f && f->type==0x7c) a.Items()[i].sound=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            BSFixedString_dtor(&a.Items()[i].name);
            a.MoveItems(a.data,i,a.size-n,n,sizeof(NamedSound));
            --a.size; --i; --count;
        }
    }
    uint32_t formID;
    Link(race,race->weapon,formID);
    for (unsigned sex=0;sex<2;++sex) {
        FixedStringBuffer260 directory,filename,stem,extension;
        int which = (bool)((race->raceFlags2 >> 9) & 1) ? 0 : (int)sex;
        Model& skeleton=race->skeletons[which];
        FilePathUtilities_SplitPath(skeleton.methods->Path(&skeleton),&directory,&filename);
        FilePathUtilities_SplitExt(filename.Get(),&stem,&extension);
        BSFixedString_operator_assign_BSFixedString_2(&race->skeletonNames[sex],BSFixedString(stem.Get()));
    }
    Link(race,race->relatedRaces[0],formID);
    Link(race,race->relatedRaces[1],formID);
    for (unsigned i=0;i<32;++i) Link(race,race->slotValues[i],formID);
    Link(race,race->effects[1].explosion,formID);
    Link(race,race->effects[1].debris,formID);
    Link(race,race->effects[1].impacts,formID);
    Link(race,race->effects[2].explosion,formID);
    Link(race,race->effects[2].debris,formID);
    Link(race,race->effects[2].impacts,formID);
    Link(race,race->effects[0].explosion,formID);
    Link(race,race->effects[0].debris,formID);
    Link(race,race->effects[0].impacts,formID);
    Link(race,race->deathExplosion,formID);
    MorphMap* map;
    if ((bool)((race->raceFlags >> 1) & 1) && (map = &race->morphs, map->Size() == 0)) {
        if (!race->faceData[0]) {
            if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,sizeof(FaceData),0,false);
            race->faceData[0] = storage ? new (storage) FaceData() : 0;
        }
        if (!race->faceData[1]) {
            if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,sizeof(FaceData),0,false);
            race->faceData[1] = storage ? new (storage) FaceData() : 0;
        }
        const char* names[18][2] = {
            {"NoseShort", "NoseLong"},
            {"NoseDown", "NoseUp"},
            {"JawUp", "JawDown"},
            {"JawNarrow", "JawWide"},
            {"JawBack", "JawForward"},
            {"CheeksDown", "CheeksUp"},
            {"CheeksIn", "CheeksOut"},
            {"EyesMoveDown", "EyesMoveUp"},
            {"EyesMoveIn", "EyesMoveOut"},
            {"BrowDown", "BrowUp"},
            {"BrowIn", "BrowOut"},
            {"BrowBack", "BrowForward"},
            {"LipMoveDown", "LipMoveUp"},
            {"LipMoveIn", "LipMoveOut"},
            {"ChinThin", "ChinWide"},
            {"ChinMoveUp", "ChinMoveDown"},
            {"Overbite", "Underbite"},
            {"EyesBack", "EyesForward"},
        };
        const char** name = &names[0][1];
        for (unsigned i=0; i<18; ++i, name += 2) {
            MorphPair* pair=TESRace_CreateMorphSlider(race,i);
            BSFixedString_operator_shl(&pair->first,name[-1]);
            BSFixedString_operator_shl(&pair->second,name[0]);
            unsigned bucket = HashKey(i);
            for (;;) {
                MorphEntry* entries = map->entries;
                if (entries) {
                    unsigned limit = map->capacity - 1;
                    uint64_t slot = bucket;
                    slot &= limit;
                    MorphEntry* head = &entries[slot];
                    if (!head->next) {
                        head->Set(i,pair,map->sentinel);
                        --map->freeCount;
                        goto inserted;
                    }
                    uint64_t again = bucket;
                    again &= limit;
                    MorphEntry* it=&entries[again];
                    unsigned mask = map->capacity - 1;
                    do {
                        if (it->id==i) { it->value=pair; goto inserted; }
                        it=it->next;
                    } while (it!=map->sentinel);
                    unsigned freeCount = map->freeCount;
                    MorphEntry* hole = 0;
                    if (freeCount) {
                        do {
                            map->cursor = (map->cursor - 1) & mask;
                            MorphEntry* candidate = &entries[map->cursor];
                            if (!candidate->next) hole = candidate;
                        } while (!hole);
                        map->freeCount = freeCount - 1;
                        unsigned prior = HashKey(head->id);
                        MorphEntry* leader = &entries[(uint64_t)prior & (map->capacity - 1)];
                        if (head==leader) {
                            hole->Set(i,pair,head->next);
                            head->next=hole;
                        } else {
                            while(leader->next!=head) leader=leader->next;
                            memcpy_s(hole,sizeof(*hole),head,sizeof(*head));
                            leader->next=hole;
                            head->Set(i,pair,map->sentinel);
                        }
                        goto inserted;
                    }
                }
                BSTScatterTableBase_Rehash_TESRace(map);
            }
        inserted:;
        }
        FixedString region;
        BSFixedString_ctor_void(&region);
        BSFixedString_operator_shl(&region,"Eyes");
        MorphGroup* maleEyes=TESRace_GetMorphGroup(race,0,&region,true);
        maleEyes->indices.Add(17);
        maleEyes->indices.Add(7);
        maleEyes->indices.Add(8);
        maleEyes->indices.Add(5);
        maleEyes->indices.Add(6);
        MorphGroup* femaleEyes=TESRace_GetMorphGroup(race,1,&region,true);
        femaleEyes->indices.Add(17);
        femaleEyes->indices.Add(7);
        femaleEyes->indices.Add(8);
        femaleEyes->indices.Add(5);
        femaleEyes->indices.Add(6);
        BSFixedString_operator_shl(&region,"Nose");
        MorphGroup* maleNose=TESRace_GetMorphGroup(race,0,&region,true);
        maleNose->indices.Add(1);
        maleNose->indices.Add(0);
        MorphGroup* femaleNose=TESRace_GetMorphGroup(race,1,&region,true);
        femaleNose->indices.Add(1);
        femaleNose->indices.Add(0);
        BSFixedString_operator_shl(&region,"Brow");
        MorphGroup* maleBrow=TESRace_GetMorphGroup(race,0,&region,true);
        maleBrow->indices.Add(11);
        maleBrow->indices.Add(9);
        maleBrow->indices.Add(10);
        MorphGroup* femaleBrow=TESRace_GetMorphGroup(race,1,&region,true);
        femaleBrow->indices.Add(11);
        femaleBrow->indices.Add(9);
        femaleBrow->indices.Add(10);
        BSFixedString_operator_shl(&region,"Lip");
        MorphGroup* maleLip=TESRace_GetMorphGroup(race,0,&region,true);
        maleLip->indices.Add(16);
        maleLip->indices.Add(15);
        maleLip->indices.Add(14);
        maleLip->indices.Add(4);
        maleLip->indices.Add(2);
        maleLip->indices.Add(3);
        maleLip->indices.Add(13);
        maleLip->indices.Add(12);
        MorphGroup* femaleLip=TESRace_GetMorphGroup(race,1,&region,true);
        femaleLip->indices.Add(16);
        femaleLip->indices.Add(15);
        femaleLip->indices.Add(14);
        femaleLip->indices.Add(4);
        femaleLip->indices.Add(2);
        femaleLip->indices.Add(3);
        femaleLip->indices.Add(13);
        femaleLip->indices.Add(12);
        BSFixedString_dtor(&region);
    }
    GraphID graph;
    SubgraphIdentifier_ctor_void(&graph);
    FixedString graphName;
    BSFixedString_ctor_void(&graphName);
    GraphLookup lookup;
    BSTObjectArenaScrapAllocBase_ctor(&lookup);
    lookup.first=0; lookup.tail=&lookup.first; lookup.count=0;
    lookup.bounds = _mm_setzero_si128(); lookup.current=0; lookup.index=0;
    char* graphData = race->graphData;
    bool found = BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_12, race->formID, 0, graphData, ScratchList(), false, &graph, &graphName, &lookup)
        || BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_12, race->formID, 1, graphData, ScratchList(), false, &graph, &graphName, &lookup);
    if (found) {
        FixedStringBuffer260 filename,path;
        FormatFixedString260(&filename,"%llu.txt",graph.value);
        const char* leaf=filename.Get();
        FilePathUtilities_Join(AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath(),leaf,&path);
        GraphArchive* archive=0;
        bool available=false;
        OpenOptions options(&available, AnimationStanceDataSingleton_GetStanceDataTypeName());
        BShkbHkxDB_Demand(path.Get(),&archive,0,&options);
        BSFixedString_dtor(&options.type);
        GraphResource* resource=0;
        if (AnimationStanceDataSingleton_GetStanceDataForSubgraph(&graph,&resource)) {
            RaceArray<GraphProperty> properties;
            BSTArrayHeapAllocator_ctor(&properties);
            BSTArrayBase_ctor(&properties);
            resource->methods->Properties(resource,0,&properties);
            unsigned key=GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(0,0);
            unsigned count=properties.size;
            GraphProperty* items=properties.Items();
            unsigned index=uint32_t(-1);
            for (unsigned i=0; i<count && index==uint32_t(-1); ++i)
                if (key==items[i].id) index=i;
            race->defaultGraphValue=index<uint32_t(-1) ? items[index].value : 0.0f;
            if (properties.data) {
                for (unsigned i=0; i<count; ++i) AnimationStanceNodeLocationData_NiPoint3_dtor(items[i].prefix);
                properties.Deallocate(); properties.size=0;
            }
            BSTArrayBase_dtor(&properties);
            BSTArrayHeapAllocator_dtor(&properties);
        }
        GraphResource* held=resource;
        if (held && !_InterlockedDecrement(&held->references)) held->methods->Destroy(held,1);
        GraphArchive* kept=archive;
        if (kept) {
            ResourceManager* manager=BSTSingletonSDMBase_pinstanceS;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(kept)) { const unsigned& previous=manager->frame+31; BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&manager->queues[previous%32],kept); }
        }
    }
    if ((bool)((race->raceFlags >> 1) & 1) && (bool)((race->raceFlags2 >> 18) & 1)) {
        TESRace_ReadFacialBoneRegions(race,0);
        TESRace_ReadFacialBoneRegions(race,1);
    }
    Link(race,race->quest,formID);
    race->component.methods->Link(&race->component,race);
    TESForm_SetInitialized(race,true);
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&lookup);
    BSFixedString_dtor(&graphName);
}
}   // namespace ns_TESRace_InitItemImpl

// @f4 0x140604040
namespace ns_TESRace_AddTintGroup {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Constructors of the shared array types (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

// src: PC_PDB_2019
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BGSCharacterTint {
namespace Template {

// A named set of template entries.  src: PC_PDB_2019 (class name)
class Group;

// All tint groups of a race.  src: PC_PDB_2019 (class name)
class Groups {
public:
    // src: PC_PDB_2019 0x1402a5c40
    Group* AddGroup(const char* name);

    BSTArray<Group*, BSTArrayHeapAllocator> groups;
};

}  // namespace Template
}  // namespace BGSCharacterTint

// src: PC_PDB_2019 (class name)
class TESRace {
public:
    // The face data of one sex.  src: PC_PDB_2019 (class name)
    struct FaceRelatedData {
        // src: PC_PDB_2019 0x14060c450
        FaceRelatedData();

        BGSCharacterTint::Template::Groups* tintingTemplate;  // src: reasoned name
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
    };

    BGSCharacterTint::Template::Group* AddTintGroup(SEX sex, const char* name);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    FaceRelatedData* faceRelatedData[2];  // src: reasoned name
};

// src: PC_PDB_2019 0x140604040
BGSCharacterTint::Template::Group* TESRace::AddTintGroup(SEX sex, const char* name)
{
    if (!faceRelatedData[sex]) {
        faceRelatedData[sex] = new (MemoryManager::Instance().Allocate(sizeof(FaceRelatedData), 0, false)) FaceRelatedData();
    }
    if (!faceRelatedData[sex]->tintingTemplate) {
        faceRelatedData[sex]->tintingTemplate = new (MemoryManager::Instance().Allocate(sizeof(BGSCharacterTint::Template::Groups), 0, false)) BGSCharacterTint::Template::Groups();
    }
    return faceRelatedData[sex]->tintingTemplate->AddGroup(name);
}
}   // namespace ns_TESRace_AddTintGroup

// @f4 0x140604b60
namespace ns_TESRace_RemoveFacialBoneRegion {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSFacialBoneRegion: its id at 0x88; name assumed)
class BGSFacialBoneRegion
{
public:
    char cData00[0x88];
    unsigned int uiID;   // 0x88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData: the facial bone regions at 0x40)
struct FaceRelatedData
{
    char cData00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;   // 0x40
};

// src: PC_PDB_2019 (TESRace: the face data of each sex at 0x698)
class TESRace
{
public:
    bool RemoveFacialBoneRegion(unsigned int auiID);

    char cData00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 0x698
};

// Removes the facial bone region with the id from the first sex that has it; whether one was removed.
// src: PC_PDB_2019 0x140604b60
bool TESRace::RemoveFacialBoneRegion(unsigned int auiID)
{
    bool bRemoved = false;
    for (unsigned int uiSex = 0; !bRemoved && uiSex < 2; ++uiSex)
    {
        FaceRelatedData* pData = pFaceRelatedData[uiSex];
        if (pData && pData->pFacialBoneRegions)
        {
            BSTArray<BGSFacialBoneRegion*>& rRegions = *pData->pFacialBoneRegions;
            BSTArrayIterator<BGSFacialBoneRegion*> it = rRegions.begin();
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            while (it != rRegions.end() && eResult == BSContainer::Continue)
            {
                bRemoved = (*it)->uiID == auiID;
                eResult = bRemoved ? BSContainer::Stop : BSContainer::Continue;
                if (bRemoved)
                    it = rRegions.RemoveAt(it);
                else
                    ++it;
            }
        }
    }
    return bRemoved;
}
}   // namespace ns_TESRace_RemoveFacialBoneRegion

// @f4 0x140604f90
namespace ns_TESRace_ImportBodyMorphBoneModifiers {
namespace Json {
enum ValueType { nullValue };
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType = nullValue) throw();
  Value(const Value &) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  Value &operator[](const char *) throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
extern bool ReadJSONFile(const char *, Json::Value &) throw();
extern int FormatTextBuffer(char *, size_t, const char *, ...) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *) throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
};
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();
static inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
template <class T> static inline T *Allocate() {
  return static_cast<T *>(
      MemoryManager_Allocate(GetMemoryManager(), sizeof(T), 0, false));
}
namespace BGSCharacterMorph {
struct BONE_MODIFIER_MIN_MAX {
  float minY, minZ, maxY, maxZ;
  BONE_MODIFIER_MIN_MAX(float y0, float z0, float y1, float z1)
      : minY(y0), minZ(z0), maxY(y1), maxZ(z1) {}
};
} // namespace BGSCharacterMorph
typedef BGSCharacterMorph::BONE_MODIFIER_MIN_MAX Modifier;
struct BoneEntry {
  BSFixedString key;
  Modifier *value;
  BoneEntry *next;
  BoneEntry(const BSFixedString &k, Modifier *v, BoneEntry *n)
      : key(k), value(v), next(n) {}
};
struct BoneTable;
extern void BSTScatterTableBase_Rehash_TESRace_3(BoneTable *) throw();
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, size_t, unsigned) throw();
struct BoneTable {
  unsigned policy, capacity, freeCount, lastFree;
  bool Empty() const { return capacity - freeCount == 0; }
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;
  explicit BoneTable(void *s)
      : capacity(0), freeCount(0), lastFree(0),
        sentinel(static_cast<BoneEntry *>(s)), entries(0) {}
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<size_t>(key.data), 0);
    return hash;
  }
  __forceinline bool Insert(BoneEntry *table, unsigned hash,
                            const BSFixedString &key, Modifier *value) {
    if (!table)
      return false;
    unsigned mask = capacity - 1;
    BoneEntry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      new (target) BoneEntry(key, value, sentinel);
      --freeCount;
      return true;
    }
    BoneEntry *slot = target;
    do {
      if (slot->key.data == key.data) {
        slot->value = value;
        return true;
      }
      slot = slot->next;
    } while (slot != sentinel);
    BoneEntry *fresh = 0;
    unsigned available = freeCount;
    if (!available)
      return false;
    while (!fresh) {
      lastFree = (lastFree - 1) & size_t(mask);
      if (!table[lastFree].next)
        fresh = &table[lastFree];
    }
    freeCount = available - 1;
    BoneEntry *home = &table[Hash(target->key) & (capacity - 1)];
    if (target == home) {
      new (fresh) BoneEntry(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      new (target) BoneEntry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void Set(const BSFixedString &key, Modifier *value) {
    unsigned hash = Hash(key);
    while (!Insert(entries, hash, key, value))
      BSTScatterTableBase_Rehash_TESRace_3(this);
  }
};
struct MorphMap {
  void *traits;
  BoneTable table;
  explicit MorphMap(void *end) : table(end) {}
};
extern char BSTScatterTableKernel_deadbeef_132, BSTScatterTableKernel_deadbeef_133;
enum SEX { male, female };
class TESRace;
struct ClearMap {
  TESRace *race;
  SEX &sex;
};
extern void lambda_f9b0a358_operator_call(const ClearMap *) throw();
extern const char *sexName[];
class TESRace {
public:
  struct BodyMorphData {
    MorphMap morphs, modifiers;
    BodyMorphData() : morphs(&BSTScatterTableKernel_deadbeef_132), modifiers(&BSTScatterTableKernel_deadbeef_133) {}
    ~BodyMorphData() throw();
  };
  struct Methods {
    void *formMethods[58];
    const char *(*GetEditorID)(const TESRace *);
  };
  Methods *methods;
  char formAndRaceData[0x6a0];
  BodyMorphData *pBodyMorphData[2];
  bool ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound);
};

static __forceinline Json::Value ReadBoneModifiers(TESRace *race, SEX &aeSex,
                                                   bool aClearIfNotFound,
                                                   bool &read, bool &imported) {
  ClearMap fnClearMap = {race, aeSex};
  if (aClearIfNotFound)
    lambda_f9b0a358_operator_call(&fnClearMap);
  imported = false;
  char cfile[260];
  FormatTextBuffer(
      cfile, sizeof(cfile),
      "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
      race->methods->GetEditorID(race), sexName[aeSex]);
  Json::Value kdata;
  read = ReadJSONFile(cfile, kdata);
  if (read)
    lambda_f9b0a358_operator_call(&fnClearMap);
  return kdata;
}

// src: PC_PDB_2019 0x140604f90
bool TESRace::ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound) {
  bool imported, read;
  Json::Value kdata =
      ReadBoneModifiers(this, aeSex, aClearIfNotFound, read, imported);
  if (read) {
    if (!pBodyMorphData[aeSex])
      pBodyMorphData[aeSex] = new (Allocate<BodyMorphData>()) BodyMorphData;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      Json::Value &entry = kdata[i];
      float minY = entry["miny"].asFloat();
      float minZ = entry["minz"].asFloat();
      float maxY = entry["maxy"].asFloat();
      float maxZ = entry["maxz"].asFloat();
      BSFixedString cbone(entry["bone"].asCString());
      Modifier *modifier =
          new (Allocate<Modifier>()) Modifier(minY, minZ, maxY, maxZ);
      pBodyMorphData[aeSex]->modifiers.table.Set(cbone, modifier);
    }
    imported = true;
  } else {
    BodyMorphData *data = pBodyMorphData[aeSex];
    if (data && data->morphs.table.Empty()) {
      data->~BodyMorphData();
      MemoryManager_Deallocate(GetMemoryManager(), data, false);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return imported;
}
}   // namespace ns_TESRace_ImportBodyMorphBoneModifiers

// @f4 0x1406054f0
namespace ns_TESRace_ImportBodyMorphBoneBaseScales {
enum SEX { Male, Female, SexCount };

namespace Json {
enum ValueType { nullValue };

class Value {
public:
    Value(ValueType type);
    ~Value();
    unsigned size() const;
    Value& operator[](unsigned index);
    const Value& operator[](const char* key) const;
    const char* asCString() const;
    float asFloat() const;

private:
    uint64_t value_;
    unsigned type_;
    void* comments_;
    size_t start_;
    size_t limit_;
};
}

class BSFixedString {
public:
    BSFixedString(const char* apText);
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    const char* pData;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned& arCRC, uint64_t auiData, unsigned auiSeed);
}

bool ReadJSONFile(const char* apFilename, Json::Value& arRoot);
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
const char* GetBodyMorphName(int aiRegion);

extern "C" {
extern const char* sexName[];
extern const char string_411[], string_158[], string_159[], string_161[], string_160[];
extern unsigned BSTScatterTableKernel_deadbeef_132, BSTScatterTableKernel_deadbeef_133;
void BSTScatterTableBase_Rehash_TESRace_4(void* apTable);
}

struct BoneBaseScales {
    struct Point3 {
        float x, y, z;
    };
    Point3 Scales[3];
};

template <class T>
struct StringMapEntry {
    StringMapEntry(const BSFixedString& arKey, T aValue, StringMapEntry* apNext) : Key(arKey), Value(aValue), pNext(apNext) {}

    BSFixedString Key;
    T Value;
    StringMapEntry* pNext;
};

template <class T>
struct StringTable {
    typedef StringMapEntry<T> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned auiHash, const BSFixedString& arKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[auiHash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == arKey.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    __forceinline bool Insert(Entry* apTable, unsigned auiHash, const BSFixedString& arKey, T aValue)
    {
        if (!apTable)
            return false;
        unsigned mask = uiSize - 1;
        Entry* entry = &apTable[auiHash & mask];
        if (!entry->pNext) {
            new (entry) Entry(arKey, aValue, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->Key.pData == arKey.pData) {
                current->Value = aValue;
                return true;
            }
            current = current->pNext;
        } while (current != pTerminator);
        unsigned freeCount = uiFree;
        Entry* freeEntry = 0;
        if (!freeCount)
            return false;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext)
                freeEntry = &apTable[uiLastFree];
        } while (!freeEntry);
        uiFree = freeCount - 1;

        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)entry->Key.pData, 0);
        Entry* home = &apTable[hash & (uiSize - 1)];
        if (entry == home) {
            new (freeEntry) Entry(arKey, aValue, entry->pNext);
            entry->pNext = freeEntry;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->pNext = freeEntry;
            new (entry) Entry(arKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned uiPad;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
    void* pAllocator;
    Entry* pTable;
};

template <class T, unsigned* SENTINEL>
struct StringMap : StringTable<T> {
    typedef StringTable<T> Table;

    static unsigned CalculateHash(const BSFixedString& arKey)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    StringMap()
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = reinterpret_cast<typename Table::Entry*>(SENTINEL);
        this->pTable = 0;
    }

    __forceinline bool GetAt(const BSFixedString& arKey, T& arValue) const
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        const typename Table::Entry* entry = Table::GetAt(this->pTable, hash, arKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->Value;
        return found;
    }
    __forceinline void SetAt(const BSFixedString& arKey, T aValue)
    {
        unsigned hash = CalculateHash(arKey);
        while (!this->Insert(this->pTable, hash, arKey, aValue))
            BSTScatterTableBase_Rehash_TESRace_4(static_cast<Table*>(this));
    }
    bool Empty() const { return this->uiSize - this->uiFree == 0; }
};

struct HashMapHeader {
    uint64_t uiPad;
};

template <class T, unsigned* SENTINEL>
struct HashMap : HashMapHeader, StringMap<T, SENTINEL> {
};

class TESRace {
public:
    struct BodyMorphData {
        ~BodyMorphData();

        HashMap<BoneBaseScales*, &BSTScatterTableKernel_deadbeef_132> BoneBaseScalesMap;
        HashMap<void*, &BSTScatterTableKernel_deadbeef_133> BoneModifiersMap;
    };

    struct ClearMapFunctor {
        TESRace* pRace;
        SEX* peSex;
    };

    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual void VirtualSlots51();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual const char* GetFormEditorID() const;

    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, int aeComponent, char* apBuffer, size_t auiBufferSize) const
    {
        FormatTextBuffer(apBuffer, auiBufferSize, string_411, GetFormEditorID(), sexName[aeSex], GetBodyMorphName(aeComponent));
    }
    bool ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound);

    unsigned char OtherFormData[0x6a0];
    BodyMorphData* pBodyMorphData[SexCount];
};

extern "C" void lambda_310336ca_operator_call(TESRace::ClearMapFunctor* apFunctor);

// src: PC_PDB_2019 0x1406054f0
bool TESRace::ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound)
{
    char cfile[260];
    ClearMapFunctor fnClearMap = { this, &aeSex };
    bool bCleared = aClearIfNotFound;
    if (bCleared)
        lambda_310336ca_operator_call(&fnClearMap);

    bool bImported = false;
    for (unsigned region = 0; region < 3; ++region) {
        GetBodyMorphBoneBaseScalesFilename(aeSex, region, cfile, sizeof(cfile));
        Json::Value kdata(Json::nullValue);
        if (ReadJSONFile(cfile, kdata)) {
            if (!bCleared) {
                lambda_310336ca_operator_call(&fnClearMap);
                bCleared = true;
            }
            if (!pBodyMorphData[aeSex]) {
                void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BodyMorphData), 0, false);
                pBodyMorphData[aeSex] = memory ? new (memory) BodyMorphData : 0;
            }
            for (unsigned bone = 0; bone < kdata.size(); ++bone) {
                const Json::Value& kentry = kdata[bone];
                BSFixedString cbone(kentry[string_158].asCString());
                BoneBaseScales* pScales;
                if (!pBodyMorphData[aeSex]->BoneBaseScalesMap.GetAt(cbone, pScales)) {

                    pScales = static_cast<BoneBaseScales*>(MemoryManager::GetSingleton().Allocate(sizeof(BoneBaseScales), 0, false));
                    pBodyMorphData[aeSex]->BoneBaseScalesMap.SetAt(cbone, pScales);
                }
                const Json::Value& kscale = kentry[string_159];
                pScales->Scales[region].x = 1.0f;
                pScales->Scales[region].y = kscale[string_161].asFloat();
                pScales->Scales[region].z = kscale[string_160].asFloat();
            }
            bImported = true;
        } else {
            BodyMorphData* pData = pBodyMorphData[aeSex];
            if (pData && pData->BoneModifiersMap.Empty() && pData->BoneBaseScalesMap.Empty()) {
                pData->~BodyMorphData();
                MemoryManager::GetSingleton().Deallocate(pData, false);
                pBodyMorphData[aeSex] = 0;
            }
        }
    }
    return bImported;
}
}   // namespace ns_TESRace_ImportBodyMorphBoneBaseScales

// @f4 0x140607030
namespace ns_TESRace_FaceRelatedData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

struct HeapObject {
    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
};

extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void operator delete(void* block) { HeapObject::operator delete(block); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BGSCharacterTint { namespace Template {
struct Groups : HeapObject {
    void BGSCharacterTint_Template_Groups_dtor();
    ~Groups() { BGSCharacterTint_Template_Groups_dtor(); }
};
}}
class BGSTextureSet;
class TESNPC;
class BGSColorForm;
class BGSHeadPart;
namespace BGSCharacterMorph { class Group; class FacialBoneRegion; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class TESRace {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegionsA;
        BGSCharacterMorph::FacialBoneRegion* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;
        ~FaceRelatedData();
    };
};

// src: PC_PDB_2019 0x140607030
TESRace::FaceRelatedData::~FaceRelatedData() {
    delete pTintingTemplate;
    delete pFaceDetailsTextureSetsA;
    delete pPresetNPCsA;
    delete pAvailableHairColorsA;
    delete pHeadPartsA;
    delete pMorphGroupsA;
    delete pFacialBoneRegionsA;
}
}   // namespace ns_TESRace_FaceRelatedData_dtor

// @f4 0x140609120
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add_char {
// Appends a BSFixedString built from a C string to an owner's string array and returns the new element's index.

class BSFixedString
{
public:
    BSFixedString(const char* a_string);

    void* data;
};

struct FixedStringArrayOwner
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayHeapAllocator stringsAllocator;
    BSTArrayBase strings;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(FixedStringArrayOwner* a_owner);

int BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add_char(FixedStringArrayOwner* a_owner, const char* a_string)
{
    void* slot = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(a_owner);
    new (slot) BSFixedString(a_string);
    return a_owner->strings.size - 1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add_char

// @f4 0x14060c2a0
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESRace, 17, 50, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 17 (0x11); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESRace;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14060c2a0 {
public:
    IFormFactory_14060c2a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14060c2a0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14060c2a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14060c2a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14060c2a0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESRace, 17, 50, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_ctor

// @f4 0x14060d390
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_dtor {
// The destructor of ConcreteFormFactory<TESRace, 17>: clears the factory slot of form type 17 (0x11), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESRace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESRace_17_50_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESRace_17_50_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESRace, 17>::ConcreteObjectFormFactory_TESRace_17_50_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_dtor

// @f4 0x1429d7c80
namespace ns_init_fDefaultActionPoints {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace ns_init_fDefaultActionPoints

// @f4 0x1429d7cf0
namespace ns_init_fDefaultHealth {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace ns_init_fDefaultHealth

// @f4 0x1429d7d60
namespace ns_init_fDefaultMass {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace ns_init_fDefaultMass

// @f4 0x1429d7dd0
namespace ns_init_fDefaultStamina {
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
}   // namespace ns_init_fDefaultStamina

// @f4 0x142b6f5b0
namespace ns_atexit_fDefaultActionPoints {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace ns_atexit_fDefaultActionPoints

// @f4 0x142b6f5f0
namespace ns_atexit_fDefaultHealth {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace ns_atexit_fDefaultHealth

// @f4 0x142b6f630
namespace ns_atexit_fDefaultMass {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace ns_atexit_fDefaultMass

// @f4 0x142b6f670
namespace ns_atexit_fDefaultStamina {
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
}   // namespace ns_atexit_fDefaultStamina

// @f4 0x142b6f6b0
namespace ns_atexit_sRaceFactory {
// Destroys the global ConcreteFormFactory<TESRace, 17>: clears the factory slot of form type 17 (0x11), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESRace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESRace (form type 17).
extern ConcreteFormFactory<TESRace, 17> sRaceFactory;

// Destroys the global factory at shutdown.
void atexit_sRaceFactory()
{
    sRaceFactory.ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sRaceFactory
