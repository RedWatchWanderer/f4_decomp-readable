// Functions of shared/tesforms/gameplay/BGSSoundCategory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x1404bd050
namespace ns_BGSSoundCategory_dtor {
// Four vtable/data addresses via the DAT form (claim 155/178 rule).
extern char BGSSoundCategory_vftable_TESForm;      // ??_7BGSSoundCategory@@6B@
extern char BGSSoundCategory_vftable_TESFullName;      // unnamed 2nd slot
extern char BSISoundCategory_vftable;      // ??_7BSISoundCategory@@6B@
extern char BaseFormComponent_vftable;      // ??_7BaseFormComponent@@6B@

extern void BSFixedStringCS_dtor(void*);
extern void TESForm_dtor(void*);

// Stand-in (Q5 flagged until include/ has the class).
struct Cls {
    void* v00;              // +0x00 BGSSoundCategory vtable
    char pad1[0x18];        // Q4 debt (0x08-0x1f)
    void* v20;              // +0x20 (written twice: 2nd slot, then BaseFormComponent)
    char member[8];         // +0x28 sub object (ctor placeholder)
    void* v30;              // +0x30 BSISoundCategory vtable
};

void BGSSoundCategory_dtor(Cls* p1)
{
    p1->v00 = &BGSSoundCategory_vftable_TESForm;
    p1->v20 = &BGSSoundCategory_vftable_TESFullName;
    p1->v30 = &BSISoundCategory_vftable;
    BSFixedStringCS_dtor(p1->member);
    p1->v20 = &BaseFormComponent_vftable;
    TESForm_dtor(p1);
}
}   // namespace ns_BGSSoundCategory_dtor

// @f4 0x1404bd0b0
namespace ns_BGSSoundCategory_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_VNAM = 0x4D414E56,
    CHUNK_UNAM = 0x4D414E55,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundCategory;
class TESGlobal;

// The engine-side sound category.  src: modding community (BSISoundCategory)
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    bool Load(TESFile* file);

    BGSSoundCategory* m_parentCategory;     // 38
    TESGlobal* m_menuSlider;                // 40
    uint8_t pad48[0x54 - 0x48];
    uint32_t m_cnam;                        // 54
    uint8_t pad58[0x5c - 0x58];
    float m_minFrequencyMult;               // 5c
    uint32_t m_flags;                       // 60
    uint8_t pad64[0x72 - 0x64];
    uint16_t m_staticVolumeMult;            // 72
    uint16_t m_defaultMenuValue;            // 74
};

// src: RTTI (BGSSoundCategory vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSSoundCategory::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x86)
        return false;
    LoadForm(file);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(file);
            break;
        case CHUNK_FNAM:
            file->GetChunkData(&m_flags, 4);
            break;
        case CHUNK_CNAM:
            file->GetChunkData(&m_cnam, 4);
            break;
        case CHUNK_MNAM:
            file->GetChunkData(&m_minFrequencyMult, 4);
            break;
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->GetChunkData(&formID, 4);
            m_parentCategory = (BGSSoundCategory*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ONAM: {
            uint32_t formID = 0;
            file->GetChunkData(&formID, 4);
            m_menuSlider = (TESGlobal*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM: {
            float volume = 0.0f;
            file->GetChunkData(&volume, 4);
            m_staticVolumeMult = (uint16_t)(volume * 65535.0f);
            break;
        }
        case CHUNK_VNAM:
            file->GetChunkData(&m_staticVolumeMult, 2);
            break;
        case CHUNK_UNAM:
            file->GetChunkData(&m_defaultMenuValue, 2);
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSSoundCategory_Load

// @f4 0x1404bd420
namespace ns_BGSSoundCategory_InitItemImpl {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiID);
    void SetInitialized(bool abInit);

    bool IsInitialized() const {
        return static_cast<uint8_t>(uiFormFlags >> 3) & 1;
    }

    uint8_t pad08[0x08];
    uint32_t uiFormFlags;
    uint8_t pad14[0x0C];
};

class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad08[0x08];
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual void InitItemImpl();

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
    unsigned short usStaticMult;
    unsigned short usDefaultMenuValue;
};

// src: PC_PDB_2019 0x1404bd420
void BGSSoundCategory::InitItemImpl() {
    if (!IsInitialized()) {
        unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pParentCategory));
        if (uiID) {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pParentCategory = dynamic_cast<BGSSoundCategory*>(TESForm::GetFormByNumericID(uiID));
        }

        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSliderCategory));
        if (uiID) {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pSliderCategory = dynamic_cast<BGSSoundCategory*>(TESForm::GetFormByNumericID(uiID));
        }

        SetInitialized(true);
    }
}
}   // namespace ns_BGSSoundCategory_InitItemImpl

// @f4 0x1404bd4f0
namespace ns_BGSSoundCategory_InitializeData {
// Sets a sound category form's data to its defaults: no parent or slider category, full compression multiplier 1,
// minimum frequency multiplier 0.1, no app flags, static multiplier and default menu value 0xFFFF.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// src: RTTI (BGSSoundCategory)
class BGSSoundCategory
{
public:
    void InitializeData();

    unsigned char unknown000[0x38];
    BGSSoundCategory* parentCategory;
    BGSSoundCategory* sliderCategory;
    float volumeMult;
    float snapshotMult;
    float currCompressionMult;
    float fullyCompressedMult;
    float frequencyMult;
    float minFrequencyMult;
    uint32_t appFlags;
    uint16_t attenuation[6];
    uint16_t stateFlags;
    uint16_t staticMult;
    uint16_t defaultMenuValue;
};

void BGSSoundCategory::InitializeData()
{
    parentCategory = 0;
    sliderCategory = 0;
    fullyCompressedMult = 1.0f;
    minFrequencyMult = 0.1f;
    appFlags = 0;
    staticMult = 0xFFFF;
    defaultMenuValue = 0xFFFF;
}
}   // namespace ns_BGSSoundCategory_InitializeData

// @f4 0x1404bd520
namespace ns_BGSSoundCategory_Matches {
class TESForm
{
public:
	virtual ~TESForm();

	unsigned char pad08[0x20 - 8];
};

class TESFullName
{
public:
	virtual ~TESFullName();

	unsigned char pad08[0x10 - 8];
};

class BSISoundCategory
{
public:
	virtual ~BSISoundCategory();
	virtual bool Matches(const BSISoundCategory* apToCheck, bool abExclusive) const;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
	virtual bool Matches(const BSISoundCategory* apToCheck, bool abExclusive) const;

	BGSSoundCategory* pParentCategory;
};

// src: PC_PDB_2019 0x1404bd520
bool BGSSoundCategory::Matches(const BSISoundCategory* apToCheck, bool abExclusive) const
{
	return this == apToCheck || (!abExclusive && pParentCategory && pParentCategory->Matches(apToCheck, false));
}
}   // namespace ns_BGSSoundCategory_Matches

// @f4 0x1404bd570
namespace ns_BGSSoundCategory_GetCategoryVolume {
// addr: 0x1404bd570
// src: reasoned from field usage (volume product over a parent chain)

extern "C" const float real_37800080;

// One link in the chain of parent categories.
struct SoundCategoryLink
{
    char pad0[0x38];
    SoundCategoryLink* pNext;
    char pad1[0x0c];
    float fVolume;
    char pad2[0x22];
    unsigned short usValue;
};

// Data reached through the snapshot pointer.
struct SoundSnapshotData
{
    char pad0[0x48];
    float fVolume;
};

struct SoundCategory
{
    char pad0[8];
    SoundCategoryLink* pParents;
    SoundSnapshotData* pSnapshotData;
    float fDefaultVolume;
    float fVolumeScale;
    float fFinalMultiplier;
    char pad1[0x1e];
    unsigned short usCategoryValue;

