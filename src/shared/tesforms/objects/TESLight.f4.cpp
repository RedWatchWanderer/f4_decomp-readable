// Functions of shared/tesforms/objects/TESLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14031fa70
namespace ns_TESObjectLIGH_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};


// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's message icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMessageIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    uint8_t pad08[0x10];
};
// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's value.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESValueForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESValueForm();
    virtual ~TESValueForm();
    uint8_t pad08[0x8];
};
// A form's equip slot.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};
class BGSSoundDescriptorForm;
class BGSLensFlare;
class BGSGodRays;

// A light.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon,
                      public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm, public BGSEquipType,
                      public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectLIGH();
    virtual ~TESObjectLIGH();

    // The light's data record.  src: PC_PDB_2019 (struct name); fields src: modding community (CommonLibF4);
    // alignment src: reasoned (the game clears it 8 bytes at a time)
    struct __declspec(align(8)) OBJ_LIGH {
        int32_t time;
        uint32_t radius;
        uint32_t color;
        uint32_t flags;
        float falloffExponent;
        float fov;                        // +14
        float nearDistance;               // +18
        float flickerPeriod;
        float flickerIntensityAmplitude;
        float flickerMovementAmplitude;
        float constant;                   // +28
        float scalar;                     // +2C
        float exponent;                   // +30
        float godRaysNearClip;            // +34
    };

    OBJ_LIGH data;                // +148
    float fFade;                  // +180
    uint32_t pad184;
    BGSSoundDescriptorForm* pSound;   // +188
    TESTexture kGoboTexture;      // +190
    NiColor EmittanceColor;       // +1A0
    BGSLensFlare* pLensFlare;     // +1B0
    BGSGodRays* pGodRays;         // +1B8
};

// Builds an empty light with the default light data.
// src: PC_PDB_2019 0x14031fa70
TESObjectLIGH::TESObjectLIGH()
{
    formType = 0x22;
    pSound = 0;
    memset(&data, 0, sizeof(data));
    data.nearDistance = 0.001f;
    fFade = 1.0f;
    data.fov = 90.0f;
    data.constant = 0.0f;
    data.scalar = 1.0f;
    data.exponent = 2.0f;
    data.godRaysNearClip = 10.0f;
    pLensFlare = 0;
    pGodRays = 0;
}
}   // namespace ns_TESObjectLIGH_ctor

// @f4 0x140320580
namespace ns_TESObjectLIGH_Clone3D {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    void* pData;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float x;
    float y;
    float z;
};

class NiRefObject
{
public:
    virtual void Unk000();
    virtual void DeleteThis();
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};

template<class T> class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class S> struct BSTScatterTableEntry;
template<class E> struct BSTScatterTableHeapAllocator;
template<class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;

template<class Traits> class BSTScatterTableBase
{
public:
    BSTScatterTableBase(void* apSentinel) : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(apSentinel), pTable(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad18;
    void* pTable;
};

struct BSTScatterTablePad
{
    uint64_t uiPad;
};

template<class Traits> class BSTHashMap_140320580 : public BSTScatterTablePad, public BSTScatterTableBase<Traits>
{
public:
    BSTHashMap_140320580(void* apSentinel) : BSTScatterTableBase<Traits>(apSentinel) {}
};

class NiObject;

typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject*, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;

extern uint32_t NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess
{
public:
    NiCloningProcess(float afScale)
        : m_kCloneMap(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(&BSTScatterTableKernel_deadbeef_NiObject_bool_256),
          m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { m_kScale.z = afScale; m_kScale.y = afScale; m_kScale.x = afScale; }
    BSTHashMap_140320580<CloneMapTraits> m_kCloneMap;
    BSTHashMap_140320580<ProcessMapTraits> m_kProcessMap;
    uint32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual NiNode* IsNode();
    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiObjectNET : public NiObject
{
public:
    void NiObjectNET_SetName_2(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName_2(arName); }
    uint8_t unk10[0xf8];
};

inline bool Bit_140320580(uint64_t f, int n) { return (f >> n) & 1; }

class NiAVObject : public NiObjectNET
{
public:
    NiNode* AsNode() { return Bit_140320580(m_uFlags, 14) ? IsNode() : 0; }
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
};

enum ENUM_LOD_MULT { LOD_MULT_0 };

class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    void SetLODMultType(ENUM_LOD_MULT aeType);
    uint8_t unk110[0xb0];
};

class TESObjectREFR
{
public:
    float GetScale() const;
};

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool IsPowered(TESObjectREFR& arRef);
}

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abFlag);
};

