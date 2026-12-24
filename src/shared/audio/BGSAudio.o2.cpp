// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>

// @f4 0x14082f0a0
namespace ns_lambda_b4f61d57_operator_call_BGSAudio {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_BGSAudio(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_BGSAudio

// @f4 0x14082f100
namespace ns_lambda_8070c6ed_operator_call_BGSAudio {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_operator_call_BGSAudio(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_BGSAudio

// @f4 0x14082f140
namespace ns_BGSAudio_InitSDM {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS_2;

// The singleton registrar and the "initialised" pointer to it.  src: reasoned name
struct LooseAudioRegistrar {
    void* m_pVtable;   // +0x00
};

extern "C" LooseAudioRegistrar BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
extern "C" LooseAudioRegistrar* BSTSingletonSDMBase_pinstanceS_107;

// The registrar vtable.  src: RTTI (LooseAudioRegistrar)
extern "C" char LooseAudioRegistrar_vftable[];

// The four command names and their handlers.  src: reasoned name
extern "C" char fSidechainAttackSecs_2[];
extern "C" char fSidechainReleaseSecs_2[];
extern "C" char fSidechainThresholdMinDB_2[];
extern "C" char fSidechainThresholdMaxDB_2[];
extern "C" char HandleSidechainAttackChange[];
extern "C" char HandleSidechainReleaseChange[];
extern "C" void HandleThresholdMinChange();
extern "C" void HandleThresholdMaxChange();

// Saves the thread's allocation tag for the duration of the setup.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Runs the registrar's one-time setup.  src: traced callee
extern "C" void BSResource_RegisterNameFoundEventSink(LooseAudioRegistrar* pRegistrar);
// Registers one console command.  src: traced callee
extern "C" void SettingHandlerMap_InstallSettingHandler(void* pName, void* pHandler);

// Initialises the loose-audio registrar and registers its commands.
// src: reasoned name
void BGSAudio_InitSDM()
{
    TagScope scope;
    scope.savedTag = etMemContextS_2;
    etMemContextS_2 = 0x2f;

    if (BSTSingletonSDMBase_pinstanceS_107 == NULL)
    {
        LooseAudioRegistrar* pRegistrar = &BSTSingletonSDMOpStaticBuffer_LooseAudioRegistrar_QBuffer_cBuffer;
        BSTSingletonSDMBase_pinstanceS_107 = pRegistrar;
        pRegistrar->m_pVtable = LooseAudioRegistrar_vftable;
        BSResource_RegisterNameFoundEventSink(pRegistrar);
        BSTSingletonSDMBase_pinstanceS_107 = pRegistrar;
    }

    SettingHandlerMap_InstallSettingHandler(fSidechainAttackSecs_2, HandleSidechainAttackChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainReleaseSecs_2, HandleSidechainReleaseChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainThresholdMinDB_2, (void*)HandleThresholdMinChange);
    SettingHandlerMap_InstallSettingHandler(fSidechainThresholdMaxDB_2, (void*)HandleThresholdMaxChange);

    etMemContextS_2 = scope.savedTag;
}
}   // namespace ns_BGSAudio_InitSDM

// @f4 0x14082f210
namespace ns_BGSAudio_KillSDM {
struct Object;
struct Object2;

struct Object
{
    virtual void* vf0(int);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Table
{
    uint8_t pad0[0x14];
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint8_t pad20[0x10];
    Object2* m30;
};

extern Table fDecibelsPerMillibelC_BGSAudio;
extern Object* BSTSingletonSDMBase_pinstanceS_107;
void BSTScatterTableKernel_NoOpFunctor_u_int_TESForm(Object2*, void*);

void BGSAudio_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_107 != 0)
    {
        BSTSingletonSDMBase_pinstanceS_107->vf0(0);
        BSTSingletonSDMBase_pinstanceS_107 = 0;
    }
    Object2* value7 = 0;
    if (fDecibelsPerMillibelC_BGSAudio.m30 != 0)
    {
        int value2 = fDecibelsPerMillibelC_BGSAudio.m14;
        Object2* cur = fDecibelsPerMillibelC_BGSAudio.m30;
        if (fDecibelsPerMillibelC_BGSAudio.m14 != 0)
        {
            do
            {
                --value2;
                if ((&cur->m10)[0] != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_u_int_TESForm(cur, &cur->m8);
                    cur->m10 = 0;
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
            } while (value2 != 0);
            value7 = cur;
            fDecibelsPerMillibelC_BGSAudio.m18 = fDecibelsPerMillibelC_BGSAudio.m14;
            fDecibelsPerMillibelC_BGSAudio.m1c = fDecibelsPerMillibelC_BGSAudio.m14;
        }
        else
        {
            fDecibelsPerMillibelC_BGSAudio.m18 = value2;
            fDecibelsPerMillibelC_BGSAudio.m1c = value2;
            value7 = cur;
        }
    }
    else
    {
        fDecibelsPerMillibelC_BGSAudio.m14 = 0;
        fDecibelsPerMillibelC_BGSAudio.m18 = 0;
        fDecibelsPerMillibelC_BGSAudio.m1c = 0;
    }
}
}   // namespace ns_BGSAudio_KillSDM

// @f4 0x14082f2d0
namespace ns_BGSAudio_ResolveSoundID {
void* TESForm_GetFormByNumericID(void* object, void* source);
void* FormToSoundDescriptor_BSISoundDescriptor(void* object, void* source);

void* BGSAudio_ResolveSoundID(void* object, void* source)
{
    void* result = TESForm_GetFormByNumericID(object, source);
    return FormToSoundDescriptor_BSISoundDescriptor(result, source);
}
}   // namespace ns_BGSAudio_ResolveSoundID

// @f4 0x14082f300
namespace ns_BGSAudio_ResolveSoundName {
void FormToSoundDescriptor_BSISoundDescriptor(void*, void*);
void* BGSAudio_FindSoundForm(void*, void*);

void BGSAudio_ResolveSoundName(void* apArg1, void* apArg2)
{
    void* result = BGSAudio_FindSoundForm(apArg1, apArg2);
    FormToSoundDescriptor_BSISoundDescriptor(result, apArg2);
}
}   // namespace ns_BGSAudio_ResolveSoundName

// @f4 0x14082f330
namespace ns_BGSAudio_KeywordListToSoundData {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapKeyArray;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();  // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base) throw();  // BSTArrayBase destructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize) throw();  // reserve
void BSScrapArrayAllocator_Deallocate(ScrapKeyArray* array) throw();  // frees the allocator's block

// A BSTArray of pointers on the scrap heap.
struct ScrapKeyArray {
    ScrapKeyArray(uint32_t reserve)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(void*));
    }
    ~ScrapKeyArray()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntrySource {
    char pad00[0x18];
    uint32_t count;
};

struct KeyedEntryCache;
extern KeyedEntryCache SKMSearchTree;

void BSTArray_CopyTo_BSTArray_BGSKeyword_BSScrapArrayAllocator(KeyedEntrySource* source, ScrapKeyArray& keys) throw();  // collects the keys
void PrepareKeywordArray_BSScrapArray_BGSKeyword(ScrapKeyArray& keys) throw();                             // sorts the keys
void* KeywordStringSearchTree_GetClosestMapping(KeyedEntryCache* cache, ScrapKeyArray& keys) throw();    // finds the entry for the keys

// src: reasoned name (collects and sorts the source's keys, then looks up the matching cached entry)
bool FindCachedEntry(KeyedEntrySource* source, void** result)
{
    ScrapKeyArray keys(source->count);
    BSTArray_CopyTo_BSTArray_BGSKeyword_BSScrapArrayAllocator(source, keys);
    PrepareKeywordArray_BSScrapArray_BGSKeyword(keys);
    *result = KeywordStringSearchTree_GetClosestMapping(&SKMSearchTree, keys);
    return *result != 0;
}
}   // namespace ns_BGSAudio_KeywordListToSoundData

// @f4 0x14082f400
namespace ns_BGSAudio_GetSoundKeywordPriority {
extern char string_2[];

struct NameSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual const char* unk1d0();
};

int BGSAudio_GetSoundKeywordPriority(NameSource* source)
{
    const char* name = source->unk1d0();
    const char* cursor = name ? name : string_2;

    while (!isdigit((unsigned char)*cursor) && *cursor != '\0')
        ++cursor;

    int value = atoi(cursor);
    if (value < 0)
        value = -value;
    return value;
}
}   // namespace ns_BGSAudio_GetSoundKeywordPriority

// @f4 0x14082f470
namespace ns_BGSAudio_RegisterAllKeywordMappings {
struct KeywordStringSearchNode;

struct KeywordStringSearchTree
{
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    uint8_t pad18[0x8];
    void* field20;
    uint8_t pad28[0x18];
    void* field40;
};

struct TESForm
{
    uint8_t pad00[0x10];
    uint32_t flags10;
};

struct TESDataHandler
{
    uint8_t pad000[0xe48];
    BSTArrayHeapAllocator formsAllocator;
    BSTArrayBase formsCount;
};

extern KeywordStringSearchTree SKMSearchTree;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

extern "C" void BSTArray_ForEach_lambda_e6371a22(KeywordStringSearchTree* tree, void* functor);
extern "C" void KeywordStringSearchTree_Insert(KeywordStringSearchTree* tree, TESForm* form);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f470
void RegisterAllKeywordMappings()
{
    uint8_t functor[1];
    BSTArray_ForEach_lambda_e6371a22(&SKMSearchTree, functor);

    if (SKMSearchTree.nodes.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&SKMSearchTree.nodes);
        SKMSearchTree.nodeCount.size = 0;
    }
    SKMSearchTree.field20 = nullptr;

    TESDataHandler* handler = BSTSingletonSDMBase_pinstanceS_17;
    TESForm** begin = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data);
    TESForm** end = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data) + handler->formsCount.size;