    float BGSSoundCategory_GetCategoryVolume() const;
};

float SoundCategory::BGSSoundCategory_GetCategoryVolume() const
{
    float volume = (float)usCategoryValue * real_37800080 * fVolumeScale;
    for (SoundCategoryLink* link = pParents; link != nullptr; link = link->pNext)
        volume *= (float)link->usValue * real_37800080 * link->fVolume;

    float base = pSnapshotData != nullptr ? pSnapshotData->fVolume : fDefaultVolume;
    return base * fFinalMultiplier * volume;
}
}   // namespace ns_BGSSoundCategory_GetCategoryVolume

// @f4 0x1404bd5f0
namespace ns_BGSSoundCategory_SetCategoryVolume {
uint64_t BSTEventSource_Notify_BGSSoundCategoryUtils(uint64_t, uint64_t);

extern unsigned char BGSSoundCategoryUtils_MenuVolChangedSrc[];

void BGSSoundCategory_SetCategoryVolume(uint64_t arg1, float arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    *reinterpret_cast<float*>(arg1 + 0x18) = arg2;
    if ((static_cast<uint8_t>((value1 >> 1)) & 1) == 0) {
        return;
    }
    localState1.value2 = arg2;
    localState1.value1 = arg1 - 0x30;
    BSTEventSource_Notify_BGSSoundCategoryUtils(reinterpret_cast<uintptr_t>(BGSSoundCategoryUtils_MenuVolChangedSrc), reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace ns_BGSSoundCategory_SetCategoryVolume

// @f4 0x1404bd630
namespace ns_BGSSoundCategory_GetCategoryFrequency {
struct BGSSoundCategory_GetCategoryFrequency_Node
{
    uint8_t             unk00[0x38];
    BGSSoundCategory_GetCategoryFrequency_Node* parent; // 0x38
    uint8_t             unk40[0x18];
    float               scale;  // 0x58
};

// Reasoned: this scale (0x28) times the scales of all parents (from 0x08).
struct BGSSoundCategory_GetCategoryFrequency_Object
{
    float BGSSoundCategory_GetCategoryFrequency() const;

    uint64_t            unk00;
    BGSSoundCategory_GetCategoryFrequency_Node* node;  // 0x08
    uint8_t             unk10[0x18];
    float               scale; // 0x28
};

float BGSSoundCategory_GetCategoryFrequency_Object::BGSSoundCategory_GetCategoryFrequency() const
{
    float result = scale;
    for (const BGSSoundCategory_GetCategoryFrequency_Node* n = node; n; n = n->parent)
        result *= n->scale;
    return result;
}
}   // namespace ns_BGSSoundCategory_GetCategoryFrequency

// @f4 0x1404bd660
namespace ns_BGSSoundCategory_SetCategoryFrequency {
// src: RTTI - BGSSoundCategory. This is the sixth virtual slot, so the five before it are
// declared to keep the field offsets.
class BGSSoundCategory
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float unk28;

    void SetCategoryFrequency(float value);
};

void BGSSoundCategory::SetCategoryFrequency(float value)
{
    unk28 = value;
}
}   // namespace ns_BGSSoundCategory_SetCategoryFrequency

// @f4 0x1404bd670
namespace ns_BGSSoundCategory_GetCategoryAttenuation {
// Minimal private layouts, accepted while the shared headers lack them.
struct TESForm {
	virtual ~TESForm();
	void*    sourceFiles;
	unsigned flags;
	unsigned formID;
	void*    pFormExtra;
};

struct TESFullName {
	virtual ~TESFullName();
	const char* name;
};

struct BSISoundCategoryUtils {
	enum FadeType { kFadeIn, kFadeOut };
};

struct BSISoundCategory {
	virtual ~BSISoundCategory();
};

union StateFlags {
	unsigned short all;
	unsigned char  low;
	struct {
		unsigned char muted : 1;
	} bits;
};

struct BGSSoundCategoryData;

// View of the category from its sound-category interface subobject.
struct BGSSoundCategory : public BSISoundCategory {
	typedef BSISoundCategoryUtils::FadeType FadeType;
	BGSSoundCategoryData* pParentCategory;
	BGSSoundCategoryData* pSliderCategory;
	float                 fVolumeMult;
	float                 fSnapshotMult;
	float                 fCurrCompressionMult;
	float                 fFullyCompressedMult;
	float                 fFrequencyMult;
	float                 fMinFrequencyMult;
	unsigned              uiAppFlags;
	unsigned short        usAttenuation[6];
	StateFlags            usStateFlags;

	virtual unsigned short GetCategoryAttenuation(FadeType aeType) const;
};

// Full object layout, used to walk the parent chain.
struct BGSSoundCategoryData : public TESForm, public TESFullName {
	void*                 interfaceVtbl;
	BGSSoundCategoryData* pParentCategory;
	BGSSoundCategoryData* pSliderCategory;
	float                 fVolumeMult;
	float                 fSnapshotMult;
	float                 fCurrCompressionMult;
	float                 fFullyCompressedMult;
	float                 fFrequencyMult;
	float                 fMinFrequencyMult;
	unsigned              uiAppFlags;
	unsigned short        usAttenuation[6];
	StateFlags            usStateFlags;
};

// src: PC_PDB_2019 0x1404bd670
static inline bool TestBit(unsigned short value, unsigned char bit)
{
	return ((value >> bit) & 1) != 0;
}

static inline bool TestBitByte(const unsigned char& value, unsigned char bit)
{
	return ((value >> bit) & 1) != 0;
}

unsigned short BGSSoundCategory::GetCategoryAttenuation(FadeType aeType) const
{
	unsigned total = 0;
	if (aeType < 6) {
		total = usAttenuation[(unsigned)aeType];
	} else if (aeType == 6) {
		if (TestBit(usStateFlags.all, 3) || TestBit(usStateFlags.all, 1) || TestBit(usStateFlags.all, 2) || usStateFlags.bits.muted) {
			total = 4000;
		} else {
			const unsigned short* first = usAttenuation;
			const unsigned short* last = first + 6;
			for (; first != last; ++first)
				total += *first;
			BGSSoundCategoryData* parent = pParentCategory;
			if (total < 4000 && parent) do {
				if (TestBit(parent->usStateFlags.all, 2) || parent->usStateFlags.bits.muted) {
					total = 4000;
					break;
				}
				unsigned i = 0;
				const unsigned short* att = parent->usAttenuation;
				do {
					if (i > 2)
						total += *att;
					++att;
				} while (++i < 6);
				parent = parent->pParentCategory;
			} while (total < 4000 && parent);
		}
	}
	if (total > 10000)
		return 10000;
	return (unsigned short)total;
}
}   // namespace ns_BGSSoundCategory_GetCategoryAttenuation

// @f4 0x1404bd750
namespace ns_BGSSoundCategory_SetCategoryAttenuation {
// Reasoned: six 16-bit slots at 0x34; sets one when the index is in range.
struct BGSSoundCategory_SetCategoryAttenuation_Object
{
    void BGSSoundCategory_SetCategoryAttenuation(int32_t index, uint16_t value);

    uint8_t  unk00[0x34];
    uint16_t slots[6]; // 0x34
};

void BGSSoundCategory_SetCategoryAttenuation_Object::BGSSoundCategory_SetCategoryAttenuation(int32_t index, uint16_t value)
{
    if (index < 6)
        slots[(uint32_t)index] = value;
}
}   // namespace ns_BGSSoundCategory_SetCategoryAttenuation

// @f4 0x1404bd770
namespace ns_BGSSoundCategory_CategoryPaused {
struct ChainNode {
    char pad38[0x38];
    ChainNode* next;
    char pad40[0x30];
    uint8_t flags;
};

struct ChainOwner {
    char pad08[8];
    ChainNode* chain;
    char pad30[0x30];
    uint16_t flags;
};

// Reports whether the owner or any node in its chain is marked.
// src: reasoned name
bool BGSSoundCategory_CategoryPaused(ChainOwner* self)
{
    uint16_t flags = self->flags;
    uint8_t a = (uint8_t)(flags >> 3);
    uint8_t b = (uint8_t)(flags >> 2);
    bool result = (a & 1) != 0 || (b & 1) != 0;
    ChainNode* node = self->chain;
    while (!result && node != NULL)
    {
        result = ((node->flags >> 2) & 1) != 0;
        node = node->next;
    }
    return result;
}
}   // namespace ns_BGSSoundCategory_CategoryPaused

// @f4 0x1404bd7b0
namespace ns_BGSSoundCategory_CategoryMute {
class BGSLocalizedString {
    const char* data;
};
class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;
};
class BSISoundCategory {
public:
    virtual bool CategoryMute() const = 0;
};
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual bool CategoryMute() const;
    BGSSoundCategory* parent;
    BGSSoundCategory* volumeOverride;
    float settingsVolume;
    float categoryVolume;
    float volumeMultiplier;
    float cnam;
    float runtimeMultiplier;
    float mnam;
    uint32_t fnam;
    uint16_t attenuation[6];
    uint16_t state;
    bool LocallyMuted() const { return (state & 2) != 0; }
    bool Muted() const { return (state & 1) != 0; }
};

// src: PC_PDB_2019 0x1404bd7b0
bool BGSSoundCategory::CategoryMute() const
{
    bool muted = LocallyMuted() || Muted();
    for (const BGSSoundCategory* ancestor = parent; !muted && ancestor; ancestor = ancestor->parent)
        muted = ancestor->Muted();
    return muted;
}
}   // namespace ns_BGSSoundCategory_CategoryMute

// @f4 0x1404bd7f0
namespace ns_BGSSoundCategory_SetCategoryPaused {
class TESForm {
public:
    virtual ~TESForm();
    char formData[24];
};

class TESFullName {
public:
    virtual ~TESFullName();
    char nameData[8];
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
    virtual void SetCategoryPaused(bool abPaused, bool abExclusive) = 0;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual void SetCategoryPaused(bool abPaused, bool abExclusive);

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
};

// src: PC_PDB_2019 0x1404bd7f0
void BGSSoundCategory::SetCategoryPaused(bool abPaused, bool abExclusive)
{
    const unsigned short usFlag = abExclusive ? 8 : 4;
    usStateFlags = abPaused ? (usStateFlags | usFlag) : (usStateFlags & ~usFlag);
}
}   // namespace ns_BGSSoundCategory_SetCategoryPaused

// @f4 0x1404bd830
namespace ns_BGSSoundCategory_SetCategoryMute {
struct C { unsigned char pad[0x40]; unsigned short flags; };
void SetCategoryMute(C* self, bool set, bool high) { unsigned short bit = high ? 2 : 1; C* q=self; q->flags = (unsigned short)(set ? (q->flags | bit) : (q->flags & ~bit)); }
}   // namespace ns_BGSSoundCategory_SetCategoryMute

