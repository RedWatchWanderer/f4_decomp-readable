// Functions of shared/tesforms/gameplay/BGSSoundDescriptorForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1404bea90
namespace ns_BGSSoundDescriptorForm_ctor {
// A form that describes a sound; only the fields this constructor writes.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
struct BGSSoundDescriptorForm
{
    void* vtable;                 // 0x00
    unsigned char unknown08[0x12]; // 0x08
    unsigned char field1a;        // 0x1a
    unsigned char unknown1b[5];   // 0x1b
    void* field20;                // 0x20
    void* field28;                // 0x28

    BGSSoundDescriptorForm();
};

extern "C" unsigned char BGSSoundDescriptorForm_vftable_TESForm[];  // src: RTTI - BGSSoundDescriptorForm vtable
extern "C" unsigned char BGSSoundDescriptorForm_vftable_BSISoundDescriptor[];  // src: reasoned name - default sound data
extern "C" void TESForm_ctor(void* form);

// Constructs the form: initializes the base form, installs the vtable and the
// default sound data.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
BGSSoundDescriptorForm::BGSSoundDescriptorForm()
{
    TESForm_ctor(this);
    this->vtable = BGSSoundDescriptorForm_vftable_TESForm;
    this->field20 = BGSSoundDescriptorForm_vftable_BSISoundDescriptor;
    this->field28 = 0;
    this->field1a = 0x84;
}
}   // namespace ns_BGSSoundDescriptorForm_ctor

// @f4 0x1404bead0
namespace ns_BGSSoundDescriptorForm_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* BGSSoundDescriptorForm_vftable_TESForm[];
extern void* BGSSoundDescriptorForm_vftable_BSISoundDescriptor[];
void BGSSoundDescriptorForm_ClearData(Object* apThis);
extern void* BSISoundDescriptor_vftable[];
void TESForm_dtor(Object* apThis);

void BGSSoundDescriptorForm_dtor(Object* apThis)
{
	apThis->pVtable = BGSSoundDescriptorForm_vftable_TESForm;
	apThis->pVtable20 = BGSSoundDescriptorForm_vftable_BSISoundDescriptor;
	BGSSoundDescriptorForm_ClearData(apThis);
	apThis->pVtable20 = BSISoundDescriptor_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSSoundDescriptorForm_dtor

// @f4 0x1404beb20
namespace ns_BGSSoundDescriptorForm_InitItemImpl {
extern "C" void TESForm_SetInitialized(void* self, uint8_t flag);

struct BGSSoundDescriptorForm_InitItemImpl_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void BGSSoundDescriptorForm_InitItemImpl(BGSSoundDescriptorForm_InitItemImpl_Struct* self)
{
    uint32_t flags = self->unk10;
    uint8_t bit = static_cast<uint8_t>(flags >> 3) & 1;
    if (bit != 0) {
        return;
    }
    void* obj = self->unk28;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[5]);
        func(obj, self);
    }
    TESForm_SetInitialized(self, 1);
}
}   // namespace ns_BGSSoundDescriptorForm_InitItemImpl

// @f4 0x1404beb60
namespace ns_BGSSoundDescriptorForm_ClearData {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual unsigned int GetType() const;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> SoundDescriptorFactory;

class BGSSoundDescriptorForm
{
public:
    virtual ~BGSSoundDescriptorForm();
    virtual void ClearData();

    char pad08[0x28 - 0x08];
    BGSSoundDescriptor* pImpl;        // +28
};

// src: PC_PDB_2019 0x1404beb60
void BGSSoundDescriptorForm::ClearData()
{
    if (pImpl)
    {
        const unsigned int uiType = pImpl->GetType();
        BGSSoundDescriptor* pObject = pImpl;
        const SoundDescriptorFactory::Entry* pEntry = BSTSingletonImplicit<SoundDescriptorFactory>::QInstance().Find(uiType);
        if (pEntry)
        {
            const IBSTCreator<BGSSoundDescriptor>* pCreator = pEntry->pValue;
            if (pCreator)
                pCreator->Destroy(pObject);
        }
        pImpl = 0;
    }
}
}   // namespace ns_BGSSoundDescriptorForm_ClearData

// @f4 0x1404bec30
namespace ns_BGSSoundDescriptorForm_Load {
// src: RTTI (BGSSoundDescriptorForm, vtable slot 9). Loads a sound descriptor
// form from the plugin file: reads every chunk, creates the descriptor from
// its type and records the descriptor's category in a global set.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class BSSoundDescriptor
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void LoadData(TESFile* file);

    uint64_t unk08;
    uint32_t category;           // +0x10
};

class DescriptorCreator
{
public:
    virtual void V00(); virtual BSSoundDescriptor* Create();
};

struct CreatorEntry
{
    uint32_t key;
    uint32_t pad04;
    DescriptorCreator* creator;  // +0x08
    CreatorEntry* next;          // +0x10
};

struct DescriptorFactory
{
    CreatorEntry* Find(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        CreatorEntry* result = 0;
        if (entries) {
            CreatorEntry* entry = &entries[size_t(hash) & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;           // +0x0c
    uint32_t freeCount;          // +0x10
    uint32_t freeIndex;          // +0x14
    CreatorEntry* sentinel;      // +0x18
    uint64_t unk20[24];
    CreatorEntry* entries;       // +0xe0
};

struct CategoryEntry
{
    uint32_t key;
    uint32_t pad04;
    CategoryEntry* next;         // +0x08
};

struct CategorySet
{
    void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();

    CategoryEntry* GetFreeEntry()
    {
        CategoryEntry* result = 0;
        if (freeCount) {
            do {
                freeIndex = (freeIndex - 1) & (capacity - 1);
                CategoryEntry* entry = &entries[freeIndex];
                if (!entry->next)
                    result = entry;
            } while (!result);
            --freeCount;
        }
        return result;
    }

    uint32_t unk00;
    uint32_t capacity;           // +0x04
    uint32_t freeCount;          // +0x08
    uint32_t freeIndex;          // +0x0c
    CategoryEntry* sentinel;     // +0x10
    uint64_t unk18;
    CategoryEntry* entries;      // +0x20
};

extern CategorySet AlternatesA_at_8;

class SoundFormPart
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

    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);

    uint64_t unk08[4];
};

class BGSSoundDescriptorForm : public SoundFormPart
{
public:
    bool Load(TESFile* file);

    BSSoundDescriptor* descriptor;   // +0x28
};

int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
DescriptorFactory* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();

bool BGSSoundDescriptorForm::Load(TESFile* file)
{
    bool ok = true;
    TESForm_LoadForm(file);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_uint(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, file);
            }
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'MANC':
            {
                uint32_t type = 0;
                TESFile_GetChunkData_uint(file, &type, 4);
                BSSoundDescriptor* created = 0;
                CreatorEntry* found = BSTSingletonImplicit_QInstance_BGSSoundDescriptor()->Find(type);
                if (found) {
                    DescriptorCreator* creator = found->creator;
                    if (creator)
                        created = creator->Create();
                }
                descriptor = created;
                if (created) {
                if (TESFile_NextChunk(file))
                    descriptor->LoadData(file);
                uint32_t key = descriptor->category;
                if (!key)
                    break;
                CategorySet* set = &AlternatesA_at_8;
                uint32_t hash = HashKey(key);
                for (;;) {
                    CategoryEntry* table = set->entries;
                    if (table) {
                        CategoryEntry* bucket = &table[size_t(hash) & (set->capacity - 1)];
                        if (!bucket->next) {
                            CategoryEntry* end = set->sentinel;
                            bucket->key = key;
                            bucket->next = end;
                            --set->freeCount;
                            goto inserted;
                        }
                        CategoryEntry* entry = bucket;
                        do {
                            if (entry->key == key)
                                goto inserted;
                            entry = entry->next;
                        } while (entry != set->sentinel);
                        CategoryEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            CategoryEntry* home = &table[size_t(HashKey(bucket->key)) & (set->capacity - 1)];
                            if (bucket == home) {
                                CategoryEntry* next = bucket->next;
                                freeEntry->key = key;
                                freeEntry->next = next;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                                home->next = freeEntry;
                                bucket->next = set->sentinel;
                                bucket->key = key;
                            }
                            goto inserted;
                        }
                    }
                    set->BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
                }
            inserted:;
                } else {
                    ok = false;
                }
            }
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return ok;
}
}   // namespace ns_BGSSoundDescriptorForm_Load

// @f4 0x1404bf030
namespace ns_BGSSoundDescriptorForm_InitSDM {
extern uint8_t s_AltsIniter;
void* MainStatus_RegisterForStageEvents(void*);

void* BGSSoundDescriptorForm_InitSDM(void) {
    return MainStatus_RegisterForStageEvents(&s_AltsIniter);
}
}   // namespace ns_BGSSoundDescriptorForm_InitSDM

// @f4 0x1404bf050
namespace ns_BGSSoundDescriptorForm_GetClassFormType {
// Returns the fixed size of the buffer this class family allocates.
int32_t BGSSoundDescriptorForm_GetClassFormType()
{
    return 0x84;
}
}   // namespace ns_BGSSoundDescriptorForm_GetClassFormType

// @f4 0x1404bf060
namespace ns_BGSSoundDescriptorForm_GetMaxAudibleDistance {
class BGSSoundDescriptorForm_GetMaxAudibleDistance_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual float GetValue(); // 0x40
};

// Reasoned: the value of the source at 0x28, or 0.
struct BGSSoundDescriptorForm_GetMaxAudibleDistance_Owner
{
    float BGSSoundDescriptorForm_GetMaxAudibleDistance() const;

    uint8_t               unk00[0x28];
    BGSSoundDescriptorForm_GetMaxAudibleDistance_Source* source; // 0x28
};

float BGSSoundDescriptorForm_GetMaxAudibleDistance_Owner::BGSSoundDescriptorForm_GetMaxAudibleDistance() const
{
    if (source)
        return source->GetValue();
    return 0.0f;
}
}   // namespace ns_BGSSoundDescriptorForm_GetMaxAudibleDistance

// @f4 0x1404bf080
namespace ns_BGSSoundDescriptorForm_GetIsLoop {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool BGSSoundDescriptorForm_GetIsLoop() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_GetIsLoop() const
{
    return part && part->Check();
}
}   // namespace ns_BGSSoundDescriptorForm_GetIsLoop

// @f4 0x1404bf0b0
namespace ns_BGSSoundDescriptorForm_HasChildForm {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool BGSSoundDescriptorForm_HasChildForm() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_HasChildForm() const
{
    return part && part->Check();
}
}   // namespace ns_BGSSoundDescriptorForm_HasChildForm

// @f4 0x1404bf0e0
namespace ns_BGSSoundDescriptorForm_SetFormEditorID {
class BGSSoundDescriptorForm;

void BGSAudio_RegisterSoundForm(const char* editorID, BGSSoundDescriptorForm* descriptor);

// src: BGSSoundDescriptorForm primary vtable and TESForm::SetFormEditorID.
bool SetSoundDescriptorFormEditorID(BGSSoundDescriptorForm* descriptor, const char* editorID)
{
    BGSAudio_RegisterSoundForm(editorID, descriptor);
    return true;
}
}   // namespace ns_BGSSoundDescriptorForm_SetFormEditorID

// @f4 0x1404bf100
namespace ns_BGSSoundDescriptorForm_DoAudibilityTest {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoAudibilityTest() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoAudibilityTest() const
{
    return part && part->Check();
}
}   // namespace ns_BGSSoundDescriptorForm_DoAudibilityTest

// @f4 0x1404bf130
namespace ns_BGSSoundDescriptorForm_DoResolve {
struct BGSSoundDescriptorForm_DoResolve_Out
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

class BGSSoundDescriptorForm_DoResolve_Handler
{
public:
    virtual void Unk00();
    virtual bool Handle(BGSSoundDescriptorForm_DoResolve_Out* out); // 0x08
};

// Reasoned: the record holding this part at 0x0c stores a value at 0x00.
struct BGSSoundDescriptorForm_DoResolve_Outer
{
    uint32_t value;
};

// Fills in the record's value and asks the handler (at 0x08); false without a handler.
struct BGSSoundDescriptorForm_DoResolve_Inner
{
    bool BGSSoundDescriptorForm_DoResolve(BGSSoundDescriptorForm_DoResolve_Out* out);

    uint64_t                unk00;
    BGSSoundDescriptorForm_DoResolve_Handler* handler; // 0x08
};

bool BGSSoundDescriptorForm_DoResolve_Inner::BGSSoundDescriptorForm_DoResolve(BGSSoundDescriptorForm_DoResolve_Out* out)
{
    if (handler)
    {
        out->value = reinterpret_cast<const BGSSoundDescriptorForm_DoResolve_Outer*>(reinterpret_cast<const char*>(this) - 0xc)->value;
        return handler->Handle(out);
    }
    return false;
}
}   // namespace ns_BGSSoundDescriptorForm_DoResolve

// @f4 0x1404bf160
namespace ns_BGSSoundDescriptorForm_DoMultiResolve {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoMultiResolve() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoMultiResolve() const
{
    return part && part->Check();
}
}   // namespace ns_BGSSoundDescriptorForm_DoMultiResolve

// @f4 0x1404bf190
namespace ns_BGSSoundDescriptorForm_DoGetMultiResolves {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoGetMultiResolves() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoGetMultiResolves() const
{
    return part && part->Check();
}
}   // namespace ns_BGSSoundDescriptorForm_DoGetMultiResolves

// @f4 0x1404bf1c0
namespace ns_BGSSoundDescriptorForm_lambda_68d59e00_operator_call {
struct PlayableForm;
struct PlaybackManager;
struct PlaybackCallback;
struct CommandContext;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
};

struct PlaybackForm : Form
{
    void* playableVtable;

    PlayableForm* Playable() { return reinterpret_cast<PlayableForm*>(&playableVtable); }
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
PlaybackManager* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(PlaybackManager* manager, PlayableForm* playable, float delay, uint32_t flags, PlaybackCallback* callback);

uint32_t BGSSoundDescriptorForm_lambda_68d59e00_operator_call(CommandContext*, uint32_t formId)
{
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form && form->type == 0x84)
    {
        PlayableForm* playable = static_cast<PlaybackForm*>(form)->Playable();
        BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), playable, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace ns_BGSSoundDescriptorForm_lambda_68d59e00_operator_call

// @f4 0x1404bf220
namespace ns_BGSSoundDescriptorForm_lambda_68d59e00_helper_func_cdecl {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

Object* TESForm_GetFormByNumericID();
void* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(void*, void*, float, int, __int64);

uint32_t BGSSoundDescriptorForm_lambda_68d59e00_helper_func_cdecl()
{
    Object* result = (Object*)TESForm_GetFormByNumericID();
    if (result != 0 && result->m1a == 0x84)
    {
        BSAudioManager_PrecacheDescriptor((BSAudioManager_QInstance()), &result->m20, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace ns_BGSSoundDescriptorForm_lambda_68d59e00_helper_func_cdecl

// @f4 0x1404bf290
namespace ns_BSTSetBase_ForEach_lambda_68d59e00 {
void BSTScatterTableBase_ForEachImpl_lambda_68d59e00(void* self, void** value);

void BSTSetBase_ForEach_lambda_68d59e00(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_68d59e00((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_68d59e00

// @f4 0x1404bf2b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_68d59e00 {
// src: PC_PDB_2019 0x1404bf2b0
class BSISoundDescriptor { public: struct ExtraResolutionData; };
class TESForm {
public:
    char formState[0x1a];
    unsigned char type;
    char remaining[5];
    static TESForm* GetFormByNumericID(unsigned id);
};
class SoundDescriptorForm : public TESForm { public: BSISoundDescriptor descriptor; };
class BSAudioManager {
public:
    void PrecacheDescriptor(const BSISoundDescriptor&, float, unsigned, BSISoundDescriptor::ExtraResolutionData*);
};
BSAudioManager* BSAudioManager_QInstance();
struct FormEntry { unsigned id; FormEntry* next; };
struct Iterator {
    FormEntry* current;
    FormEntry* end;
    Iterator() : current(0), end(0) {}
    void Start(FormEntry* first, FormEntry* last) {
        current = first;
        end = last;
        bool found = false;
        while (!found && current < end) {
            if (current->next) found = true;
            else ++current;
        }
    }
    void Advance() { do { ++current; } while (current < end && !current->next); }
};
struct FormSet {
    unsigned freeCount;
    unsigned capacity;
    char tableState[24];
    FormEntry* entries;
    void BSTScatterTableBase_ForEachImpl_lambda_68d59e00(const void* functor) const;
};
void FormSet::BSTScatterTableBase_ForEachImpl_lambda_68d59e00(const void*) const {
    Iterator it;
    if (entries) it.Start(entries, entries + capacity);
    FormEntry* stop = entries ? entries + capacity : 0;
    while (it.current != stop) {
        TESForm* form = TESForm::GetFormByNumericID(it.current->id);
        if (form && form->type == 0x84)
            BSAudioManager_QInstance()->PrecacheDescriptor(static_cast<SoundDescriptorForm*>(form)->descriptor, 0.0f, 0x200, 0);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_68d59e00

// @f4 0x1404bf380
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm

// @f4 0x1404bf3f0
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_ctor {
class TESForm;
class BGSSoundDescriptorForm;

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
ConcreteFormFactory<BGSSoundDescriptorForm, 132>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(132, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_ctor

// @f4 0x1404bf480
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_dtor {
class TESForm;
class BGSSoundDescriptorForm;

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
ConcreteFormFactory<BGSSoundDescriptorForm, 132>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(132);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_dtor

// @f4 0x1404bf4f0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68d59e00_operator_call {
// The object looked up from the id.  src: reasoned name
struct LookedUpObject {
    char pad00[0x1a];
    uint8_t type;        // +0x1a
    char pad1b[5];
    char field20;        // +0x20
};

// The key holding the numeric id.  src: reasoned name
struct IdKey {
    uint32_t value;      // +0x00
};

extern "C" LookedUpObject* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_PrecacheDescriptor(void* manager, void* target, float delta, uint32_t flags, uint64_t extra);

// Looks the id up and, for the expected type, schedules the update.
// src: reasoned name
int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_68d59e00_operator_call(void* unused, const IdKey* key)
{
    LookedUpObject* object = TESForm_GetFormByNumericID(key->value);
    if (object != NULL && object->type == 0x84)
        BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), &object->field20, 0.0f, 0x200, 0);

    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68d59e00_operator_call

// @f4 0x1404bf550
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSSoundDescriptorForm (form type 0x84).
struct BGSSoundDescriptorFormFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSSoundDescriptorForm_132_vftable; // ConcreteFormFactory<BGSSoundDescriptorForm, 132> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSSoundDescriptorFormFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSSoundDescriptorForm,132> (scalar deleting destructor)
BGSSoundDescriptorFormFormFactory* BGSSoundDescriptorFormFormFactory_DeletingDestructor(BGSSoundDescriptorFormFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSSoundDescriptorForm_132_vftable;
    IFormFactory_UnregisterFormFactory(0x84);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_scalar_deleting_dtor

// @f4 0x1404bf5c0
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundDescriptorForm {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSSoundDescriptorForm_132_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSSoundDescriptorForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSSoundDescriptorForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSSoundDescriptorForm_132_vftable;
    IFormFactory_UnregisterFormFactory(132);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundDescriptorForm

// @f4 0x1404bf630
namespace ns_AlternatesInitializer_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MainStatus_StageEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AlternatesInitializer_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MainStatus_StageEvent_vftable;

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
}   // namespace ns_AlternatesInitializer_scalar_deleting_dtor

// @f4 0x1404bf680
namespace ns_BGSSoundDescriptorForm_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSSoundDescriptorForm (src: RTTI)
struct BGSSoundDescriptorForm {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSISoundDescriptor;
};

// src: RTTI vtable ??_7BSISoundDescriptor@@6B@
extern const void* const BSISoundDescriptor_vftable[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6B@
extern const void* const BGSSoundDescriptorForm_vftable_TESForm[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6BBSISoundDescriptor@@@
extern const void* const BGSSoundDescriptorForm_vftable_BSISoundDescriptor[];
void BGSSoundDescriptorForm_ClearData(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSSoundDescriptorForm vtable)
BGSSoundDescriptorForm* BGSSoundDescriptorForm_ScalarDeletingDestructor(BGSSoundDescriptorForm* object, uint32_t flags)
{
    object->vtable = BGSSoundDescriptorForm_vftable_TESForm;
    object->vtableBSISoundDescriptor = BGSSoundDescriptorForm_vftable_BSISoundDescriptor;
    BGSSoundDescriptorForm_ClearData(object);
    object->vtableBSISoundDescriptor = BSISoundDescriptor_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSSoundDescriptorForm_scalar_deleting_dtor

// @f4 0x1404bf700
namespace ns_BSTCreateFactoryManager_unsigned_int_BGSSoundDescriptor_8_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
FactoryCreator* BSTFactoryManager_GetFactory_BGSSoundDescriptor(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BGSSoundDescriptor(BSTSingletonImplicit_QInstance_BGSSoundDescriptor(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BGSSoundDescriptor_8_Create

// @f4 0x1404bf740
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_Create {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* BGSSoundDescriptorForm_vftable_TESForm[];
extern const void* BGSSoundDescriptorForm_vftable_BSISoundDescriptor[];

// A TESForm (0x20 bytes) followed by its BSISoundDescriptor interface.  src: RTTI
class BGSSoundDescriptorForm {
public:
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    const void* const* soundDescriptorVtable;
    void* impl;
};

void TESForm_ctor(BGSSoundDescriptorForm* form);

// The factory that creates the forms of one type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory {
public:
    virtual T* DoCreate();
};

// Allocates and constructs a BGSSoundDescriptorForm (form type 0x84).
// src: RTTI (slot 1 of the ConcreteFormFactory<BGSSoundDescriptorForm,132> vtable; named like its siblings)
template <>
BGSSoundDescriptorForm* ConcreteFormFactory<BGSSoundDescriptorForm, 132>::DoCreate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSSoundDescriptorForm* form = static_cast<BGSSoundDescriptorForm*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSSoundDescriptorForm), 0, false));
    if (form) {
        TESForm_ctor(form);
        form->impl = 0;
        form->vtable = BGSSoundDescriptorForm_vftable_TESForm;
        form->formType = 0x84;
        form->soundDescriptorVtable = BGSSoundDescriptorForm_vftable_BSISoundDescriptor;
        return form;
    }
    return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_Create

// @f4 0x1404bf7c0
namespace ns_BSTCreateFactoryManager_unsigned_int_BGSSoundDescriptor_8_Destroy {
// src: RTTI (class key)
class BGSSoundDescriptor;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<uint32_t, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> BGSSoundDescriptorFactoryManager;

template <>
class BSTFactoryManager<uint32_t, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BGSSoundDescriptor>* BSTFactoryManager_GetFactory_BGSSoundDescriptor(uint32_t& key);
};

template <>
class BSTSingletonImplicit<BGSSoundDescriptorFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSSoundDescriptorFactoryManager* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BGSSoundDescriptor with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8>::Destroy(uint32_t& key, BGSSoundDescriptor* object)
{
    IBSTCreator<BGSSoundDescriptor>* factory = BSTSingletonImplicit<BGSSoundDescriptorFactoryManager>::BSTSingletonImplicit_QInstance_BGSSoundDescriptor()->BSTFactoryManager_GetFactory_BGSSoundDescriptor(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BGSSoundDescriptor_8_Destroy

// @f4 0x1404bf810
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm_2(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundDescriptorForm_2

// @f4 0x1404bf870
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundDescriptor {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BGSSoundDescriptor(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0xd8);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundDescriptor

// @f4 0x1404bf910
namespace ns_BSTFactoryManager_GetFactory_BGSSoundDescriptor {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BGSSoundDescriptor

// @f4 0x1404bf9a0
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundDescriptorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundDescriptorFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x84);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_GetFormID

// @f4 0x1404bf9b0
namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSSoundDescriptorForm_132_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundDescriptorForm_132_GetFormName

// @f4 0x1404bf9c0
namespace ns_BGSSoundDescriptor_GetIsLoop {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BGSSoundDescriptor_GetIsLoop(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace ns_BGSSoundDescriptor_GetIsLoop

// @f4 0x1404bf9d0
namespace ns_BGSSoundDescriptor_GetMaxAudibleDistance {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BGSSoundDescriptor_GetMaxAudibleDistance(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace ns_BGSSoundDescriptor_GetMaxAudibleDistance

// @f4 0x1404bf9e0
namespace ns_BSISoundDescriptor_GetMultiResolves {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void BSISoundDescriptor_GetMultiResolves(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_BSISoundDescriptor_GetMultiResolves

// @f4 0x1404bf9f0
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundDescriptorForm {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundDescriptorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundDescriptorFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundDescriptorForm

// @f4 0x1404bfa00
namespace ns_ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_GetObjectName

// @f4 0x1404bfa10
namespace ns_ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_GetObjectType {
class BGSSoundDescriptorForm;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::GetObjectType() const
{
    return 94;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_GetObjectType

// @f4 0x1404bfa20
namespace ns_BGSSoundDescriptor_GetType {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BGSSoundDescriptor_GetType(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace ns_BGSSoundDescriptor_GetType

// @f4 0x1404bfa30
namespace ns_BGSSoundDescriptor_HasChildForm {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BGSSoundDescriptor_HasChildForm(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace ns_BGSSoundDescriptor_HasChildForm

// @f4 0x1404bfa40
namespace ns_BSTScatterTableKernel_HashToEntry_BGSSoundDescriptor {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSoundDescriptor(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSSoundDescriptor

// @f4 0x1404bfa60
namespace ns_BSISoundDescriptor_MultiResolve {
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1404bfa60
class BSISoundDescriptor
{
public:
    struct Resolution;
    struct ExtraResolutionData;

    bool MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const;

    // src: reasoned from the third virtual slot and the resolution arguments
    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& arResolution, ExtraResolutionData* apData) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const = 0;
};

// src: PC_PDB_2019 0x1404bfa60
bool BSISoundDescriptor::MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const
{
    return DoMultiResolve(arResolutionA, apData);
}
}   // namespace ns_BSISoundDescriptor_MultiResolve

// @f4 0x1404bfa70
namespace ns_AlternatesInitializer_ProcessEvent {
// addr: 0x1404bfa70
// src: reasoned; PC_PDB_2019 0x1404bfa70 (anonymous namespace AlternatesInitializer::ProcessEvent)

// The game's memory manager and the fence that tells whether it has been initialised.
class LocalMemoryManager
{
public:
    void Deallocate(void* pMemory, bool aligned);
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pMemory, bool aligned);
extern unsigned int MemoryManager_Instance_uiinitFence;

// The thread's current state slot.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's state for the scope and puts the old one back on the way out.
struct StateGuard
{
    unsigned int m_saved;
    StateGuard(unsigned int aState) throw() : m_saved(etMemContextS) { etMemContextS = aState; }
    ~StateGuard() throw() { etMemContextS = m_saved; }
};

// The set walker and the scatter table's trivial element destructor, both compiled
// out of line in this build.
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_68d59e00(const void* aTable, const void* aShim);
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(const unsigned int& aKey, const unsigned int& aValue);

// One slot of the alternate-forms set: the form id is both the key and the value of
// the set, and the link is null while the slot is unused.
struct AlternateSetEntry
{
    unsigned int m_id;      // 0x00
    void* m_next;           // 0x08
};

// The storage of BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>: the hash
// policy has no state, so the scatter table is the whole object.
class AlternateSet
{
public:
    template <class Functor>
    void ForEach(const Functor& aFunctor) const
    {
        const Functor* pFunctor = &aFunctor;
        BSTScatterTableBase_ForEachImpl_lambda_68d59e00(this, &pFunctor);
    }

    unsigned int m_size;            // 0x00
    unsigned int m_capacity;        // 0x04  slot count, a power of two
    unsigned int m_free;            // 0x08
    unsigned int m_limit;           // 0x0c
    void* m_chainEnd;               // 0x10
    unsigned char m_pad18[8];       // 0x18
    AlternateSetEntry* m_entries;   // 0x20  slot array
};

extern AlternateSet AlternatesA_at_8;

// What the visit does with one id. Its body belongs to the walker's instantiation,
// so only the empty functor is built here.
struct AlternateVisitor
{
    void operator()(const unsigned int& aID) const;
};

namespace MainStatus
{
    // The main loop's stage, and the event that reports a stage change.
    struct StageEvent
    {
        enum AppStage
        {
            kNone = 0,
            kPreLoad = 1,
            kPostLoad = 2
        };

        AppStage eStage;    // 0x00
    };
}

enum BSEventNotifyControl
{
    kContinue = 0,
    kStop = 1
};

template <class T>
class BSTEventSource;

// Watches the main loop's stage: when the game has finished loading, drop the set
// of alternate sound descriptors and give its slots back.
class LocalAlternatesInitializer
{
public:
    virtual BSEventNotifyControl AlternatesInitializer_ProcessEvent(const MainStatus::StageEvent& akEvent,
                                              BSTEventSource<MainStatus::StageEvent>* apSource);
};

BSEventNotifyControl LocalAlternatesInitializer::AlternatesInitializer_ProcessEvent(const MainStatus::StageEvent& akEvent,
                                                         BSTEventSource<MainStatus::StageEvent>* apSource)
{
    StateGuard guard(0x2Fu);

    if (akEvent.eStage == MainStatus::StageEvent::kPostLoad)
    {
        AlternatesA_at_8.ForEach(AlternateVisitor());

        AlternateSet& table = AlternatesA_at_8;
        if (table.m_entries)
        {
            AlternateSetEntry* slot = table.m_entries;
            unsigned int remaining = table.m_capacity;
            while (remaining != 0)
            {
                --remaining;
                if (slot->m_next)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(slot->m_id, slot->m_id);
                    slot->m_next = 0;
                }
                ++slot;
            }

            slot = table.m_entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slot, false);
            table.m_entries = 0;
            table.m_capacity = 0;
        }
        else
            table.m_capacity = 0;
        table.m_free = 0;
        table.m_limit = 0;
    }

    return kContinue;
}
}   // namespace ns_AlternatesInitializer_ProcessEvent

// @f4 0x1429d0830
namespace ns_init_AlternatesA {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_AlternatesA();

void init_AlternatesA()
{
    atexit_atonexit(atexit_AlternatesA);
}
}   // namespace ns_init_AlternatesA

// @f4 0x1429d0840
namespace ns_init_sSoundDescriptorFactory {
extern void* sSoundDescriptorFactory;
extern void* ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundDescriptorFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundDescriptorFactory()
{
	IFormFactory_RegisterFormFactory(0x84, &sSoundDescriptorFactory);
	sSoundDescriptorFactory = ConcreteObjectFormFactory_BGSSoundDescriptorForm_132_94_8_vftable;
	atexit_atonexit(atexit_sSoundDescriptorFactory);
}
}   // namespace ns_init_sSoundDescriptorFactory

// @f4 0x1429d0870
namespace ns_init_s_AltsIniter {
void atexit_s_AltsIniter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object s_AltsIniter is statically initialised with the `anonymous namespace'::AlternatesInitializer vtable)
// Registers the exit-time destructor of that `anonymous namespace'::AlternatesInitializer object.
int RegisterExitDestructor_AlternatesInitializer()
{
    return atexit_atonexit(atexit_s_AltsIniter);
}
}   // namespace ns_init_s_AltsIniter

// @f4 0x142b6bf70
namespace ns_atexit_AlternatesA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AlternatesA_at_8;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *object);

void atexit_AlternatesA() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&AlternatesA_at_8); }
}   // namespace ns_atexit_AlternatesA

// @f4 0x142b6bfb0
namespace ns_atexit_s_AltsIniter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* s_AltsIniter;

void atexit_s_AltsIniter()
{
    s_AltsIniter = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_s_AltsIniter