    for (TESForm** it = begin; it != end; ++it) {
        TESForm* form = *it;
        if (form == nullptr)
            continue;
        uint32_t flags = form->flags10;
        uint32_t bit = flags >> 5;
        if (static_cast<uint8_t>(bit) & 1U)
            continue;
        KeywordStringSearchTree_Insert(&SKMSearchTree, form);
    }
}
}
}   // namespace ns_BGSAudio_RegisterAllKeywordMappings

// @f4 0x14082f530
namespace ns_BGSAudio_PlayOneShot_BGSSoundDescriptorForm_u_int_NiPoint3_NiAVObject {
void BSSoundHandle_Play(void*);
uint8_t BSSoundHandle_SetPosition(void*, void*);
void BSSoundHandle_SetObjectToFollow(void*, void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);
float BSAudioManager_GetListenerDistance(void*, void*);

void BGSAudio_PlayOneShot_BGSSoundDescriptorForm_u_int_NiPoint3_NiAVObject(void* apSound, uint32_t aiOtherFlags, void* apPosition, void* apToFollow)
{
    if (apSound == 0) return;

    float distance;
    if (apPosition != 0)
    {
        void* mgr = BSAudioManager_QInstance();
        distance = BSAudioManager_GetListenerDistance(mgr, apPosition);
    }
    else
    {
        distance = 0.0f;
    }

    struct { uint32_t a; uint8_t b; uint8_t c; } soundHand;
    soundHand.a = 0xffffffff;
    soundHand.b = 0;
    soundHand.c = 0;

    aiOtherFlags |= 0x10;

    BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), &soundHand, (uint8_t*)apSound + 0x20, distance, aiOtherFlags, 0);

    if (apToFollow != 0)
    {
        BSSoundHandle_SetObjectToFollow(&soundHand, apToFollow);
    }
    else if (apPosition != 0)
    {
        BSSoundHandle_SetPosition(&soundHand, apPosition);
    }

    BSSoundHandle_Play(&soundHand);
}
}   // namespace ns_BGSAudio_PlayOneShot_BGSSoundDescriptorForm_u_int_NiPoint3_NiAVObject