// @f4 0x1404bd860
namespace ns_BGSSoundCategory_GetMinFrequencyMult {
// src: RTTI for BGSSoundCategory, reasoned maximum along the category chain.
float GetMaximumSoundCategoryValue(const void *category) {
  const uint8_t *object = static_cast<const uint8_t *>(category);
  const uint8_t *node = *reinterpret_cast<const uint8_t *const *>(object + 8);
  float value = *reinterpret_cast<const float *>(object + 0x2C);
  while (node) {
    float candidate = *reinterpret_cast<const float *>(node + 0x5C);
    if (!(value > candidate))
      value = candidate;
    node = *reinterpret_cast<const uint8_t *const *>(node + 0x38);
  }
  return value;
}
}   // namespace ns_BGSSoundCategory_GetMinFrequencyMult

// @f4 0x1404bd890
namespace ns_BGSSoundCategory_GetBlockSpeedChange {
struct Object
{
    uint32_t BGSSoundCategory_GetBlockSpeedChange() const;

    uint8_t unk00[0x30];
    uint32_t unkBits : 2; // 0x30
    uint32_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object::BGSSoundCategory_GetBlockSpeedChange() const
{
    return flag;
}
}   // namespace ns_BGSSoundCategory_GetBlockSpeedChange

// @f4 0x1404bd8a0
namespace ns_BGSSoundCategory_GetSkipOPMOverrides {
struct Object
{
    uint32_t BGSSoundCategory_GetSkipOPMOverrides() const;