class NiLight;
class BSLight;

class TESObjectLIGH
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* GetFormEditorID();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual NiAVObject* Create3D(TESObjectREFR* apRequester);
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    NiLight* GenDynamic(TESObjectREFR* apRef, NiAVObject* apObject, bool abA, bool abB, bool abC, NiPointer<BSLight>* apLight, float afValue, bool abD);
    uint8_t unk008[0x68];
    BSFixedString cModel;
    uint8_t unk078[0xdc];
    uint32_t uiFlags;
    const BSFixedString& GetModelString() const { return cModel; }
};

// src: PC_PDB_2019 0x140320580 (Shared/TESForms/Objects/TESLight.cpp)
void TESObjectLIGH::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);
    arsp3d = 0;
    NiAVObject* p = Create3D(apRequester);
    NiPointer<NiAVObject> sp3D = p;
    if (p)
    {

        if (!cModel.QLength())
        {
            arsp3d = sp3D->AsNode();
            NiAVObject* p3D = arsp3d;
            if (p3D)
                p3D->SetName(BSFixedString(GetFormEditorID()));
        }
        float fScale = 1.0f;
        if (apRequester)
            fScale = apRequester->GetScale();
        NiCloningProcess cloneData(fScale);
        if (cModel.QLength())
        {
            arsp3d = static_cast<NiAVObject*>(sp3D->Clone(cloneData));
        }
        else if (!arsp3d)
        {
            BSFadeNode* pNode = new BSFadeNode;
            arsp3d = pNode;
            pNode->SetLODMultType(static_cast<ENUM_LOD_MULT>(10));
        }
        bool bGen = true;
        if (apRequester && Workshop::IsWorkshopItem(*apRequester))
            bGen = Workshop::IsPowered(*apRequester);
        else
            BGSOpenCloseForm::SetOpenState(apRequester, Bit_140320580(uiFlags, 5), true);
        if (bGen)
            GenDynamic(apRequester, arsp3d, false, false, false, 0, 0.0f, false);
    }
}
}   // namespace ns_TESObjectLIGH_Clone3D

// @f4 0x1403208c0
namespace ns_TESObjectLIGH_UnClone3D {
// src: modding community (TESObjectLIGH::UnClone3D, reconstructed 1.10.984 PDB, paired by vtable slot)
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    virtual ~TESObjectLIGH();
    virtual void UnClone3D(TESObjectREFR* reference);
};

void TESObject_ClearRequesterHandle(TESObjectLIGH* object, TESObjectREFR* reference);   // the base class's UnClone3D

void TESObjectLIGH::UnClone3D(TESObjectREFR* reference)
{
    MemoryContextScope scope(0x64);
    TESObject_ClearRequesterHandle(this, reference);
}
}   // namespace ns_TESObjectLIGH_UnClone3D

// @f4 0x140321bf0
namespace ns_TESObjectLIGH_LoadGraphics {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

struct TESObjectREFR;  // src: PDB 1.10.155

// NiNode vtable order, only the slots this function calls are named.  // src: PDB 1.10.155
struct NiNode
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual NiNode* IsNode_2() { return nullptr; }  // slot 4, +0x20
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void AttachChild(NiNode* child, bool firstAvail) {}  // slot 58, +0x1d0
};

// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
};

// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    virtual const char* GetModel() { return nullptr; }  // slot 7, +0x38

    const char* cModel;         // BSFixedString
    void* pTextures;
    void* pMaterials;
    void* pAddons;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155
struct BGSModelMaterialSwap : TESModel
{
    void* pSwapForm;                // 0x30
    float fColorRemappingIndex;     // 0x38
};

