// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x14039a090
namespace ns_TESImageSpaceModifier_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    // src: PC_PDB_2019 (bound name)
    void SetTemporary();
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};
// A point on a plane.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x, y;
};
class NiFloatInterpolator;
class NiColorInterpolator;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

// A timed change to the image space.  src: PC_PDB_2019 (class name and layout)
class TESImageSpaceModifier : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESImageSpaceModifier();
    virtual ~TESImageSpaceModifier();

    // The modifier's data record.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets); fields src:
    // reasoned
    struct ImageSpaceModifierData {
        bool animatable;          // +00
        uint8_t pad01[3];
        float duration;           // +04
        uint8_t pad08[0xC0];      // +08
        bool useTarget;           // +C8
        uint8_t padC9[3];
        NiPoint2 radialBlurCenter; // +CC
        uint8_t padD4[0xC];       // +D4
        bool dataE0;              // +E0
        bool dataE1;              // +E1
        uint8_t padE2[0x1A];      // +E2
    };

    ImageSpaceModifierData Data;                                  // +20
    NiPointer<NiFloatInterpolator> ppInterpolator[21][2];         // +120
    NiPointer<NiFloatInterpolator> BlurInterpolator; // +270
    NiPointer<NiFloatInterpolator> DoubleInterpolator; // +278
    NiPointer<NiColorInterpolator> TintColorInterpolator; // +280
    NiPointer<NiColorInterpolator> FadeColorInterpolator; // +288
    NiPointer<NiFloatInterpolator> RadialBlurStrengthInterpolator; // +290
    NiPointer<NiFloatInterpolator> RadialBlurRampupInterpolator; // +298
    NiPointer<NiFloatInterpolator> RadialBlurStartInterpolator; // +2A0
    NiPointer<NiFloatInterpolator> RadialBlurRampDownInterpolator; // +2A8
    NiPointer<NiFloatInterpolator> RadialBlurDownStartInterpolator; // +2B0
    NiPointer<NiFloatInterpolator> DepthOfFieldStrengthInterpolator; // +2B8
    NiPointer<NiFloatInterpolator> DepthOfFieldDistanceInterpolator; // +2C0
    NiPointer<NiFloatInterpolator> DepthOfFieldRangeInterpolator; // +2C8
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteRadiusInterpolator; // +2D0
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteStrengthInterpolator; // +2D8
    NiPointer<NiFloatInterpolator> MotionBlurStrengthInterpolator; // +2E0
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;   // +2E8
};
// The modifier the game builds for temporary use.  src: reasoned
extern TESImageSpaceModifier TESImageSpaceModifier_sDefault;

// Builds an empty modifier: no interpolators, a one-second duration and a centred radial blur.
// src: PC_PDB_2019 0x14039a090
TESImageSpaceModifier::TESImageSpaceModifier()
{
    MemoryContextScope scope(0x1f);
    formType = 0x5d;
    memset(&Data, 0, sizeof(Data));
    Data.animatable = false;
    Data.duration = 1.0f;
    Data.radialBlurCenter = NiPoint2(0.5f, 0.5f);
    Data.useTarget = false;
    Data.dataE0 = false;
    Data.dataE1 = false;
    if (this == &TESImageSpaceModifier_sDefault)
        SetTemporary();
}
}   // namespace ns_TESImageSpaceModifier_ctor

// @f4 0x14039abe0
namespace ns_TESImageSpaceModifier_Load {
// Loads an image space modifier form from the plugin file: reads every chunk,
// resolving each animated value into a shared interpolator pointer.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS_2;

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS_2;
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};
typedef MemoryManager::AutoScrapBuffer ScrapBuffer;

class NiRefObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    volatile long refCount;      // +0x08

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
};

struct TexturePtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct MaterialPtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct TextureRef
{
    NiRefObject* ptr;
};

struct ColorRef
{
    NiRefObject* ptr;
};

struct DefaultColor
{
    DefaultColor(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r;
    float g;
    float b;
    float a;
};

class FormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class TESImageSpaceModifier : public FormPart
{
public:
    virtual bool Load(TESFile* apFile);

    uint8_t  flags;              // +0x20
    uint8_t  unk21[7];
    uint32_t slotIds[21][2];     // +0x28
    uint32_t tintId;             // +0xd0  TNAM
    uint32_t baseId;             // +0xd4  BNAM
    uint32_t vId;                // +0xd8  VNAM
    uint32_t rId;                // +0xdc  RNAM
    uint32_t sId;                // +0xe0  SNAM
    uint32_t uId;                // +0xe4  UNAM
    uint32_t unke8[3];
    uint32_t wId;                // +0xf4  WNAM
    uint32_t xId;                // +0xf8  XNAM
    uint32_t yId;                // +0xfc  YNAM
    uint32_t unk100;
    uint32_t name1Id;            // +0x104
    uint32_t name2Id;            // +0x108
    uint32_t name3Id;            // +0x10c
    uint32_t name4Id;            // +0x110
    uint32_t name5Id;            // +0x114
    uint32_t name6Id;            // +0x118
    uint32_t unk11c;
    TexturePtr slots[21][2];     // +0x120
    TexturePtr base;             // +0x270
    TextureRef v;                // +0x278
    ColorRef tint;               // +0x280
    ColorRef name3;              // +0x288
    TexturePtr r;                // +0x290
    TextureRef s;                // +0x298
    TextureRef u;                // +0x2a0
    MaterialPtr name1;            // +0x2a8
    TextureRef name2;            // +0x2b0
    TextureRef w;                // +0x2b8
    TextureRef x;                // +0x2c0
    TextureRef y;                // +0x2c8
    TextureRef name5;            // +0x2d0
    MaterialPtr name6;            // +0x2d8
    TextureRef name4;            // +0x2e0
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESImageSpaceModifier* form, TESFile* file);
void    TESForm_SetInitialized(TESImageSpaceModifier* form, bool done);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_void_u_int(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESImageSpaceModifier* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESImageSpaceModifier* form, TESFile* file);
NiRefObject* LoadChunk_TESFile_u_int_bool_float(TESFile* file, uint32_t* id, uint8_t flags, float scale);
NiRefObject* LoadChunkColor_TESFile_u_int_bool_NiColorA(TESFile* file, uint32_t* id, uint8_t flags, const DefaultColor& color);
void    NiPointer_NiFloatInterpolator_operator_assign(TextureRef* ref, NiRefObject* object);
void    NiPointer_NiColorInterpolator_operator_assign(ColorRef* ref, NiRefObject* object);
extern "C" const float TESImageSpaceModifier_fOpDefault[];

// src: PC_PDB_2019 0x14039abe0
bool TESImageSpaceModifier::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x5d)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'MANB':
                base.Set(LoadChunk_TESFile_u_int_bool_float(apFile, &baseId, flags, 0.0f));
                break;
            case '5MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name5, LoadChunk_TESFile_u_int_bool_float(apFile, &name5Id, flags, 0.0f));
                break;
            case '4MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name4, LoadChunk_TESFile_u_int_bool_float(apFile, &name4Id, flags, 0.0f));
                break;
            case '3MAN':
                NiPointer_NiColorInterpolator_operator_assign(&name3, LoadChunkColor_TESFile_u_int_bool_NiColorA(apFile, &name3Id, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case '2MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name2, LoadChunk_TESFile_u_int_bool_float(apFile, &name2Id, flags, 0.0f));
                break;
            case '1MAN':
                name1.Set(LoadChunk_TESFile_u_int_bool_float(apFile, &name1Id, flags, 0.0f));
                break;
            case '6MAN':
                name6.Set(LoadChunk_TESFile_u_int_bool_float(apFile, &name6Id, flags, 0.0f));
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'DIDE':
                {
                    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
                    ScrapBuffer buffer(apFile->chunkSize, 8);
                    char* text = buffer.data;
                    TESFile_GetChunkData_void_u_int(apFile, text, apFile->chunkSize);
                    SetFormEditorID(text);
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData_void_u_int(apFile, &flags, 0xfc);
                break;
            case 'MANR':
                r.Set(LoadChunk_TESFile_u_int_bool_float(apFile, &rId, flags, 0.0f));
                break;
            case 'MANV':
                NiPointer_NiFloatInterpolator_operator_assign(&v, LoadChunk_TESFile_u_int_bool_float(apFile, &vId, flags, 0.0f));
                break;
            case 'MANS':
                NiPointer_NiFloatInterpolator_operator_assign(&s, LoadChunk_TESFile_u_int_bool_float(apFile, &sId, flags, 0.0f));
                break;
            case 'MANU':
                NiPointer_NiFloatInterpolator_operator_assign(&u, LoadChunk_TESFile_u_int_bool_float(apFile, &uId, flags, 0.0f));
                break;
            case 'MANT':
                NiPointer_NiColorInterpolator_operator_assign(&tint, LoadChunkColor_TESFile_u_int_bool_NiColorA(apFile, &tintId, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case 'MANW':
                NiPointer_NiFloatInterpolator_operator_assign(&w, LoadChunk_TESFile_u_int_bool_float(apFile, &wId, flags, 0.0f));
                break;
            case 'MANX':
                NiPointer_NiFloatInterpolator_operator_assign(&x, LoadChunk_TESFile_u_int_bool_float(apFile, &xId, flags, 0.0f));
                break;
            case 'MANY':
                NiPointer_NiFloatInterpolator_operator_assign(&y, LoadChunk_TESFile_u_int_bool_float(apFile, &yId, flags, 0.0f));
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            default:
                if ((uint32_t)(chunk - 0x44414900) <= 0xff) {
                    int32_t slot = chunk & 0x3f;
                    int32_t layer = (chunk >> 6) & 3;
                    slots[slot][layer].Set(LoadChunk_TESFile_u_int_bool_float(apFile, &slotIds[slot][layer], flags, TESImageSpaceModifier_fOpDefault[layer]));
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, apFile);
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, apFile);
                break;
            }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    TESForm_SetInitialized(this, true);
    return true;
}
}   // namespace ns_TESImageSpaceModifier_Load

// @f4 0x14039bb70
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_ctor {
// The constructor of ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 93 (0x5d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESImageSpaceModifier;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14039bb70 {
public:
    IFormFactory_14039bb70(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14039bb70();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14039bb70* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14039bb70 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14039bb70(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_ctor

// @f4 0x14039bce0
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor {
// The destructor of ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESImageSpaceModifier;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor

// @f4 0x1429cb4a0
namespace ns_init_bShouldUseDialogueImageSpace {
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);
}   // namespace ns_init_bShouldUseDialogueImageSpace

// @f4 0x142b688f0
namespace ns_atexit_bShouldUseDialogueImageSpace {
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);
}   // namespace ns_atexit_bShouldUseDialogueImageSpace

// @f4 0x142b68930
namespace ns_atexit_sImageSpaceModFactory {
// Destroys the global ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESImageSpaceModifier;  // src: RTTI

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

// The global factory for TESImageSpaceModifier (form type 93).
extern ConcreteFormFactory<TESImageSpaceModifier, 93> sImageSpaceModFactory;

// Destroys the global factory at shutdown.
void atexit_sImageSpaceModFactory()
{
    sImageSpaceModFactory.ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sImageSpaceModFactory