    uint8_t unk00[0x30];
    uint32_t unkBits : 5; // 0x30
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object::BGSSoundCategory_GetSkipOPMOverrides() const
{
    return flag;
}
}   // namespace ns_BGSSoundCategory_GetSkipOPMOverrides

// @f4 0x1404bd8b0
namespace ns_BGSSoundCategory_GetDebugID {
// The record that holds this part at 0x30 (virtual 0x1d0).
class BGSSoundCategory_GetDebugID_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();    virtual void Run();
};

struct BGSSoundCategory_GetDebugID_Inner
{
    void BGSSoundCategory_GetDebugID();
};

void BGSSoundCategory_GetDebugID_Inner::BGSSoundCategory_GetDebugID()
{
    reinterpret_cast<BGSSoundCategory_GetDebugID_Outer*>(reinterpret_cast<char*>(this) - 0x30)->Run();
}
}   // namespace ns_BGSSoundCategory_GetDebugID

// @f4 0x1404bd8d0
namespace ns_BGSSoundCategory_LoadVolumeFromSettings {
// src: reasoned name - the state block whose volume field this sets.
class AudioState
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
};

void BGSSoundCategory_LoadVolumeFromSettings(AudioState* state, float value)
{
    state->unk48 = value;
}
}   // namespace ns_BGSSoundCategory_LoadVolumeFromSettings

// @f4 0x1404bd910
namespace ns_BGSSoundCategoryUtils_AddRemoveVolumeChangedSink {
struct RegistrationLists;
struct RegistrationEntry;

extern RegistrationLists BGSSoundCategoryUtils_MenuVolChangedSrc;

void BSTEventSource_RegisterSink_BGSSoundCategoryUtils(RegistrationLists* lists, RegistrationEntry* entry);
void BSTEventSource_UnregisterSink_BGSSoundCategoryUtils(RegistrationLists* lists, RegistrationEntry* entry);

void BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(RegistrationEntry* entry, bool registerEntry)
{
    if (registerEntry)
    {
        return BSTEventSource_RegisterSink_BGSSoundCategoryUtils(&BGSSoundCategoryUtils_MenuVolChangedSrc, entry);
    }
    return BSTEventSource_UnregisterSink_BGSSoundCategoryUtils(&BGSSoundCategoryUtils_MenuVolChangedSrc, entry);
}
}   // namespace ns_BGSSoundCategoryUtils_AddRemoveVolumeChangedSink

// @f4 0x1404bd930
namespace ns_BSTArray_ConstructItems_BGSSoundCategoryUtils {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_BGSSoundCategoryUtils(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSSoundCategoryUtils

// @f4 0x1404bd960
namespace ns_Find_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* a, const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key, uint32_t start, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor

// @f4 0x1404bd9b0
namespace ns_Find_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent

// @f4 0x1404bda20
namespace ns_IsInArray_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* a, const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ArrayEqualFunctor

// @f4 0x1404bda80
namespace ns_IsInArray_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent

// @f4 0x1404bdae0
namespace ns_BSTArray_ctor_BGSSoundCategoryUtils {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSSoundCategoryUtils(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSSoundCategoryUtils

// @f4 0x1404bdb20
namespace ns_BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1404BDB20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404BDB20();
};

// Starts unlocked with empty lists.
LockedLists1404BDB20::LockedLists1404BDB20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_ctor

// @f4 0x1404bdb90
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_ctor {
class TESForm;
class BGSSoundCategory;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategory, 134>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(134, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_ctor

// @f4 0x1404bdc20
namespace ns_BSTArray_dtor_BGSSoundCategoryUtils {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSSoundCategoryUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::BSTArray_dtor_BGSSoundCategoryUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSSoundCategoryUtils

// @f4 0x1404bdc80
namespace ns_BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor {
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSink;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSource {
    BSSpinLock lock;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray sinks;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray pendingRegisters;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSource::BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor

// @f4 0x1404bdd20
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_dtor {
class TESForm;
class BGSSoundCategory;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategory, 134>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(134);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_dtor

// @f4 0x1404bde00
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSSoundCategory (form type 0x86).
struct BGSSoundCategoryFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSSoundCategory_134_vftable; // ConcreteFormFactory<BGSSoundCategory, 134> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSSoundCategoryFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSSoundCategory,134> (scalar deleting destructor)
BGSSoundCategoryFormFactory* BGSSoundCategoryFormFactory_DeletingDestructor(BGSSoundCategoryFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSSoundCategory_134_vftable;
    IFormFactory_UnregisterFormFactory(0x86);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_scalar_deleting_dtor

// @f4 0x1404bde70
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_scalar_deleting_dtor {
struct MemoryManager;
struct SoundCategoryFactory
{
    const void** vtable;
};

extern const void* ConcreteFormFactory_BGSSoundCategory_134_vftable[]; // sound category factory vtable
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(SoundCategoryFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

SoundCategoryFactory* ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_scalar_deleting_dtor(SoundCategoryFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = ConcreteFormFactory_BGSSoundCategory_134_vftable;
    IFormFactory_UnregisterFormFactory(0x86);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_scalar_deleting_dtor

// @f4 0x1404bdee0
namespace ns_BGSSoundCategory_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSSoundCategory (src: RTTI)
struct BGSSoundCategory {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtable30;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7BSISoundCategory@@6B@
extern const void* const BSISoundCategory_vftable[];
// src: RTTI vtable ??_7BGSSoundCategory@@6B@
extern const void* const BGSSoundCategory_vftable_TESForm[];
// src: RTTI vtable ??_7BGSSoundCategory@@6BTESFullName@@@
extern const void* const BGSSoundCategory_vftable_TESFullName[];
void BSFixedStringCS_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSSoundCategory vtable)
BGSSoundCategory* BGSSoundCategory_ScalarDeletingDestructor(BGSSoundCategory* object, uint32_t flags)
{
    object->vtable = BGSSoundCategory_vftable_TESForm;
    object->vtableTESFullName = BGSSoundCategory_vftable_TESFullName;
    object->vtable30 = BSISoundCategory_vftable;
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSSoundCategory_scalar_deleting_dtor

// @f4 0x1404bdf70
namespace ns_BSISoundCategory_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundCategory_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundCategory_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundCategory_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSISoundCategory_scalar_deleting_dtor

// @f4 0x1404bdfc0
namespace ns_BSTArray_Add_BGSSoundCategoryUtils {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BGSSoundCategoryUtils(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSSoundCategoryUtils

// @f4 0x1404be020
namespace ns_BSTArray_AddUninitialized_BGSSoundCategoryUtils {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSoundCategoryUtils

// @f4 0x1404be080
namespace ns_BSTArray_Clear_BGSSoundCategoryUtils {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSSoundCategoryUtils

// @f4 0x1404be0b0
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_Create {
class MemoryManager;
class BGSSoundCategory;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSSoundCategory* BGSSoundCategory_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSSoundCategory, static_cast<ENUM_FORM_ID>(134)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSSoundCategory* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSSoundCategory* ConcreteFormFactory<BGSSoundCategory, static_cast<ENUM_FORM_ID>(134)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x78;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSSoundCategory_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_Create

// @f4 0x1404be110
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundCategoryFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x86);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_GetFormID

// @f4 0x1404be120
namespace ns_ConcreteFormFactory_BGSSoundCategory_134_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSSoundCategory_134_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategory_134_GetFormName

// @f4 0x1404be130
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundCategoryFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectCategory

// @f4 0x1404be140
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectName

// @f4 0x1404be150
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSSoundCategoryFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x60);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_GetObjectType

// @f4 0x1404be160
namespace ns_BSISoundCategoryUtils_IsExclusiveFadeType {
bool BSISoundCategoryUtils_IsExclusiveFadeType(unsigned int value)
{
    return value <= 0x2u;
}
}   // namespace ns_BSISoundCategoryUtils_IsExclusiveFadeType

// @f4 0x1404be170
namespace ns_BSTArray_MoveItems_BGSSoundCategoryUtils {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BGSSoundCategoryUtils

// @f4 0x1404be1a0
namespace ns_BSTEventSource_Notify_BGSSoundCategoryUtils {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_BGSSoundCategoryUtils(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_BGSSoundCategoryUtils(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Notify_BGSSoundCategoryUtils

// @f4 0x1404be550
namespace ns_BSTEventSource_RegisterSink_BGSSoundCategoryUtils {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_BGSSoundCategoryUtils(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RegisterSink_BGSSoundCategoryUtils

// @f4 0x1404be700
namespace ns_BSTArray_RemoveFast_BGSSoundCategoryUtils {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSSoundCategoryUtils(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::BSTArray_RemoveFast_BGSSoundCategoryUtils(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSSoundCategoryUtils

// @f4 0x1404be780
namespace ns_BSTEventSource_UnregisterSink_BGSSoundCategoryUtils {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BGSSoundCategoryUtils(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_BGSSoundCategoryUtils(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BGSSoundCategoryUtils(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_BGSSoundCategoryUtils

// @f4 0x1429d0780
namespace ns_init_BGSSoundCategoryUtils_MenuVolChangedSrc {
// src: PC_PDB_2019 0x1429d0780
// BGSSoundCategoryUtils::`dynamic initializer for 'MenuVolChangedSrc''
// Shared/TESForms/Gameplay/BGSSoundCategory.cpp

extern volatile unsigned long long BGSSoundCategoryUtils_MenuVolChangedSrc;
extern volatile unsigned int BGSSoundCategoryUtils_MenuVolChangedSrc_mLock_uiLockCount;
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pSinksA_pBuffer[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pSinksA_iSize[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingRegistersA_pBuffer[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingRegistersA_iSize[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingUnregistersA_pBuffer[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingUnregistersA_iSize[];
extern char BGSSoundCategoryUtils_MenuVolChangedSrc_cNotifying[];
extern void atexit_BGSSoundCategoryUtils_MenuVolChangedSrc();

extern "C" {
    void BSTArrayHeapAllocator_ctor(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void BSTArrayBase_ctor(void*);   // BSTArrayBase::BSTArrayBase
}

namespace BGSSoundCategoryUtils {
void dynamic_initializer_for_MenuVolChangedSrc() {
    BGSSoundCategoryUtils_MenuVolChangedSrc_mLock_uiLockCount = 0;
    unsigned long long guard = BGSSoundCategoryUtils_MenuVolChangedSrc;
    (void)guard;
    BSTArrayHeapAllocator_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pSinksA_pBuffer);
    BSTArrayBase_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(BGSSoundCategoryUtils_MenuVolChangedSrc_pPendingUnregistersA_iSize);
    *(char*)BGSSoundCategoryUtils_MenuVolChangedSrc_cNotifying = 0;
    atexit(atexit_BGSSoundCategoryUtils_MenuVolChangedSrc);
}
}
}   // namespace ns_init_BGSSoundCategoryUtils_MenuVolChangedSrc

// @f4 0x1429d0800
namespace ns_init_sSoundCategoryFactory {
extern void* sSoundCategoryFactory;
extern void* ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundCategoryFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundCategoryFactory()
{
	IFormFactory_RegisterFormFactory(0x86, &sSoundCategoryFactory);
	sSoundCategoryFactory = ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_vftable;
	atexit_atonexit(atexit_sSoundCategoryFactory);
}
}   // namespace ns_init_sSoundCategoryFactory

// @f4 0x142b6bf30
namespace ns_atexit_BGSSoundCategoryUtils_MenuVolChangedSrc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSSoundCategoryUtils_MenuVolChangedSrc;
void BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor(void *object);

void atexit_BGSSoundCategoryUtils_MenuVolChangedSrc() { BSTEventSource_BGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent_dtor(&BGSSoundCategoryUtils_MenuVolChangedSrc); }
}   // namespace ns_atexit_BGSSoundCategoryUtils_MenuVolChangedSrc