// @f4 0x14082f610
namespace ns_BGSAudio_PlayOneShot_char_u_int {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* BSResource_ID_ctor_char(BSResourceID* apID, const char* apName);

// BSAudioManager::QInstance: returns the audio manager singleton. // src: PDB 1.10.155
extern "C" void* BSAudioManager_QInstance();

// BSSoundHandle: id, assumed-success flag and state. // src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSAudioManager::GetSoundHandleByFile: resolves a sound handle by resource ID. // src: PDB 1.10.155
extern "C" void BSAudioManager_GetSoundHandleByFile(void* apManager, BSSoundHandle* apSound, BSResourceID* apID, int aOtherFlags, unsigned char aUnk, const char* apFilename);

// BSSoundHandle::Play: starts playback of the handle. // src: PDB 1.10.155
extern "C" void BSSoundHandle_Play(BSSoundHandle* apSound);

extern const char string_88[];  // "sound\\"

// BGSAudio::PlayOneShot // src: PDB 1.10.155
void BGSAudio_PlayOneShot_char_u_int(const char* apFilename, unsigned int aiOtherFlags)
{
    BSSoundHandle soundHand;
    soundHand.iSoundID = 0xFFFFFFFF;
    soundHand.bAssumeSuccess = false;
    soundHand.eState = 0;

    // Buffer and the resolved name homed together. // src: PDB 1.10.155
    struct SoundNameContext
    {
        char cBuff[260];
        const char* pName;
    };
    SoundNameContext nameCtx;
    const char* prepared = BSResource_PrepareName(nameCtx.cBuff, 260, apFilename, string_88);
    nameCtx.pName = prepared;

    BSResourceID tmpID;
    BSResource_ID_ctor_char(&tmpID, prepared);

    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &soundHand, &tmpID, aiOtherFlags | 0x10, 0x80, apFilename);
    BSSoundHandle_Play(&soundHand);
}
}   // namespace ns_BGSAudio_PlayOneShot_char_u_int

// @f4 0x14082f6b0
namespace ns_BGSAudio_GetSoundDescriptor_u_int {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* TESForm_GetFormByNumericID();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor_u_int()
{
    ResolvedForm* form = TESForm_GetFormByNumericID();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace ns_BGSAudio_GetSoundDescriptor_u_int

// @f4 0x14082f700
namespace ns_BGSAudio_GetSoundDescriptor_char {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* BGSAudio_FindSoundForm();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor_char()
{
    ResolvedForm* form = BGSAudio_FindSoundForm();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace ns_BGSAudio_GetSoundDescriptor_char

// @f4 0x14082f750
namespace ns_BGSAudio_RegisterSoundForm {
class TESForm;

namespace BSCRC32 {
enum ForceCaseMode { kNone = 0, kLower = 1 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

namespace BGSAudio {
void RegisterSoundForm(const char* apName, TESForm* pSound);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor);

    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    uint64_t pad18;
    entry_type* entries;
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    static unsigned int CalcHash(const typename Traits::key_type& aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    void Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) {
        const unsigned int uiHash = CalcHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, uiHash, aKey, aValue, functor)) {
            Rehash();
        }
    }

private:
    friend void BGSAudio::RegisterSoundForm(const char* apName, TESForm* pSound);

    void Rehash();
};

typedef BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >, 8>
    SoundFormTraits;

extern BSTScatterTableBase<SoundFormTraits> SoundLookupMap_at_8; // sound forms by name CRC

namespace BGSAudio {

// src: PC_PDB_2019 0x14082f750
void RegisterSoundForm(const char* apName, TESForm* pSound) {
    if (apName) {
        unsigned int uiKey = 0;
        if (pSound) {
            BSCRC32::GenerateCRC(uiKey, apName, BSCRC32::kLower, 0);
            SoundLookupMap_at_8.Insert(uiKey, pSound);
        }
    }
}

}
}   // namespace ns_BGSAudio_RegisterSoundForm

// @f4 0x14082f830
namespace ns_BGSAudio_FindSoundForm {
namespace BSCRC32
{
    enum ForceCaseMode { FCM_NONE = 0, FCM_LOWER = 1 };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

class TESForm;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<unsigned int, TESForm*> SoundLookupMap;

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f830
TESForm* FindSoundForm(const char* apName)
{
    unsigned int uiNameCRC = 0;
    TESForm* pResult = 0;
    if (apName) {
        BSCRC32::GenerateCRC(uiNameCRC, apName, BSCRC32::FCM_LOWER, 0);
        TESForm* pForm;
        if (SoundLookupMap.GetAt(uiNameCRC, pForm))
            pResult = pForm;
    }
    return pResult;
}
}
}   // namespace ns_BGSAudio_FindSoundForm

// @f4 0x14082f8e0
namespace ns_BGSAudio_UpdateSidechainCompression {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The input range of the sidechain level.
extern float fSidechainThresholdMinAmp;   // lowest
extern float fSidechainThresholdMaxAmp;   // highest
// How fast the compression rises and falls, per millisecond.
extern float fSidechainAttackDeltaPerMS;
extern float fSidechainReleaseDeltaPerMS;
// The current compression (0 to 1) and when it was last updated.
extern float fSidechainTransitionPct_2;
extern unsigned __int64 uiSidechainLastUpdate;

// Applies the current compression to the audio.
void UpdateCategoryCompressionLevels_void();

template <class T>
inline T Min(T a, T b) { return a >= b ? b : a; }
template <class T>
inline T Max(T a, T b) { return a > b ? a : b; }

namespace BGSAudio {
void UpdateSidechainCompression(float level);
}

// src: the shared symbol map (name and signature)
void BGSAudio::UpdateSidechainCompression(float level)
{
    const unsigned __int64 now = GetTickCount64();
    const unsigned __int64 elapsed = now - uiSidechainLastUpdate;
    const float target = Min(Max((level - fSidechainThresholdMinAmp) / (fSidechainThresholdMaxAmp - fSidechainThresholdMinAmp), 0.0f), 1.0f);
    const float current = fSidechainTransitionPct_2;
    if (target > current) {
        const float value = (float)elapsed * fSidechainAttackDeltaPerMS + current;
        fSidechainTransitionPct_2 = !(value >= target) ? value : target;
        UpdateCategoryCompressionLevels_void();
    } else if (!(target >= current)) {
        const float value = current - (float)elapsed * fSidechainReleaseDeltaPerMS;
        fSidechainTransitionPct_2 = value > 0.0f ? value : 0.0f;
        UpdateCategoryCompressionLevels_void();
    }
    uiSidechainLastUpdate = now;
}
}   // namespace ns_BGSAudio_UpdateSidechainCompression

// @f4 0x14082fa30
namespace ns_BGSAudio_QDefaultCategorySnapshot {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* DefaultCategorySnapshot_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultCategorySnapshot()
{
    return ESMDataReady ? DefaultCategorySnapshot_pForm : 0;
}
}   // namespace ns_BGSAudio_QDefaultCategorySnapshot

// @f4 0x14082fa50
namespace ns_BGSAudio_SetESMDataReady {
// mov byte ptr [rip -> ESMDataReady], cl. // src: reasoned name

extern "C" { extern unsigned char ESMDataReady; }

void BGSAudio_SetESMDataReady(char v)
{
    ESMDataReady = v;
}
}   // namespace ns_BGSAudio_SetESMDataReady

// @f4 0x14082fa60
namespace ns_BGSAudio_QDefaultSpeedOfSound {
extern float fSpeedOfSoundDefault_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QDefaultSpeedOfSound()
{
    return fSpeedOfSoundDefault_uValue_str;
}
}   // namespace ns_BGSAudio_QDefaultSpeedOfSound

// @f4 0x14082fa70
namespace ns_BGSAudio_QRadioFuzzyRange {
extern float fRadioStationFuzzyRange_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QRadioFuzzyRange()
{
    return fRadioStationFuzzyRange_uValue_str;
}
}   // namespace ns_BGSAudio_QRadioFuzzyRange

// @f4 0x14082fa80
namespace ns_BGSAudio_QRadioStaticAttackTimeMS {
extern uint16_t uiRadioStaticAttackTimeMS_uValue_str;

uint32_t BGSAudio_QRadioStaticAttackTimeMS()
{
    return uiRadioStaticAttackTimeMS_uValue_str;
}
}   // namespace ns_BGSAudio_QRadioStaticAttackTimeMS

// @f4 0x14082fa90
namespace ns_BGSAudio_QPipboyRadioMinFrequency {
extern float fPipboyRadioMinFrequency_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMinFrequency()
{
    return fPipboyRadioMinFrequency_uValue_str;
}
}   // namespace ns_BGSAudio_QPipboyRadioMinFrequency

// @f4 0x14082faa0
namespace ns_BGSAudio_QPipboyRadioMaxFrequency {
extern float fPipboyRadioMaxFrequency_uValue_str;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMaxFrequency()
{
    return fPipboyRadioMaxFrequency_uValue_str;
}
}   // namespace ns_BGSAudio_QPipboyRadioMaxFrequency

// @f4 0x14082fab0
namespace ns_BGSAudio_QRadioStaticSound {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioStaticSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioStaticSound()
{
    return ESMDataReady ? RadioStaticSound_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioStaticSound

// @f4 0x14082fad0
namespace ns_BGSAudio_QRadioOnSound {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioOnSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOnSound()
{
    return ESMDataReady ? RadioOnSound_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioOnSound

// @f4 0x14082faf0
namespace ns_BGSAudio_QRadioOffSound {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioOffSound_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOffSound()
{
    return ESMDataReady ? RadioOffSound_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioOffSound

// @f4 0x14082fb10
namespace ns_BGSAudio_QDefaultTerminalLoop {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* TerminalLoop_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultTerminalLoop()
{
    return ESMDataReady ? TerminalLoop_pForm : 0;
}
}   // namespace ns_BGSAudio_QDefaultTerminalLoop

// @f4 0x14082fb30
namespace ns_BGSAudio_QPipboyRadioSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyRadioSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyRadioSoundCategory()
{
    return ESMDataReady ? PipboyRadioSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyRadioSoundCategory

// @f4 0x14082fb50
namespace ns_BGSAudio_QWorldRadioSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WorldRadioSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioSoundCategory()
{
    return ESMDataReady ? WorldRadioSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QWorldRadioSoundCategory

// @f4 0x14082fb70
namespace ns_BGSAudio_QPlayerVoiceSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerVoiceSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceSoundCategory()
{
    return ESMDataReady ? PlayerVoiceSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerVoiceSoundCategory

// @f4 0x14082fb90
namespace ns_BGSAudio_QDialogVoiceSoundCategory {
// src: reasoned name. The object the getter reads; its pointer at +0x5d0 is returned.
struct HeldState {
    char unk000[0x5d0];
    void* value;  // 5d0
};

extern bool ESMDataReady;  // whether the state is available

HeldState* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d0 while the state is available, else null.
void* BGSAudio_QDialogVoiceSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDialogVoiceSoundCategory

// @f4 0x14082fbc0
namespace ns_BGSAudio_QNonDialogVoiceSoundCategory {
// src: reasoned name. The state object the getter reads; its pointer at +0x5d8 is returned.
struct HeldState5D8 {
    char unk000[0x5d8];
    void* value;  // 5d8
};

extern bool ESMDataReady;  // whether the state is available

HeldState5D8* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d8 while the state is available, else null.
void* BGSAudio_QNonDialogVoiceSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QNonDialogVoiceSoundCategory

// @f4 0x14082fbf0
namespace ns_BGSAudio_QFadeFXDuringDialogueSoundCategory {
// src: reasoned name. The state object the getter reads; its pointer at +0x5e0 is returned.
struct HeldState5E0 {
    char unk000[0x5e0];
    void* value;  // 5e0
};

extern bool ESMDataReady;  // whether the state is available

HeldState5E0* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5e0 while the state is available, else null.
void* BGSAudio_QFadeFXDuringDialogueSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QFadeFXDuringDialogueSoundCategory

// @f4 0x14082fc20
namespace ns_BGSAudio_QMasterSoundCategory {
// src: reasoned name. The state object the getter reads; its pointer at +0x618 is returned.
struct HeldState618 {
    char unk000[0x618];
    void* value;  // 618
};

extern bool ESMDataReady;  // whether the state is available

HeldState618* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x618 while the state is available, else null.
void* BGSAudio_QMasterSoundCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QMasterSoundCategory

// @f4 0x14082fc50
namespace ns_BGSAudio_QHolotapeSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* HolotapeSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QHolotapeSoundCategory()
{
    return ESMDataReady ? HolotapeSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QHolotapeSoundCategory

// @f4 0x14082fc70
namespace ns_BGSAudio_QPauseDuringLoadingMenuCategory {
// src: reasoned name. The state object the getter reads; its pointer at +0x5f8 is returned.
struct HeldState5F8 {
    char unk000[0x5f8];
    void* value;  // 5f8
};

extern bool ESMDataReady;  // whether the state is available

HeldState5F8* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5f8 while the state is available, else null.
void* BGSAudio_QPauseDuringLoadingMenuCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QPauseDuringLoadingMenuCategory

// @f4 0x14082fca0
namespace ns_BGSAudio_QMusicCategory {
// src: reasoned name. The state object the getter reads; its pointer at +0x600 is returned.
struct HeldState600 {
    char unk000[0x600];
    void* value;  // 600
};

extern bool ESMDataReady;  // whether the state is available

HeldState600* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x600 while the state is available, else null.
void* BGSAudio_QMusicCategory()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QMusicCategory

// @f4 0x14082fcd0
namespace ns_BGSAudio_QMainMenuSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* MainMenuSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QMainMenuSoundCategory()
{
    return ESMDataReady ? MainMenuSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QMainMenuSoundCategory

// @f4 0x14082fcf0
namespace ns_BGSAudio_QWeatherSoundCategory {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WeatherSoundCategory_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWeatherSoundCategory()
{
    return ESMDataReady ? WeatherSoundCategory_pForm : 0;
}
}   // namespace ns_BGSAudio_QWeatherSoundCategory

// @f4 0x14082fd10
namespace ns_BGSAudio_QRadioMusicTypeOverride {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* RadioMusicTypeOverride_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioMusicTypeOverride()
{
    return ESMDataReady ? RadioMusicTypeOverride_pForm : 0;
}
}   // namespace ns_BGSAudio_QRadioMusicTypeOverride

// @f4 0x14082fd30
namespace ns_BGSAudio_QDungeonClearedMusic {
// src: reasoned name. The state object the getter reads; its pointer at +0x70 is returned.
struct HeldState70 {
    char unk000[0x70];
    void* value;  // 70
};

extern bool ESMDataReady;  // whether the state is available

HeldState70* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x70 while the state is available, else null.
void* BGSAudio_QDungeonClearedMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDungeonClearedMusic

// @f4 0x14082fd60
namespace ns_BGSAudio_QBattleMusic {
// src: reasoned name. The state object the getter reads; its pointer at +0x60 is returned.
struct HeldState60 {
    char unk000[0x60];
    void* value;  // 60
};

extern bool ESMDataReady;  // whether the state is available

HeldState60* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x60 while the state is available, else null.
void* BGSAudio_QBattleMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QBattleMusic

// @f4 0x14082fd90
namespace ns_BGSAudio_QDeathMusic {
// src: reasoned name. The state object the getter reads; its pointer at +0x68 is returned.
struct HeldState68 {
    char unk00[0x68];
    void* value;  // 68
};

extern bool ESMDataReady;  // whether the state is available

HeldState68* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x68 while the state is available, else null.
void* BGSAudio_QDeathMusic()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDeathMusic

// @f4 0x14082fdc0
namespace ns_BGSAudio_QPlayerSoundKeyword {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerSoundKeyword_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerSoundKeyword()
{
    return ESMDataReady ? PlayerSoundKeyword_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerSoundKeyword

// @f4 0x14082fde0
namespace ns_BGSAudio_QPowerArmorHelmetEffect {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PowerArmorHelmetEffect_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffect()
{
    return ESMDataReady ? PowerArmorHelmetEffect_pForm : 0;
}
}   // namespace ns_BGSAudio_QPowerArmorHelmetEffect

// @f4 0x14082fe00
namespace ns_BGSAudio_QPowerArmorHelmetEffectFP {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PowerArmorHelmetEffectFP_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffectFP()
{
    return ESMDataReady ? PowerArmorHelmetEffectFP_pForm : 0;
}
}   // namespace ns_BGSAudio_QPowerArmorHelmetEffectFP

// @f4 0x14082fe20
namespace ns_BGSAudio_QWorldRadioOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* WorldRadioOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioOutputModel()
{
    return ESMDataReady ? WorldRadioOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QWorldRadioOutputModel

// @f4 0x14082fe40
namespace ns_BGSAudio_QPipboyMusicOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyMusicOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyMusicOutputModel()
{
    return ESMDataReady ? PipboyMusicOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyMusicOutputModel

// @f4 0x14082fe60
namespace ns_BGSAudio_QPipboyVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyVoiceOutputModel()
{
    return ESMDataReady ? PipboyVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyVoiceOutputModel

// @f4 0x14082fe80
namespace ns_BGSAudio_QPipboyHolotapeOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PipboyHolotapeOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyHolotapeOutputModel()
{
    return ESMDataReady ? PipboyHolotapeOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPipboyHolotapeOutputModel

// @f4 0x14082fea0
namespace ns_BGSAudio_QPlayer1stVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player1stVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stVoiceOutputModel()
{
    return ESMDataReady ? Player1stVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer1stVoiceOutputModel

// @f4 0x14082fec0
namespace ns_BGSAudio_QPlayer1stOtherOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player1stOtherOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stOtherOutputModel()
{
    return ESMDataReady ? Player1stOtherOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer1stOtherOutputModel

// @f4 0x14082fee0
namespace ns_BGSAudio_QPlayer3rdVoiceOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player3rdVoiceOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdVoiceOutputModel()
{
    return ESMDataReady ? Player3rdVoiceOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer3rdVoiceOutputModel

// @f4 0x14082ff00
namespace ns_BGSAudio_QPlayer3rdOtherOutputModel {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* Player3rdOtherOutputModel_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdOtherOutputModel()
{
    return ESMDataReady ? Player3rdOtherOutputModel_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayer3rdOtherOutputModel

// @f4 0x14082ff20
namespace ns_BGSAudio_QUIOutputModel {
// src: reasoned name. The state object the getter reads; its pointer at +0x640 is returned.
struct HeldState640 {
    char unk000[0x640];
    void* value;  // 640
};

extern bool ESMDataReady;  // whether the state is available

HeldState640* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x640 while the state is available, else null.
void* BGSAudio_QUIOutputModel()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QUIOutputModel

// @f4 0x14082ff50
namespace ns_BGSAudio_QDefaultReverb {
// src: reasoned name. The state object the getter reads; its pointer at +0x648 is returned.
struct HeldState648 {
    char unk000[0x648];
    void* value;  // 648
};

extern bool ESMDataReady;  // whether the state is available

HeldState648* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x648 while the state is available, else null.
void* BGSAudio_QDefaultReverb()
{
    if (ESMDataReady) {
        return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    }
    return 0;
}
}   // namespace ns_BGSAudio_QDefaultReverb

// @f4 0x14082ff80
namespace ns_BGSAudio_QPlayerVoiceHelmetReverb {
struct FlaggedObject;

extern bool ESMDataReady;             // whether the object is available
extern FlaggedObject* PlayerVoiceHelmetReverb_pForm;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceHelmetReverb()
{
    return ESMDataReady ? PlayerVoiceHelmetReverb_pForm : 0;
}
}   // namespace ns_BGSAudio_QPlayerVoiceHelmetReverb
