// Functions of shared/tesforms/gameplay/BGSTextureSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1404c2d70
namespace ns_BGSTextureSet_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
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

// A form's texture.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    void* textureName;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// A reference-counted object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiRefObject {
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};
// A NetImmerse object.  src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
protected:
    // src: PC_PDB_2019 (bound name)
    NiObject();
public:
    virtual ~NiObject();
};
// A set of textures for the renderer.  src: PC_PDB_2019 (class name)
class BSTextureSet : public NiObject {
public:
    virtual ~BSTextureSet();
};
namespace BSResource {
    // A file's identity: file, extension and folder hashes.  src: PC_PDB_2019 (class name); layout src: modding
    // community (CommonLibF4)
    struct ID {
        ID() : file(0), ext(0), dir(0) {}
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}
// A material's shader settings.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BSShaderData {
public:
    // src: PC_PDB_2019 (bound name)
    BSShaderData();
    ~BSShaderData();
    void* data00;
    uint8_t pad08[0x1D8];
};
struct DecalData;
// A texture set.  src: PC_PDB_2019 (class name, bases and layout)
class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
    // src: PC_PDB_2019 (bound name)
    BGSTextureSet();
    virtual ~BGSTextureSet();

    BSFixedString cMaterialName;          // +78  src: PC_PDB_2019 (layout)
    TESTexture TexturesA[8];              // +80  src: PC_PDB_2019 (layout)
    DecalData* pDecalData;                // +100  src: PC_PDB_2019 (layout)
    uint16_t iFlags;                      // +108  src: PC_PDB_2019 (layout)
    BSResource::ID TextureFileIDA[8];     // +10C  src: PC_PDB_2019 (layout)
    BSShaderData MaterialData;            // +170  src: PC_PDB_2019 (layout)
};

// Builds an empty texture set and takes a reference to it.
// src: PC_PDB_2019 0x1404c2d70
BGSTextureSet::BGSTextureSet()
{
    for (int i = 0; i < 8; ++i)
        TexturesA[i].InitializeDataComponent();
    pDecalData = 0;
    iFlags = 0;
    formType = 9;
    IncRefCount();
}
}   // namespace ns_BGSTextureSet_ctor

// @f4 0x1404c2fb0
namespace ns_BGSTextureSet_ClearData {
// BGSTextureSet::ClearData
// src: PC_PDB_2019 0x1404c2fb0
// src: New Vegas twin BGSTextureSet::ClearData (fnv_decomp fallout_shared/bgstextureset.cpp), CC0

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS_2;

// MemoryManager's singleton storage and its init fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The empty string in .rdata.
extern const char string_2;

enum MEM_CONTEXT
{
	MC_TEXTURESET = 0x62
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
	AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
	{
		eOldContext = static_cast<MEM_CONTEXT>(etMemContextS_2);
		etMemContextS_2 = aeContext;
	}
	~AutoMemContext() { etMemContextS_2 = eOldContext; }

	MEM_CONTEXT eOldContext;
};

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	const char* pString;
};

class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
	virtual void v01();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
};

class TESTexture : public BaseFormComponent
{
public:
	BSFixedString TextureName;
};

class DecalData
{
public:
	~DecalData();
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class BGSTextureSet
{
public:
	virtual void ClearData();

	uint8_t pad08[0x78 - 0x8];
	BSFixedString cMaterialName;  // 78
	TESTexture TexturesA[8];       // 80
	DecalData* pDecalData;        // 100
	uint16_t iFlags;              // 108
};

void BGSTextureSet::ClearData()
{
	AutoMemContext kContext(MC_TEXTURESET, true, 0, 0);
	for (int i = 0; i < 8; i++)
		TexturesA[i].ClearDataComponent();
	delete pDecalData;
	iFlags = 0;
	cMaterialName = &string_2;
}
}   // namespace ns_BGSTextureSet_ClearData

// @f4 0x1404c3470
namespace ns_BGSTextureSet_Clone3D {
// Builds the 3D of a texture set: a new fade node named after the form's editor ID.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS_2; etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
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

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* string);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pointer)
    {
        T* previous = object;
        if (previous != pointer) {
            if (pointer) {
                pointer->IncRefCount();
            }
            object = pointer;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return object; }

    T* object;
};

// A scene graph node.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};

// src: PC_PDB_2019 (class name)
class BSFadeNode : public NiAVObject {
public:
    // src: PC_PDB_2019 0x1427d04c0
    BSFadeNode();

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
};

// Gives a scene graph object its name.  src: reasoned description
void NiObjectNET_SetName_NiObjectNET_2(NiAVObject* object, const BSFixedString& name);

class TESObjectREFR;

// A form record.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;   // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BGSTextureSet : public TESForm {
public:
    // src: PC_PDB_2019 0x1404c3470
    virtual void Clone3D(TESObjectREFR* reference, NiPointer<NiAVObject>& object, bool arg3);
};

// src: PC_PDB_2019 0x1404c3470
void BGSTextureSet::Clone3D(TESObjectREFR* reference, NiPointer<NiAVObject>& object, bool arg3)
{
    ScopedMemoryContext context(0x5C);
    object = new (MemoryManager::Instance().Allocate(sizeof(BSFadeNode), 0x10, true)) BSFadeNode;
    NiAVObject* node = object;
    NiObjectNET_SetName_NiObjectNET_2(node, BSFixedString(GetFormEditorID()));
}
}   // namespace ns_BGSTextureSet_Clone3D

// @f4 0x1404c3620
namespace ns_BGSTextureSet_SetBGSTextureFilename {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// src: RTTI
class BSFixedString
{
public:
    BSFixedString& operator=(const char* s);

    const char* data;
};

struct Slot
{
    BSFixedString name;
    char pad[8];
};

struct Owner
{
    char pad[0x88];
    Slot slots[8];    // 0x88

    void BGSTextureSet_SetBGSTextureFilename(int index, const char* name);
};

void Owner::BGSTextureSet_SetBGSTextureFilename(int index, const char* name)
{
    ScopedMemoryContext outer(0x62);
    if (index < 8)
    {
        ScopedMemoryContext inner(0x62);
        slots[index].name = name;
    }
}
}   // namespace ns_BGSTextureSet_SetBGSTextureFilename

// @f4 0x1404c36b0
namespace ns_BGSTextureSet_CreateShaderTextureSet {
// Builds a renderer texture set from the texture paths of a texture set form.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Current memory context of this thread.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread memory context for the lifetime of the scope.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (class name)
class BSShaderProperty {
public:
    // src: PC_PDB_2019 (enum name)
    enum TextureTypeEnum {
        kTotal = 10  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class NiMemObject {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};

// src: PC_PDB_2019 (class name)
class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();

    uint32_t refCount;  // src: modding community
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();

protected:
    // src: PC_PDB_2019 0x141b94ee0
    NiObject();
};

// src: PC_PDB_2019 (class name)
class BSTextureSet : public NiObject {
public:
    virtual void Unk28();
    // src: modding community
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum type);
    virtual void Unk2A();
    virtual void Unk2B();
    // src: modding community
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum type, const char* filename);
};

// src: PC_PDB_2019 (class name)
class BSShaderTextureSet : public BSTextureSet {
public:
    // src: PC_PDB_2019 0x1404c43e0
    BSShaderTextureSet() {}

    BSFixedString textures[BSShaderProperty::kTotal];  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class TESBoundObject {
public:
    virtual ~TESBoundObject();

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

// src: PC_PDB_2019 (class name)
class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
    BSShaderTextureSet* CreateShaderTextureSet();
};

// src: PC_PDB_2019 0x1404c36b0
BSShaderTextureSet* BGSTextureSet::CreateShaderTextureSet()
{
    MemoryContextScope context(0x62);
    BSShaderTextureSet* textureSet = new BSShaderTextureSet();
    for (int i = 0; i < BSShaderProperty::kTotal; ++i) {
        BSShaderProperty::TextureTypeEnum type = static_cast<BSShaderProperty::TextureTypeEnum>(i);
        const char* filename = GetTextureFilename(type);
        if (filename && filename[0]) {
            char path[260];
            strcpy_s(path, sizeof(path), "Data\\Textures\\");
            strcat_s(path, sizeof(path), filename);
            textureSet->SetTextureFilename(type, path);
        }
    }
    return textureSet;
}
}   // namespace ns_BGSTextureSet_CreateShaderTextureSet