// Stand-in for TESBoundAnimObject and the rest of the primary base chain; the
// BGSModelMaterialSwap base sits at +0x68.  // src: PDB 1.10.155
struct TESBoundAnimObject
{
    virtual void v00() {}
    char pad[0x60];
};

// TESObjectLIGH  // src: PDB 1.10.155
struct TESObjectLIGH : TESBoundAnimObject, BGSModelMaterialSwap
{
    NiNode* LoadGraphics(TESObjectREFR* apRef);
};

NiNode* TESObject_LoadGraphics(TESObjectLIGH* self, TESObjectREFR* apRef);  // TESObject::LoadGraphics  // src: PDB 1.10.155
NiNode* NiNode_ctor(NiNode* self, unsigned int numChildren);     // NiNode::NiNode  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);             // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Saves the thread-local tag on construction and restores it on destruction.  // src: PDB 1.10.155
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x64; }
    ~Marker() { etMemContextS = saved; }
};

// Loads the light's model graph; an empty model name yields a bare root node.  // src: PDB 1.10.155
NiNode* TESObjectLIGH::LoadGraphics(TESObjectREFR* apRef)
{
    Marker marker;

    NiNode* graphics;
    NiNode* result;
    if (strlen(GetModel()) != 0)
    {
        graphics = TESObject_LoadGraphics(this, apRef);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, true);
        if (memory != nullptr)
            graphics = NiNode_ctor((NiNode*)memory, 0);
        else
        {
            result = nullptr;
            goto done;
        }
    }

    if (graphics != nullptr && graphics->IsNode_2() == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, true);
        NiNode* wrapper;
        if (memory != nullptr)
            wrapper = NiNode_ctor((NiNode*)memory, 0);
        else
            wrapper = nullptr;
        wrapper->AttachChild(graphics, true);
        result = wrapper;
    }
    else
    {
        result = graphics;
    }

done:
    return result;
}
}   // namespace ns_TESObjectLIGH_LoadGraphics

// @f4 0x140322320
namespace ns_FindLight {
class NiNode;
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI NiLight_ms_RTTI;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiLight : public NiAVObject {};

// src: PC_PDB_2019 0x140322320
NiLight* FindLight(NiNode* apNode)
{
    NiLight* light = 0;
    if (!apNode)
        return 0;
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize && !light; ++i)
    {
        NiAVObject* child = apNode->m_kChildren.m_pBase[i];
        if (child)
        {
            NiPointer<NiAVObject> keepAlive(child);
            if (child->IsNode())
                light = FindLight(static_cast<NiNode*>(child));
            else
            {
                for (const NiRTTI* type = child->GetRTTI(); type; type = type->m_pkBaseRTTI)
                    if (type == &NiLight_ms_RTTI)
                        return static_cast<NiLight*>(child);
            }
        }
    }
    return light;
}
}   // namespace ns_FindLight

// @f4 0x140322c10
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 34 (0x22); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectLIGH;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_ctor

// @f4 0x140322d20
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor {
// The destructor of ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectLIGH;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectLIGH, 34>::ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor

// @f4 0x1429c4730
namespace ns_init_bUseConstant {
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
}   // namespace ns_init_bUseConstant

// @f4 0x1429c4790
namespace ns_init_bUseLinear {
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
}   // namespace ns_init_bUseLinear

// @f4 0x1429c47f0
namespace ns_init_bUseQuadratic {
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);
}   // namespace ns_init_bUseQuadratic

// @f4 0x142b645f0
namespace ns_atexit_bUseConstant {
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
}   // namespace ns_atexit_bUseConstant

// @f4 0x142b64630
namespace ns_atexit_bUseLinear {
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
}   // namespace ns_atexit_bUseLinear

// @f4 0x142b64670
namespace ns_atexit_bUseQuadratic {
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);
}   // namespace ns_atexit_bUseQuadratic

// @f4 0x142b646b0
namespace ns_atexit_sLightFactory {
// Destroys the global ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectLIGH;  // src: RTTI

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

// The global factory for TESObjectLIGH (form type 34).
extern ConcreteFormFactory<TESObjectLIGH, 34> sLightFactory;

// Destroys the global factory at shutdown.
void atexit_sLightFactory()
{
    sLightFactory.ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLightFactory
