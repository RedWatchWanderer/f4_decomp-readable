// Functions of shared/tesforms/objects/BGSExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1402ed140
namespace ns_BGSExplosion_ctor {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    uint64_t SourceFiles;          // 08
    uint32_t iFormFlags;           // 10
    uint32_t iFormID;              // 14
    uint16_t sInGameFormFlags;     // 18
    uint8_t cFormType;             // 1a
};

class TESBoundObject : public TESForm {
public:
    TESBoundObject();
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

class BGSLocalizedString {
public:
    BGSLocalizedString();
    void* pData;
};

class TESFullName : public BaseFormComponent {
public:
    TESFullName() {}
    BGSLocalizedString sFullName;   // 08
};

class TESModel : public BaseFormComponent {
public:
    TESModel();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESEnchantableForm : public BaseFormComponent {
public:
    TESEnchantableForm();
    uint64_t pFormEnchanting;       // 08
    uint16_t usAmountofEnchantment; // 10
};

class BGSPreloadable : public BaseFormComponent {
public:
    BGSPreloadable() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent {
public:
    TESImageSpaceModifiableForm();
    uint64_t pFormImageSpaceModifying;   // 08
};

class TESObjectLIGH;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSProjectile;

struct BGSExplosionData {
    BGSExplosionData()
        { Clear(); }
    void Clear() {
        pLight = 0;
        pSound1 = 0;
        pSound2 = 0;
        pImpactDataSet = 0;
        pImpactPlacedObject = 0;
        fForce = 0;
        fDamage = 0;
        fInnerRadius = 0;
        fOuterRadius = 0;
        fImageSpaceRadius = 0;
        fVerticalOffsetMult = 0;
        uiFlags = 0;
        pSpawnProjectile = 0;
        eSoundLevel = 1;
        ProjectileVector = NiPoint3_ZERO_2;
        fProjectileSpread = 0;
        uiProjectileCount = 0;
        fPlacedObjectAutoFadeDelay = 0;
        uiStagger = 0;
    }
    TESObjectLIGH* pLight;                  // 00
    BGSSoundDescriptorForm* pSound1;        // 08
    BGSSoundDescriptorForm* pSound2;        // 10
    BGSImpactDataSet* pImpactDataSet;       // 18
    TESBoundObject* pImpactPlacedObject;    // 20
    BGSProjectile* pSpawnProjectile;        // 28
    NiPoint3 ProjectileVector;              // 30
    float fProjectileSpread;                // 3c
    uint32_t uiProjectileCount;             // 40
    float fForce;                           // 44
    float fDamage;                          // 48
    float fInnerRadius;                     // 4c
    float fOuterRadius;                     // 50
    float fImageSpaceRadius;                // 54
    float fVerticalOffsetMult;              // 58
    uint32_t uiFlags;                       // 5c
    uint32_t eSoundLevel;                   // 60
    float fPlacedObjectAutoFadeDelay;       // 64
    uint32_t uiStagger;                     // 68
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm, public BGSPreloadable, public TESImageSpaceModifiableForm {
public:
    BGSExplosion();
    ~BGSExplosion();
    BGSExplosionData Data;   // d8
};

// src: PC_PDB_2019 0x1402ed140
BGSExplosion::BGSExplosion() {
    cFormType = 0x5a;
    Data.Clear();
    usAmountofEnchantment = 1;
}
}   // namespace ns_BGSExplosion_ctor

// @f4 0x1402ed960
namespace ns_BGSExplosion_Clone3D {
class NiNode;
class NiAVObject;
struct NiCloningProcess;
class TESObjectREFR;
struct ModelArgs;
template<class T> class NiPointer;

extern unsigned char BSTScatterTableKernel_deadbeef_38[];
extern unsigned char BSTScatterTableKernel_deadbeef_39[];
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern unsigned __int64 pWaterExplosion;
extern unsigned NiObjectNET_ms_eCopyType;

extern "C" void BSTScatterTableBase_dtor_BGSGrassManager(void* table);
extern "C" void BSTScatterTableBase_dtor_BGSGrassManager_2(void* table);
extern "C" void TESBoundObject_Clone3D_TESObjectREFR_NiPointer_NiAVObject_bool(void* self, TESObjectREFR* requester, NiPointer<NiAVObject>& result, bool deep);
extern "C" NiAVObject* NiObject_Clone_NiCloningProcess(NiAVObject* obj, NiCloningProcess& process);
extern "C" int BSModelDB_Demand_char_NiPointer_NiNode_BSModelDB_DBTraits_ArgsType(const char* path, NiPointer<NiNode>& node, const ModelArgs& args);

template<class T> class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long remaining = _InterlockedDecrement(&object->refCount);
            if (remaining == 0)
            {
                void** vtable = *(void***)object;
                ((void (*)(T*))vtable[1])(object);
            }
        }
    }

    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old)
            {
                long remaining = _InterlockedDecrement(&old->refCount);
                if (remaining == 0)
                {
                    void** vtable = *(void***)old;
                    ((void (*)(T*))vtable[1])(old);
                }
            }
        }
        return *this;
    }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class NiObject : public NiRefObject
{
public:
    NiAVObject* Clone(NiCloningProcess& process);
};

class NiAVObject : public NiObject
{
public:
};

class NiNode : public NiAVObject
{
public:
};

struct CloneTable
{
    char prefix[4];
    unsigned int size;
    unsigned int freeSlots;
    unsigned int lastFree;
    void* terminator;
    char gap[8];
    void* table;
};

struct CloneMap
{
    char prefix[8];
    CloneTable table;
};

struct NiCloningProcess
{
    CloneMap cloneMap;
    CloneMap processMap;
    unsigned int copyType;
    char appendChar;
    char gap[3];
    float scaleX;
    float scaleY;
    float scaleZ;

    NiCloningProcess()
    {
        cloneMap.table.size = 0;
        cloneMap.table.freeSlots = 0;
        cloneMap.table.terminator = (void*)BSTScatterTableKernel_deadbeef_38;
        cloneMap.table.lastFree = 0;
        processMap.table.terminator = (void*)BSTScatterTableKernel_deadbeef_39;
        cloneMap.table.table = nullptr;
        copyType = NiObjectNET_ms_eCopyType;
        processMap.table.size = 0;
        processMap.table.freeSlots = 0;
        processMap.table.lastFree = 0;
        processMap.table.table = nullptr;
        scaleZ = 1.0f;
        appendChar = (char)NiObjectNET_ms_cAppendCharacter;
        scaleY = 1.0f;
        scaleX = 1.0f;
    }

    ~NiCloningProcess()
    {
        BSTScatterTableBase_dtor_BGSGrassManager_2(&processMap.table);
        BSTScatterTableBase_dtor_BGSGrassManager(&cloneMap.table);
    }
};

class TESObjectREFR
{
public:
    char gap[0x5F8];
    unsigned int flags;
};

inline bool HasWaterFlag(const TESObjectREFR* ref)
{
    unsigned int flags = ref->flags;
    return ((unsigned char)(flags >> 5) & 1) != 0;
}

class TESModel
{
public:
    virtual ~TESModel();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual const char* GetModel();
};

struct WaterExplosionHolder
{
    char gap[0x78];
    TESModel model;
};

class BGSExplosion
{
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy);
};

struct ModelArgs
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
    unsigned char bFaceGenModel : 1;
    unsigned char bUseErrorMarker : 1;
    unsigned char bPerformProcess : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
};

// src: PC_PDB_2019 0x1402ed960
void BGSExplosion::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy)
{
    arsp3d = (NiAVObject*)nullptr;

    if (!HasWaterFlag(apRequester))
    {
        TESBoundObject_Clone3D_TESObjectREFR_NiPointer_NiAVObject_bool(this, apRequester, arsp3d, aDeepCopy);
    }
    else
    {
        const char* modelPath = ((WaterExplosionHolder*)pWaterExplosion)->model.GetModel();
        NiPointer<NiNode> sploadedArt;

        ModelArgs arArgs;
        arArgs.eLODFadeMult = 0;
        arArgs.uiLoadLevel = 0;
        arArgs.bPrepareAfterLoad = 1;
        arArgs.bFaceGenModel = 0;
        arArgs.bUseErrorMarker = 1;
        arArgs.bPerformProcess = 1;
        arArgs.bCreateFadeNode = 0;
        arArgs.bLoadTextures = 1;

        BSModelDB_Demand_char_NiPointer_NiNode_BSModelDB_DBTraits_ArgsType(modelPath, sploadedArt, arArgs);

        if (sploadedArt.m_pObject)
        {
            NiCloningProcess cloneData;
            arsp3d = NiObject_Clone_NiCloningProcess(sploadedArt.m_pObject, cloneData);
        }
    }
}
}   // namespace ns_BGSExplosion_Clone3D

// @f4 0x1402ee090
namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 90 (0x5a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSExplosion;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ee090 {
public:
    IFormFactory_1402ee090(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ee090();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402ee090* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ee090 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ee090(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_ctor

// @f4 0x1402ee100
namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_dtor {
// The destructor of ConcreteFormFactory<BGSExplosion, 90>: clears the factory slot of form type 90 (0x5a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSExplosion;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSExplosion_90_34_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSExplosion_90_34_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSExplosion, 90>::ConcreteObjectFormFactory_BGSExplosion_90_34_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_dtor

// @f4 0x142b62c00
namespace ns_atexit_sExplosionFactory {
// Destroys the global ConcreteFormFactory<BGSExplosion, 90>: clears the factory slot of form type 90 (0x5a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSExplosion;  // src: RTTI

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

// The global factory for BGSExplosion (form type 90).
extern ConcreteFormFactory<BGSExplosion, 90> sExplosionFactory;

// Destroys the global factory at shutdown.
void atexit_sExplosionFactory()
{
    sExplosionFactory.ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sExplosionFactory