// @f4 0x1404c39e0
namespace ns_BGSTextureSet_GetTexture {
// src: PC_PDB_2019 0x1404c39e0
// virtual void BGSTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const

class NiTexture
{
public:
    virtual ~NiTexture();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    T* m_pObject;
};

extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject; // default texture
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject; // default sRGB texture
extern __declspec(thread) bool bAllowDegrade_2;

class BSShaderManager
{
public:
    static void GetTexture(const char* apFileName, bool abLoadNow, NiPointer<NiTexture>& aspTexture, bool abCube,
                              bool abSRGB, bool abBackground); // GetTexture
};

class BGSTextureSet
{
public:
    const char* GetTexturePath(int aiType) const
    {
        typedef const char* (*Query)(const BGSTextureSet*, int);
        return (*reinterpret_cast<Query* const*>(this))[0x148 / sizeof(Query)](this, aiType);
    }

    void GetTexture(int aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;
};

void BGSTextureSet::GetTexture(int aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    aspTexture = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    const char* texturePath = GetTexturePath(aiType);
    if (texturePath && *texturePath)
    {
        char fullPath[260];
        strcpy_s(fullPath, 260, "Data\\Textures\\");
        strcat_s(fullPath, 260, texturePath);
        NiPointer<NiTexture> spTexture;
        BSShaderManager::GetTexture(fullPath, true, spTexture, false, abSRGB, bAllowDegrade_2);
        aspTexture = spTexture;
    }
}
}   // namespace ns_BGSTextureSet_GetTexture

// @f4 0x1404c3d90
namespace ns_BGSTextureSet_QueueTextureSet {
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[7];
  unsigned char priority;
  char queueLinks[0x20];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  explicit BSTSmartPointer(T *value = 0) : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
  void Set(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT };
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);
extern void QueuedFile_QueueMe(QueuedFile *self);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
  char handles[0xd0 - sizeof(QueuedFile)];

public:
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile *parent)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      QueuedFile_QueueMe(spCollection.ptr);
  }
  T *operator->() {
    if (!spCollection.ptr)
      spCollection.Set(new T(ePriority, pParent));
    return spCollection.ptr;
  }
};

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
namespace BSResource { struct ID { unsigned uiFile, uiExt, uiDir; }; }
struct TESTexture { void *vtable; BSFixedString filename; };
extern const char *BSFixedString_QString(const BSFixedString *);
extern BSTSmartPointer<BSTextureDB::QueuedHandles> const &BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(void *);
extern void BSTextureDB_QueuedHandles_AddRequest_BSResource_ID_bool_bool_u_int_bool_bool_bool(void *, const BSResource::ID &, bool, bool, unsigned, bool, bool, bool);
extern void BSTextureDB_QueuedHandles_AddRequest_char_bool_bool_u_int_bool_bool_bool(void *, const char *, bool, bool, unsigned, bool, bool, bool);
class BGSTextureSet {
    char formAndTextureSet[0x78];
    BSFixedString cMaterialName;
    TESTexture TexturesA[8];
    void *pDecalData;
    unsigned short iFlags;
    BSResource::ID TextureFileIDA[8];
public:
    void QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abNoSpecular) const;
};

