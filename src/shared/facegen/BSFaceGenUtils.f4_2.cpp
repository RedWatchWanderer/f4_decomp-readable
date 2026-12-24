// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"
#include <math.h>
#include <float.h>
#include <new>
#include <stdlib.h>
#include "TESForm.h"

// @f4 0x140689bb0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The game's 1/255 channel scale in .rdata. It is a constant of this unit: pointer stores cannot alias it.
static const float real_3b808081 = 1.0f / 255.0f;
extern unsigned S19_BSFaceGenUtils;
extern BSFixedString facegenName;
extern void atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName();

namespace BSResource {
struct FileID {
    unsigned uiFile, uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
    FileID& operator=(const FileID& rhs) {
        uint64_t key = rhs.Key();
        uiFile = unsigned(key);
        uiExt = unsigned(key >> 32);
        return *this;
    }
};
struct ID : FileID {
    unsigned uiDir;
    ID() : uiDir(0) {}
    explicit ID(const char*);
    ID& operator=(const ID& rhs) {
        uiDir = rhs.uiDir;
        FileID::operator=(rhs);
        return *this;
    }
    bool operator!=(const ID& rhs) const {
        bool equal = static_cast<unsigned char>((Key() == rhs.Key()) & (uiDir == rhs.uiDir)) != 0;
        return !equal;
    }
};
}
namespace BSTextureDB {
struct NameContext {
    explicit NameContext(const char*);
    ~NameContext();
    char cBuff[260];
    const char* pName;
};
bool ExistsIn(const BSResource::ID&);
}
class BSTextureSet;
class BGSTextureSet;
class BGSColorForm {
public:
    char formData[0x30];
    float fRemappingIndex;
    char conditions[12];
    unsigned uiFlags;
};
namespace BGSCharacterMorph { class Group; }
class TESRace {
public:
    struct FaceRelatedData {
        char tinting[16];
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        char presets[32];
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroupsA;
    };
    FaceRelatedData* GetFaceRelatedData(int sex) const { return pFaceRelatedData[sex]; }
    char raceData[0x698];
    FaceRelatedData* pFaceRelatedData[2];
    char bodyMorphs[16];
    struct { void* component; BSFixedString TextureName; } HairColorLookupTexture;
};
class TESActorBase {
public:
    char components[0x70];
    unsigned char iActorBaseFlags[4];
    char actorData[0x1b0 - 0x74];
};
class TESNPC : public TESActorBase {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };
    void* raceForm;
    TESRace* pFormRace;
    char npcData[0x88];
    HeadRelatedData* pHeadRelatedData;
};
namespace BGSCharacterTint {
namespace Template {
class Entry {
public:
    char templateData[0x18];
    int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
};
class Palette : public Entry {
public:
    BSFixedString cMaskTextureName;
};
class TextureSet : public Entry {
public:
    BSFixedString cDiffuseTextureName, cNormalTextureName, cSmoothSpecTextureName;
    int eDiffuseBlendOp;
};
}
class Entry {
public:
    virtual ~Entry();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual int GetType() const;
    Template::Entry* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
    float Value() const { return cTintingValue * 0.01f; }
};
class PaletteEntry : public Entry {
public:
    unsigned uiTintingColor;
};
}

namespace BSTextureArray {
class StaticTexture : public NiRefObject {
public:
    struct LoadDesc {
        BSResource::ID ID;
        unsigned uiIndex, uiPriority;
        bool bSuccess;
    };
    BSFixedString m_kName;
    char textureState[0x48];
    // Inherited texture methods occupy slots 2 through 40.
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual unsigned StartLoadSlices(LoadDesc*, unsigned);
};
class StaticTextureIndexed : public StaticTexture {
public:
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> ContainedIDs;
    StaticTextureIndexed(unsigned, unsigned, bool);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
}
template<> class NiPointer<BSTextureArray::StaticTextureIndexed> {
public:
    typedef BSTextureArray::StaticTextureIndexed Texture;
    Texture* m_pObject;
    Texture* operator->() const { return m_pObject; }
    void operator=(Texture* texture) {
        Texture* old = m_pObject;
        if (old != texture) {
            if (texture) texture->IncRefCount();
            m_pObject = texture;
            if (old) old->DecRefCount();
        }
    }
};
namespace BSFaceGenUtils {
class FaceGenData : public BSIntrusiveRefCounted {
public:
    NiPointer<BSTextureArray::StaticTextureIndexed> spTexturesA[4];
    void* HairLookupTexture;
    unsigned LayerCount, LRU[128], Stamp;
};
}
// The sex result indexes the two face records directly.
extern int TESActorBase_GetSex(TESActorBase const *self);
extern class BSTextureSet * BGSTextureSet_GetAsShaderTextureSet(BGSTextureSet *self);
// The third argument receives the texture ID for the numbered shader slot.
extern bool BSTextureSet_GetTextureFileID(BSTextureSet const *self, int aiType, void * arResult);
extern class BGSColorForm const * TESNPC_GetHairColor(TESNPC const *self);
// The palette pointer is the receiver and the blend operation selects a layer flag.
extern int BGSCharacterTint_Template_Palette_GetBlendOpForColor(void *self, unsigned int aColor, float aLookupValue);
// The request takes the address of the hair texture handle and discards the error code.
extern int BSTextureDB_Request_BSTextureDB(char const * apNameText, void * aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
// The two calls pass the captured variables as a single closure pointer.
extern void lambda_5f145208_operator_call(void* fillLayer);
extern int lambda_ba125011_operator_call(void* visitGroup, BGSCharacterMorph::Group* group);

namespace BSFaceGenUtils {
using BSResource::ID;

struct CustomizationBuffer {
    unsigned flags[128];
    struct Color {
        float r, g, b, a;
        Color(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
        __forceinline void Linearize() {
            r = powf(r, 2.2f);
            g = powf(g, 2.2f);
            b = powf(b, 2.2f);
        }
    };
    Color colors[128];
    float blend[128];
    unsigned textureIDs[4][128];
};
struct ResetLayer {
    ID* texIDA;
    const ID& nullID;
    __forceinline void operator()() const {
        for (int i = 0; i < 4; ++i) texIDA[i] = nullID;
    }
};
struct FillLayer {
    FaceGenData& arFaceGenData;
    ID* texIDA;
    ID (*layerTexIDA)[128];
    unsigned*& uitextureFlags;
    unsigned& layerCount;
};
struct VisitGroup {
    TESNPC& arNPC;
    ResetLayer& resetLayer;
    struct NameToID& nameToID;
    ID* texIDA;
    unsigned*& flags;
    unsigned& layerCount;
    float*& fblendMult;
    FillLayer& fillLayer;
};
struct IteratorBase { ~IteratorBase() {} };
struct GroupIterator : IteratorBase {
    BGSCharacterMorph::Group** current;
    explicit GroupIterator(BGSCharacterMorph::Group** p) : current(p) {}
    void operator++() { ++current; }
};
static __forceinline unsigned blendFlags(int op) {
    switch (op) {
    case 1: return 0x100;
    case 2: return 0x200;
    case 3: return 0x400;
    case 4: return 0x800;
    default: return 0x80;
    }
}
struct NameToID {
    __forceinline void operator()(const char* name, ID& id) const {
        if (!*name) {
            id = ID();
        } else {
            BSTextureDB::NameContext context(name);
            id = ID(context.pName);
        }
    }
};

// src: PC_PDB_2019 0x140689bb0
bool StartFaceCustomizationGenerationForNPC(TESNPC& arNPC,
    const BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>& arData,
    FaceGenData& arFaceGenData, void* apCustomizationBuffer, unsigned auiLoadingPriority, bool abForceMaxLayers) {
    using namespace BGSCharacterTint;
    using namespace BSTextureArray;
    ID nullID;
    if (++arFaceGenData.Stamp == 0)
        memset(arFaceGenData.LRU, 0, sizeof(arFaceGenData.LRU));
    unsigned layerCount = 0;
    bool success = true;
    ID texIDA[4], layerTexIDA[4][128];
    CustomizationBuffer* buffer = static_cast<CustomizationBuffer*>(apCustomizationBuffer);
    memset(buffer, 0, sizeof(*buffer));
    unsigned* flags = buffer->flags;
    CustomizationBuffer::Color* colors = buffer->colors;
    float* fblendMult = buffer->blend;
    // Texture indices immediately follow the layer weights.
    unsigned* uitextureFlags = reinterpret_cast<unsigned*>(fblendMult + _countof(buffer->blend));
    ResetLayer resetLayer = { texIDA, nullID };
    FillLayer fillLayer = { arFaceGenData, texIDA, layerTexIDA, uitextureFlags, layerCount };
    BGSTextureSet* details = arNPC.pHeadRelatedData ? arNPC.pHeadRelatedData->pFaceDetails : 0;
    if (!details) {
        TESRace* race = arNPC.pFormRace;
        TESRace::FaceRelatedData* face = race->GetFaceRelatedData(TESActorBase_GetSex(&arNPC));
        if (face) details = face->pDefaultFaceDetailsTextureSet;
    }
    if (details) {
        BSTextureSet* textures = BGSTextureSet_GetAsShaderTextureSet(details);
        if (textures) {
            resetLayer();
            ID id;
            if (BSTextureSet_GetTextureFileID(textures, 0, &id) && BSTextureDB::ExistsIn(id)) texIDA[1] = id;
            if (BSTextureSet_GetTextureFileID(textures, 1, &id) && BSTextureDB::ExistsIn(id)) texIDA[2] = id;
            if (BSTextureSet_GetTextureFileID(textures, 7, &id) && BSTextureDB::ExistsIn(id)) texIDA[3] = id;
            flags[layerCount] = 14;
            flags[layerCount] |= 0x80;
            if (arNPC.iActorBaseFlags[3] & 1) flags[layerCount] |= 0x40;
            fblendMult[layerCount] = 1.0f;
            lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
        }
    }
    NameToID nameToID;
    VisitGroup visit = { arNPC, resetLayer, nameToID, texIDA, flags, layerCount, fblendMult, fillLayer };
    TESRace* race = arNPC.pFormRace;
    TESRace::FaceRelatedData* face = race->GetFaceRelatedData(TESActorBase_GetSex(&arNPC));
    if (face && face->pMorphGroupsA) {
        const auto& groups = *face->pMorphGroupsA;
        typedef BGSCharacterMorph::Group** Cursor;
        Cursor first = 0;
        if (groups.size) first = static_cast<Cursor>(groups.data);
        GroupIterator it(first);
        Cursor end = !groups.size ? 0 : static_cast<Cursor>(groups.data) + groups.size;
        for (; it.current != end; ++it)
            if (lambda_ba125011_operator_call(&visit, *it.current) != 1) break;
    }
    for (int i = arData.size - 1; i >= 0; --i) {
        Entry* entry = static_cast<Entry**>(arData.data)[i];
        if (!entry || !(entry->Value() > 0.0f)) continue;
        switch (entry->GetType()) {
        case 2: {
            Template::TextureSet* set = static_cast<Template::TextureSet*>(entry->pTemplate);
            if (!set) break;
            resetLayer();
            fblendMult[layerCount] = entry->Value();
            ID id;
            nameToID(set->cDiffuseTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 2;
                flags[layerCount] |= blendFlags(set->eDiffuseBlendOp);
                if (set->eSlot == 23) {
                    flags[layerCount] |= 0x20;
                    const BGSColorForm* hair = TESNPC_GetHairColor(&arNPC);
                    float lookup = hair && (hair->uiFlags & 2) ? hair->fRemappingIndex : FLT_MAX;
                    CustomizationBuffer::Color hairColor(lookup, 0.0f, 0.0f, 0.0f);
                    colors[layerCount] = hairColor;
                }
                texIDA[1] = id;
            }
            nameToID(set->cNormalTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 4;
                texIDA[2] = id;
            }
            nameToID(set->cSmoothSpecTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 8;
                texIDA[3] = id;
            }
            lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
            break;
        }
        case 1: {
            Template::Palette* palette = static_cast<Template::Palette*>(entry->pTemplate);
            if (!palette) break;
            ID id;
            nameToID(palette->cMaskTextureName.QString(), id);
            if (!BSTextureDB::ExistsIn(id)) break;
            const float inv = real_3b808081;  // Normalize an eight-bit channel.
            resetLayer();
            texIDA[0] = id;
            flags[layerCount] |= 1;
            unsigned packed = static_cast<PaletteEntry*>(entry)->uiTintingColor;
            CustomizationBuffer::Color tint(
                (unsigned char)packed * inv,
                (unsigned char)((unsigned short)packed >> 8) * inv,
                (unsigned char)(packed >> 16) * inv,
                inv
            );
            tint.r = static_cast<unsigned char>(tint.r * 255.0f) * inv;
            tint.g = static_cast<unsigned char>(tint.g * 255.0f) * inv;
            tint.b = static_cast<unsigned char>(tint.b * 255.0f) * inv;
            tint.Linearize();
            colors[layerCount] = tint;
            flags[layerCount] |= 0x10;
            fblendMult[layerCount] = entry->Value();
            unsigned op = palette->eSlot == 12 ? 3 : BGSCharacterTint_Template_Palette_GetBlendOpForColor(palette, packed, entry->Value());
            unsigned blend;
            switch (op) {
            case 1: blend = 0x100; break;
            case 2: blend = 0x200; break;
            case 3: blend = 0x400; break;
            case 4: blend = 0x800; break;
            default: blend = 0x80; break;
            }
            flags[layerCount] |= blend;
            lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
            break;
        }
        }
    }
    // Find the first nonempty texture in each map.
    ID validIDA[4];
    for (unsigned uimapIndex = 0; uimapIndex < 4; ++uimapIndex) {
        bool found = false;
        for (unsigned i = 0; i < layerCount && !found; ++i) {
            const ID& id = layerTexIDA[uimapIndex][i];
            if (id != nullID) {
                validIDA[uimapIndex] = id;
                found = true;
            }
        }
    }
    MemoryManager::AutoScrapBuffer scratch(layerCount * sizeof(StaticTexture::LoadDesc), 8);
    StaticTexture::LoadDesc* loads = static_cast<StaticTexture::LoadDesc*>(scratch.pPtr);
    unsigned slices = abForceMaxLayers ? 128 : layerCount;
    for (unsigned uimapIndex = 0; uimapIndex < 4 && success; ++uimapIndex) {
        unsigned count = 0;
        for (unsigned i = 0; i < 128; ++i) {
            const ID& id = layerTexIDA[uimapIndex][i];
            if (id != nullID) {
                StaticTexture::LoadDesc& load = loads[count];
                load.ID = id;
                load.uiIndex = i;
                load.uiPriority = auiLoadingPriority;
                load.bSuccess = false;
                ++count;
            }
        }
        if (count) {
            auto& texture = arFaceGenData.spTexturesA[uimapIndex];
            if (!texture.m_pObject) {
                texture = new StaticTextureIndexed(slices, 1, uimapIndex == 1);
                // Initialize the shared texture name on first use.
                if (!(S19_BSFaceGenUtils & 1)) {
                    S19_BSFaceGenUtils |= 1;
                    new (&facegenName) BSFixedString("[FaceGen]");
                    atexit(atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName);
                }
                texture->m_kName = facegenName;
            }
            success = texture->StartLoadSlices(loads, count) == count;
        }
    }
    BSFixedString lookuptex(arNPC.pFormRace->HairColorLookupTexture.TextureName.QString());
    if (lookuptex.QLength())
        BSTextureDB_Request_BSTextureDB(lookuptex.QString(), &arFaceGenData.HairLookupTexture, true, false, 0, auiLoadingPriority, false, true, true);
    arFaceGenData.LayerCount = layerCount;
    return success;
}
}
}   // namespace ns_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14068b6e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_PrepareHeadPart {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESModel : public BaseFormComponent {
public:
    virtual const char *GetModel() const;
    BSFixedString cModel;
    char resources[32];
};
class TESModelTri : public TESModel {};
class TESTexture : public BaseFormComponent {
public:
    BSFixedString TextureName;
};
class BSLightingShaderProperty;
class BSShaderData {
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty *);
};
class BGSTextureSet {
public:
    enum TexType { Diffuse = 0 };
    TESTexture *GetTESTexture(TexType);
    char formAndBounds[0x78];
    BSFixedString cMaterialName;
    char texturesAndFiles[0xf0];
    BSShaderData MaterialData;
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString cFullName;
};
class BGSModelMaterialSwap : public TESModel {
public:
    char materialSwap[16];
};
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    char cFlags;
    int eType;
    char ExtraParts[24];
    BGSTextureSet *pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    char colorRaceAndConditions[24];
    BSFixedString cFormEditorID;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned>(cFlags) >> bit) & 1; }
};
struct FaceRelatedData {
    char faceData[0x60];
    BSFixedString WrinkleMapPath;
};
class TESRace : public TESForm {
public:
    char raceData[0x678];
    FaceRelatedData *pFaceRelatedData[2];
};
struct HeadRelatedData {
    void *pHairColor;
    void *pFacialHairColor;
    BGSTextureSet *pFaceDetails;
};
enum SEX : int;
class TESActorBase : public TESForm {
public:
    SEX GetSex() const;
};
class TESNPC : public TESActorBase {
public:
    BGSTextureSet *GetBodyTextureSet() const;
    char actorData[0x198];
    TESRace *race;
    char npcData[0x88];
    HeadRelatedData *headRelatedData;
    BGSTextureSet *GetFaceDetails() const { return headRelatedData ? headRelatedData->pFaceDetails : 0; }
};
extern int BSsprintf(char *, size_t, const char *, ...);
class NiObject : public NiRefObject {
public:
    virtual const void *GetRTTI() const;
    NiObject *Clone();
};
class NiExtraData;
class NiObjectNET : public NiObject {
public:
    NiExtraData *GetExtraData(const BSFixedString &) const;
    bool AddExtraData(NiExtraData *);
};
class NiAVObject : public NiObjectNET {};
namespace BSClothUtils {
void CacheCurrentAVObjectName(NiAVObject &);
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    void Release(T *p) {
        if (p)
            p->DecRefCount();
    }
    void Acquire(T *p) {
        if (p)
            p->IncRefCount();
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    ~NiPointer() { Release(m_pObject); }
    NiPointer &operator=(T *rhs) {
        if (m_pObject != rhs) {
            T *old = m_pObject;
            Acquire(rhs);
            m_pObject = rhs;
            Release(old);
        }
        return *this;
    }
};
class BSTriShape : public NiAVObject {
public:
    // The two segment accessors follow the inherited virtual slots.
    virtual void ObjectSlot3();
    virtual void ObjectSlot4();
    virtual void ObjectSlot5();
    virtual void ObjectSlot6();
    virtual void ObjectSlot7();
    virtual void ObjectSlot8();
    virtual void ObjectSlot9();
    virtual void ObjectSlot10();
    virtual void ObjectSlot11();
    virtual void ObjectSlot12();
    virtual void ObjectSlot13();
    virtual void ObjectSlot14();
    virtual void ObjectSlot15();
    virtual void ObjectSlot16();
    virtual void ObjectSlot17();
    virtual void ObjectSlot18();
    virtual void ObjectSlot19();
    virtual void ObjectSlot20();
    virtual void ObjectSlot21();
    virtual void ObjectSlot22();
    virtual void ObjectSlot23();
    virtual void ObjectSlot24();
    virtual void ObjectSlot25();
    virtual void ObjectSlot26();
    virtual void ObjectSlot27();
    virtual void ObjectSlot28();
    virtual void ObjectSlot29();
    virtual void ObjectSlot30();
    virtual void ObjectSlot31();
    virtual void ObjectSlot32();
    virtual void ObjectSlot33();
    virtual void ObjectSlot34();
    virtual void ObjectSlot35();
    virtual void ObjectSlot36();
    virtual void ObjectSlot37();
    virtual void ObjectSlot38();
    virtual void ObjectSlot39();
    virtual void ObjectSlot40();
    virtual void ObjectSlot41();
    virtual void ObjectSlot42();
    virtual void ObjectSlot43();
    virtual void ObjectSlot44();
    virtual void ObjectSlot45();
    virtual void ObjectSlot46();
    virtual void ObjectSlot47();
    virtual void ObjectSlot48();
    virtual void ObjectSlot49();
    virtual void ObjectSlot50();
    virtual void ObjectSlot51();
    virtual void ObjectSlot52();
    virtual void ObjectSlot53();
    virtual void ObjectSlot54();
    virtual void ObjectSlot55();
    virtual void ObjectSlot56();
    virtual void ObjectSlot57();
    virtual void ObjectSlot58();
    virtual NiObject *GetSegmentData();
    virtual void SetSegmentData(NiObject *);
    char geometry[0x128];
    BSLightingShaderProperty *shaderProperty;
};
class NiTexture : public NiObject {};
class BSLightingShaderProperty : public NiObject {
public:
    void SetDiffuseTexture(NiTexture *);
};
class BSFaceGenNiNode;
struct NodeMethods {
    void *nodeMethods[58];
    void (*AttachChild)(BSFaceGenNiNode *, BSTriShape *, bool);
};
class BSFaceGenNiNode {
public:
    NodeMethods *methods;
};
class BSFaceGenModelMeshData {
public:
    unsigned refCount;
    NiObjectNET *spModelRoot;
};
class BSFaceGenModel : public NiRefObject {
public:
    BSFaceGenModelMeshData *spMeshData;
    bool ApplyMorphToNewMesh(const BSFixedString &, TESModelTri *, NiPointer<BSTriShape> &, float);
};
class BSFaceGenManager {
public:
    void GetFaceGenModel(const char *, const char *, NiPointer<BSFaceGenModel> &, bool, bool, bool, const char *);
};
extern BSFaceGenManager *BSTSingletonSDMBase_pinstanceS_24;
extern BSFixedString BSClothExtraData_ExtraDataStr;
extern const char BSLightingShaderProperty_ms_RTTI[];
class TES {
public:
    void CreateTextureImage(const char *, NiPointer<NiTexture> &, bool, bool, bool);
};
extern TES *tes_2;
// The call passes the editor ID directly to the rvalue overload.
extern void NiObjectNET_SetName_NiObjectNET(NiObjectNET *, BSFixedString &&);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068b6e0
void PrepareHeadPart(BSFaceGenNiNode *apFaceNode, BGSHeadPart *apHeadPart, const TESNPC *apNPC, bool abChargen) {
    NiPointer<BSFaceGenModel> pmodelFG;
    NiPointer<NiTexture> sptexBase;
    NiPointer<BSTriShape> spshape;
    if (apHeadPart && apHeadPart->cModel.QLength() && apHeadPart->GetModel()) {
        TESModel &model = *apHeadPart;
        const char *wrinkle;
        bool face = apHeadPart->eType == 1;
        if (face) {
            TESRace *race = apNPC->race;
            FaceRelatedData *data = race->pFaceRelatedData[apNPC->GetSex()];
            if (data)
                wrinkle = data->WrinkleMapPath.QString();
            else
                wrinkle = 0;
        } else
            wrinkle = 0;
        if (abChargen) {
            TESModelTri *tri = &apHeadPart->MorphsA[1];
            const char *chargen = apHeadPart->ChargenModel.GetModel();
            BSFaceGenManager *manager = BSTSingletonSDMBase_pinstanceS_24;
            manager->GetFaceGenModel(chargen, tri->GetModel(), pmodelFG, true, false, face, wrinkle);
        }
        if (!pmodelFG) {
            BSFaceGenManager *manager = BSTSingletonSDMBase_pinstanceS_24;
            manager->GetFaceGenModel(model.GetModel(), apHeadPart->MorphsA[1].GetModel(), pmodelFG, true, false,
                                     face, wrinkle);
        }
        if (pmodelFG) {
            char sgenderMorphName[4096];
            TESRace *race = apNPC->race;
            const char *gender = apNPC->GetSex() == 0 ? "Male" : "Female";
            BSsprintf(sgenderMorphName, sizeof(sgenderMorphName), "%s%s", race->GetFormEditorID(), gender);
            BSFixedString strgenderMorph(sgenderMorphName);
            pmodelFG->ApplyMorphToNewMesh(strgenderMorph, &apHeadPart->MorphsA[2], spshape, 1.0f);
        }
        if (spshape) {
            NiObject *segment = spshape->GetSegmentData();
            if (segment) {
                spshape->SetSegmentData(segment->Clone());
            }
            BSFaceGenModelMeshData *data = pmodelFG->spMeshData;
            if (data && data->spModelRoot) {
                NiExtraData *extra = data->spModelRoot->GetExtraData(BSClothExtraData_ExtraDataStr);
                if (extra) {
                    BSClothUtils::CacheCurrentAVObjectName(*spshape);
                    spshape->AddExtraData(extra);
                }
            }
            NiObjectNET_SetName_NiObjectNET(spshape, static_cast<BSFixedString &&>(apHeadPart->cFormEditorID));
            BSLightingShaderProperty *prop = spshape->shaderProperty;
            if (prop && prop->GetRTTI() == BSLightingShaderProperty_ms_RTTI) {
                BGSTextureSet *set = 0;
                TESTexture *tex = 0;
                if (apHeadPart->eType == 1 && apNPC) {
                    set = apNPC->GetFaceDetails();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (apHeadPart->HasFlag(5) && apNPC) {
                    set = apNPC->GetBodyTextureSet();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (!set || !tex) {
                    set = apHeadPart->pTextureSet;
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (set) {
                    if (tex && tex->TextureName.QLength()) {
                        const char *name = tex->TextureName.QString();
                        tes_2->CreateTextureImage(name, sptexBase, false, false, true);
                        if (sptexBase)
                            prop->SetDiffuseTexture(sptexBase);
                    }
                    if (set->cMaterialName.QLength())
                        set->MaterialData.ApplyWetnessMaterialData(prop);
                }
            }
            apFaceNode->methods->AttachChild(apFaceNode, spshape, true);
            pmodelFG = 0;
            sptexBase = 0;
            spshape = 0;
        }
    }
}
} // namespace BSFaceGenUtils
}   // namespace ns_BSFaceGenUtils_PrepareHeadPart
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
