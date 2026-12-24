// Functions of shared/tesforms/objects/TESObjectMISC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140344340
namespace ns_TESObjectMISC_ctor {
extern void* TESFullName_vftable_2[];
extern void* TESObjectMISC_vftable[];
extern void* TESObjectMISC_vftable_2[];
extern void* TESObjectMISC_vftable_3[];
extern void* TESObjectMISC_vftable_4[];
extern void* TESObjectMISC_vftable_5[];
extern void* TESObjectMISC_vftable_6[];
extern void* TESObjectMISC_vftable_7[];
extern void* TESObjectMISC_vftable_8[];
extern void* TESObjectMISC_vftable_9[];
extern void* TESObjectMISC_vftable_10[];
extern void* TESObjectMISC_vftable_11[];
extern void* TESObjectMISC_vftable_12[];
struct Part70{void* field00;void BGSLocalizedString_ctor_void();};
struct Part78{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void BGSModelMaterialSwap_ctor();};
struct Partb8{void* field00;void* field08;void TESIcon_ctor();};
struct Partc8{void* field00;void* field08;void TESValueForm_ctor();};
struct Partd8{void* field00;void* field08;void TESWeightForm_ctor();};
struct Parte8{void* field00;void* field08;void BGSDestructibleObjectForm_ctor();};
struct Partf8{void* field00;void* field08;void* field10;void BGSMessageIcon_ctor();};
struct Part110{void* field00;void* field08;void* field10;void BGSPickupPutdownSounds_ctor();};
struct Part128{void* field00;void* field08;void* field10;void* field18;void BGSKeywordForm_ctor();};
struct Part148{void* field00;void* field08;void BGSFeaturedItemMessage_ctor();};
struct Form{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* vt68;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Partd8 partd8;Parte8 parte8;Partf8 partf8;Part110 part110;Part128 part128;Part148 part148;void* value158;void* value160;void TESBoundObject_ctor();void TESForm_SetInitialized(bool);Form* TESObjectMISC_ctor();};
Form* Form::TESObjectMISC_ctor(){TESBoundObject_ctor();vt68=TESFullName_vftable_2;part70.BGSLocalizedString_ctor_void();part78.BGSModelMaterialSwap_ctor();partb8.TESIcon_ctor();partc8.TESValueForm_ctor();partd8.TESWeightForm_ctor();parte8.BGSDestructibleObjectForm_ctor();partf8.BGSMessageIcon_ctor();part110.BGSPickupPutdownSounds_ctor();part128.BGSKeywordForm_ctor();part148.BGSFeaturedItemMessage_ctor();vtable=TESObjectMISC_vftable;vt68=TESObjectMISC_vftable_2;part78.field00=TESObjectMISC_vftable_3;partb8.field00=TESObjectMISC_vftable_4;partc8.field00=TESObjectMISC_vftable_5;partd8.field00=TESObjectMISC_vftable_6;parte8.field00=TESObjectMISC_vftable_7;partf8.field00=TESObjectMISC_vftable_8;part110.field00=TESObjectMISC_vftable_9;part128.field00=TESObjectMISC_vftable_10;part128.field08=TESObjectMISC_vftable_11;part148.field00=TESObjectMISC_vftable_12;type=0x23;value158=0;value160=0;TESForm_SetInitialized(true);return this;}
}   // namespace ns_TESObjectMISC_ctor

// @f4 0x140344640
namespace ns_TESObjectMISC_ClearData {
// The global spin lock and the state word consulted when releasing a key's payload.
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern void TESForm_ClearData(void* self);
extern void BGSTypedFormValuePair_Clear(void* field);
extern void MemoryManager_UpdateInitState(BSSpinLock* lock, int* state);
extern void MemoryManager_Deallocate(BSSpinLock* lock, void* payload, int flags);

// TESKey, virtual function slot 8.  src: RTTI vtable slot (TESKey).
// Layout: the payload pointer lives at 0x160 and the sub-object at 0x158.
struct TESKey {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint64_t sub158;
    void* payload160;
};

void TESObjectMISC_ClearData(TESKey* self)
{
    TESForm_ClearData(self);
    BGSTypedFormValuePair_Clear(&self->sub158);
    void* payload = self->payload160;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, payload, 0);
    self->payload160 = 0;
}
}   // namespace ns_TESObjectMISC_ClearData

// @f4 0x1403446b0
namespace ns_TESObjectMISC_Load {
// src: RTTI (TESKey). Loads a key record from the plugin file chunk by chunk.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class KeyFormBase
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void LoadBounds(TESFile* file);
    virtual void V044();
    virtual void LoadPattern(TESFile* file);
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual bool SetFormEditorID(const char* id);
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void* GetObjectTemplate();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void LoadUnknownChunk(TESFile* file, int32_t chunk);

    uint64_t unk08[12];
};

class KeyFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class KeyModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t textureSwap;        // +0x30
    float    colorRemap;         // +0x38
    uint32_t unk3c;
};

class KeyIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

class KeyValueForm
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class KeyDestructible
{
public:
    virtual void Unk00();
    uint64_t data;
};

class KeyMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class TESKey : public KeyFormBase, public KeyFullName, public KeyModel, public KeyIcon,
               public KeyValueForm, public KeyDestructible, public KeyMessageIcon
{
public:
    bool TESObjectMISC_Load(TESFile* file);

    uint64_t pickupSound;        // +0x118
    uint64_t putdownSound;       // +0x120
    uint64_t keywords[5];        // +0x128
    uint64_t featuredItem;       // +0x150
    void*    properties;         // +0x158
    void*    extraData;          // +0x160
};

void    TESForm_LoadForm(TESKey* form, TESFile* file);
void    TESForm_SetInitialized(TESKey* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_void_u_int(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESKey* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESKey* form, TESFile* file);
void    TESForm_LoadData(TESKey* form, TESFile* file, void* a, void* b);
void    BGSTypedFormValuePair_Load(void** properties, TESFile* file);
uint32_t BGSTypedFormValuePair_CountPairs(void* properties);
void    TESModel_LoadModelChunk(KeyModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(KeyFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(KeyIcon* icon, TESFile* file);
void    BGSMessageIcon_LoadMessageIcon(KeyMessageIcon* icon, TESFile* file);
void    BGSDestructibleObjectForm_LoadChunk(KeyDestructible* destructible, TESFile* file);
void    BGSKeywordForm_Load(uint64_t* keywords, TESFile* file);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

bool TESKey::TESObjectMISC_Load(TESFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float value = 0;
                TESFile_GetChunkData_void_u_int(file, &value, 4);
                static_cast<KeyModel*>(this)->colorRemap = value;
            }
            break;
        case 0x41544144:
            TESForm_LoadData(this, file, 0, 0);
            break;
        case 0x41505643:
            BGSTypedFormValuePair_Load(&properties, file);
            break;
        case 0x44444f4d: case 0x44534f4d: case 0x4c444f4d: case 0x54444f4d:
            TESModel_LoadModelChunk(static_cast<KeyModel*>(this), file);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_void_u_int(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444d4946:
            {
                uint32_t id = 0;
                if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                    featuredItem = id;
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(static_cast<KeyFullName*>(this), file);
            break;
        case 0x4d414e59:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_void_u_int(file, &id, 4);
                pickupSound = id;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_void_u_int(file, &id, 4);
                putdownSound = id;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(static_cast<KeyIcon*>(this), file);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x4f43494d:
            BGSMessageIcon_LoadMessageIcon(static_cast<KeyMessageIcon*>(this), file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53444f4d:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_void_u_int(file, &id, 4);
                static_cast<KeyModel*>(this)->textureSwap = id;
            }
            break;
        case 0x434d4144: case 0x44545344: case 0x54534544:
            BGSDestructibleObjectForm_LoadChunk(static_cast<KeyDestructible*>(this), file);
            break;
        case 0x58494443:
            {
                uint32_t size = BGSTypedFormValuePair_CountPairs(properties);
                if (size) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    extraData = MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
                    TESFile_GetChunkData_void_u_int(file, extraData, size);
                }
            }
            break;
        case 0x5a49534b:
            BGSKeywordForm_Load(keywords, file);
            break;
        default:
            LoadUnknownChunk(file, chunk);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace ns_TESObjectMISC_Load

// @f4 0x140344c00
namespace ns_TESObjectMISC_InitItemImpl {
class TESKey {
public:
    virtual ~TESKey();
    void TESObjectMISC_InitItemImpl();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }
    bool UsesComponentValue() const { return (formFlags & (1u << 11)) != 0; }

private:
    void* sourceFiles;
    uint32_t formFlags;
};

class TESValueForm;
class ComponentArray;

extern void BGSTypedFormValuePair_InitItem(ComponentArray** components, TESKey* owner);
extern int32_t TESObjectMISC_GetComponentsValue(TESKey* key);
extern void TESValueForm_SetFormValue(TESValueForm* form, int32_t value);
extern void TESForm_SetInitialized(TESKey* key, bool initialized);

void TESKey::TESObjectMISC_InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }

    char* object = reinterpret_cast<char*>(this);
    ComponentArray** componentData = reinterpret_cast<ComponentArray**>(object + 0x158);
    BGSTypedFormValuePair_InitItem(componentData, this);
    if (UsesComponentValue()) {
        TESValueForm* valueForm = reinterpret_cast<TESValueForm*>(object + 0xC8);
        TESValueForm_SetFormValue(valueForm, TESObjectMISC_GetComponentsValue(this));
    }
    TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESObjectMISC_InitItemImpl

// @f4 0x140344c60
namespace ns_TESObjectMISC_IsLockpick {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESObjectMISC : public TESBoundObject {
public:
    static bool IsLockpick(TESForm* form);
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

extern TESObjectMISC* pLockpick;  // Lockpick base object.

// src: PC_PDB_2019 0x140344c60
bool TESObjectMISC::IsLockpick(TESForm* form)
{
    bool isLockpick = false;
    if (form) {
        if (form == pLockpick) {
            isLockpick = true;
        } else if (TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(form)) {
            if (reference->data.objectReference == pLockpick)
                isLockpick = true;
        }
    }
    return isLockpick;
}
}   // namespace ns_TESObjectMISC_IsLockpick

// @f4 0x140344ce0
namespace ns_TESObjectMISC_GetDisplayIndex {
class BGSComponent;         // src: PDB 1.10.155
struct ComponentDataArray;  // src: PDB 1.10.155: the form's component list

// TESObjectMISC: a misc item form.  src: PDB 1.10.155
class TESObjectMISC
{
public:
    unsigned __int8 GetDisplayIndex(BGSComponent* apComponent);

    char pad_0[0x158];
    ComponentDataArray* pComponentDataA;   // +0x158: component list of the form
    unsigned __int8* pDisplayIndexA;       // +0x160: one display index per component
};

// BGSTypedFormValuePair::FindIndexForForm  src: PDB 1.10.155
unsigned int BGSTypedFormValuePair_FindIndexForForm(BGSComponent* apComponent, ComponentDataArray* apComponentData);

// Returns the display index stored for the component, or 0 when the form has none.
unsigned __int8 TESObjectMISC::GetDisplayIndex(BGSComponent* apComponent)
{
    if (apComponent != nullptr)
    {
        unsigned int index = BGSTypedFormValuePair_FindIndexForForm(apComponent, this->pComponentDataA);
        if (index != 0xFFFFFFFF)
        {
            unsigned __int8* pDisplayIndexA = this->pDisplayIndexA;
            if (pDisplayIndexA != nullptr)
            {
                return pDisplayIndexA[index];
            }
        }
    }
    return 0;
}
}   // namespace ns_TESObjectMISC_GetDisplayIndex

// @f4 0x140344d30
namespace ns_TESObjectMISC_GetDefaultKeyword {
// TESObjectMISC_GetDefaultKeyword: the pointer at +0x778 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    void*    value;  // 778
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESObjectMISC_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}
}   // namespace ns_TESObjectMISC_GetDefaultKeyword

// @f4 0x140344d50
namespace ns_TESObjectMISC_SaveGame {
// Saves a misc item form for a save game: the form's own state, then its value component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the bases and their offsets after CommonLibF4
// TESBoundObjects.h and FormComponents.h.
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    void SaveGame(BGSSaveFormBuffer* buffer);   // TESForm::SaveGame (src: CommonLibF4 TESForms.h, slot 11)

    unsigned char unknown008[0x18];
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();

    unsigned char unknown008[0x38];
};

class TESIcon
{
public:
    virtual ~TESIcon();

    unsigned char unknown008[0x8];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();
    void SaveGame(BGSSaveFormBuffer* buffer);

    unsigned char unknown008[0x8];
};

// src: RTTI (TESObjectMISC)
class TESObjectMISC :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESValueForm
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);
};

void TESObjectMISC::SaveGame(BGSSaveFormBuffer* buffer)
{
    TESForm::SaveGame(buffer);
    TESValueForm::SaveGame(buffer);
}
}   // namespace ns_TESObjectMISC_SaveGame

// @f4 0x140344d90
namespace ns_TESObjectMISC_LoadGame {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc8.  src: reasoned name
struct Owner {
    char unknown000[0xc8];
    Member member;

    void TESObjectMISC_LoadGame(Arg* arg);
};

void TESForm_LoadGame(Owner* owner, Arg* arg);
void TESValueForm_LoadGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::TESObjectMISC_LoadGame(Arg* arg)
{
    TESForm_LoadGame(this, arg);
    TESValueForm_LoadGame(&member, arg);
}
}   // namespace ns_TESObjectMISC_LoadGame

// @f4 0x140344dd0
namespace ns_TESObjectMISC_GetDefaultMod {
// src: PC_PDB_2019 0x140344dd0
// Shared/TESForms/Objects/TESObjectMISC.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }
    bool GetFormFlag7() const { return ((uiFormFlags >> 7) & 1) != 0; }  // the flag bit 7 (meaning not known)

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

// the default mod of each loose-mod misc item, by form ID
extern BSTHashMap<unsigned int, BGSMod::Attachment::Mod*, BSTDefaultScatterTable> DefaultModMap;

BGSMod::Attachment::Mod* TESObjectMISC::GetDefaultMod() const
{
    BGSMod::Attachment::Mod* pMod = 0;
    if (cFormType == 0x23 && GetFormFlag7())
        DefaultModMap.GetValue(GetFormID(), pMod);
    return pMod;
}
}   // namespace ns_TESObjectMISC_GetDefaultMod

// @f4 0x140344e80
namespace ns_TESObjectMISC_SetDefaultMod {
// Global lookup table and its key.  src: reasoned name
extern "C" char DefaultModMap_at_8[];
extern "C" void* DefaultModMap_pTable;

// Builds a lookup key from the object's id.  src: reasoned name
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t id, uint32_t mode);

// Looks the object up in the table.  src: reasoned name
bool BSTScatterTableKernel_SetAt_TESObjectMISC(void* table, void* key, uint32_t id, uint32_t* value,
                   void** arg, uint32_t* outB);

// Advances the table to the next entry.  src: reasoned name
void BSTScatterTableBase_Rehash_TESObjectMISC(void* table);

// One 32-bit lookup field.  src: reasoned name
struct LookupField {
    volatile uint32_t value;
    uint32_t pad;
};

// Object that feeds ids into the lookup table.  src: reasoned name
struct IdSource {
    char pad000[0x10];
    uint32_t flags10;   // +0x10
    uint32_t id14;      // +0x14
    char pad018[2];
    uint8_t kind1a;     // +0x1a
};

// Feeds the object's id into the table until the table accepts it.  src: reasoned name
void TESObjectMISC_SetDefaultMod(IdSource* self, void* arg)
{
    if (self->kind1a != 0x23)
        return;
    bool enabled = ((self->flags10 >> 7) & 1) != 0;
    if (!enabled)
        return;
    if (!arg)
        return;

    uint32_t outB;
    uint32_t id = self->id14;
    LookupField value;
    LookupField key;
    value.value = id;
    BSCRC32_GenerateCRC_u_int_u_int_u_int((uint32_t*)&key.value, id, 0);
    uint32_t lookupKey = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectMISC(DefaultModMap_at_8, DefaultModMap_pTable, lookupKey,
                          (uint32_t*)&value.value, &arg, &outB))
        BSTScatterTableBase_Rehash_TESObjectMISC(DefaultModMap_at_8);
}
}   // namespace ns_TESObjectMISC_SetDefaultMod

// @f4 0x140344f50
namespace ns_TESObjectMISC_GetComponentsValue {
// TESForm: base form type // src: PDB 1.10.155
struct TESForm
{
    char pad_0[0x1a];
    unsigned __int8 formType;     // offset 0x1a
    char pad_1b[0x65];
    unsigned int value;           // offset 0x80
};

// BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> // src: PDB 1.10.155
// 16 bytes: 8-byte form pointer + 4-byte value + 4 bytes padding
struct ComponentTuple
{
    TESForm* pForm;       // offset 0
    int componentValue;   // offset 8
};

// BSTArray<ComponentTuple, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ComponentArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ComponentTuple* Items() { return (ComponentTuple*)this->data; }
};

// TESObjectMISC::GetComponentsValue // src: PDB 1.10.155
// Returns the sum of component values where the form's type is 8.
unsigned int __fastcall TESObjectMISC_GetComponentsValue(void* thisPtr)
{
    ComponentArray* pComponentDataA = *(ComponentArray**)((char*)thisPtr + 0x158);
    unsigned int result = 0;

    if (pComponentDataA != nullptr)
    {
        unsigned int iSize = pComponentDataA->size;
        ComponentTuple* pBuffer = (iSize == 0) ? (ComponentTuple*)nullptr : pComponentDataA->Items();
        ComponentTuple* pEnd;
        if (iSize == 0)
        {
            pEnd = (ComponentTuple*)nullptr;
        }
        else
        {
            pEnd = pComponentDataA->Items() + iSize;
        }

        for (; pBuffer != pEnd; ++pBuffer)
        {
            TESForm* pForm = pBuffer->pForm;
            if (pForm != nullptr && pForm->formType == 8)
            {
                result += pBuffer->componentValue * pForm->value;
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectMISC_GetComponentsValue

// @f4 0x140344fc0
namespace ns_GetComponentsMISC {
extern "C" void* GetComponentsMISC(void* self, uint32_t type)
{
    if (type == 0x4d494546)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x148;
        }
    }
    return nullptr;
}
}   // namespace ns_GetComponentsMISC

// @f4 0x140344fe0
namespace ns_lambda_caf8147c_ctor {
void* lambda_caf8147c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_caf8147c_ctor

// @f4 0x140344ff0
namespace ns_lambda_caf8147c_operator_call {
uint32_t lambda_caf8147c_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + (value2 * static_cast<uint32_t>(arg3)));
    return 1;
}
}   // namespace ns_lambda_caf8147c_operator_call