// src: PC_PDB_2019 0x1404c3d90
void BGSTextureSet::QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abNoSpecular) const {
    MemoryContext context(0x5c);
    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(aePriority, apParent);
    for (unsigned i = 0; i < 8; ++i) {
        bool srgb = i == 0 || i == 2 || i == 4;
        if (TextureFileIDA[i].uiFile) {
            unsigned level = ModelLoader_uiTextureLoadLevel;
            BSTextureDB_QueuedHandles_AddRequest_BSResource_ID_bool_bool_u_int_bool_bool_bool(queuedTextures.operator->(), TextureFileIDA[i], false, i == 4, level, false, srgb, true);
        } else {
            const char *pfilename = BSFixedString_QString(&TexturesA[i].filename);
            if (pfilename && *pfilename) {
                char path[260];
                strcpy_s(path, sizeof(path), "Data\\Textures\\");
                strcat_s(path, sizeof(path), pfilename);
                unsigned level = ModelLoader_uiTextureLoadLevel;
                BSTextureDB_QueuedHandles_AddRequest_char_bool_bool_u_int_bool_bool_bool(BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedTextures).ptr, path, true, i == 4, level, false, srgb, true);
            }
        }
    }
}
}   // namespace ns_BGSTextureSet_QueueTextureSet

// @f4 0x1404c4020
namespace ns_BGSTextureSet_CreateNullTextureSet {
extern __declspec(thread) uint32_t etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class MemoryContext
{
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~MemoryContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

class TESForm
{
public:
    void SetFormID(uint32_t formID, bool updateFile)
    {
        typedef void (*SetFormIDFn)(TESForm*, uint32_t, bool);
        const SetFormIDFn* methods = *reinterpret_cast<const SetFormIDFn* const*>(this);
        methods[0x41](this, formID, updateFile);
    }

    void SetFormEditorID(const char* editorID)
    {
        typedef bool (*SetFormEditorIDFn)(TESForm*, const char*);
        const SetFormEditorIDFn* methods = *reinterpret_cast<const SetFormEditorIDFn* const*>(this);
        methods[0x3b](this, editorID);
    }
};

class BGSTextureSet : public TESForm
{
public:
    BGSTextureSet();
    static void CreateNullTextureSet();
};

class TESDataHandler
{
public:
    bool AddFormToDataHandler(TESForm* form);
};

extern BGSTextureSet* BGSTextureSet_pNullTextureSet;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// src: PC_PDB_2019 0x1404c4020
void BGSTextureSet::CreateNullTextureSet()
{
    MemoryContext memoryContext(0x62);
    if (!BGSTextureSet_pNullTextureSet) {
        const size_t textureSetSize = 0x350;
        if (void* storage = MemoryManager::GetSingleton()->Allocate(textureSetSize, 0, false))
            BGSTextureSet_pNullTextureSet = ::new (storage) BGSTextureSet;
        else
            BGSTextureSet_pNullTextureSet = nullptr;

        BGSTextureSet_pNullTextureSet->SetFormID(0x28, true);
        BGSTextureSet_pNullTextureSet->SetFormEditorID("NullTextureSet");
        BSTSingletonSDMBase_pinstanceS_17->AddFormToDataHandler(BGSTextureSet_pNullTextureSet);
    }
}
}   // namespace ns_BGSTextureSet_CreateNullTextureSet

// @f4 0x1404c43a0
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 9 (0x9); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSTextureSet;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404c43a0 {
public:
    IFormFactory_1404c43a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404c43a0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404c43a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404c43a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404c43a0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_ctor

// @f4 0x1404c44a0
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_dtor {
// The destructor of ConcreteFormFactory<BGSTextureSet, 9>: clears the factory slot of form type 9 (0x9), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSTextureSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSTextureSet_9_35_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSTextureSet_9_35_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSTextureSet, 9>::ConcreteObjectFormFactory_BGSTextureSet_9_35_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_dtor

// @f4 0x142b6c0c0
namespace ns_atexit_sTextureSetFactory {
// Destroys the global ConcreteFormFactory<BGSTextureSet, 9>: clears the factory slot of form type 9 (0x9), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSTextureSet;  // src: RTTI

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

// The global factory for BGSTextureSet (form type 9).
extern ConcreteFormFactory<BGSTextureSet, 9> sTextureSetFactory;

// Destroys the global factory at shutdown.
void atexit_sTextureSetFactory()
{
    sTextureSetFactory.ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTextureSetFactory
