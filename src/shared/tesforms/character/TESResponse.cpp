// Functions of shared/tesforms/character/TESResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <string.h>
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/PoolState.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/MapEntry.h"
#include "Setting.h"
#include "fields/TESResponse.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSCameraPath.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/BGSKeyword.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140611a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESResponse_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESResponse_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_TESResponse_lambda_3917b636_operator_call

// @f4 0x140611a50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESResponse_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESResponse_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESResponse_lambda_4b841932_operator_call

// @f4 0x140611ac0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int TESResponse_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140611b20  bsmain/Setting.h:728
// TESResponse_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t TESResponse_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESResponse_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140611b60  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESResponse_lambda_a86b6985_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140611b90  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESResponse_lambda_a86b6985_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140611bc0  shared/tesforms/character/TESResponse.cpp:761
namespace ns_RESPONSE_DATA_FILE_LoadFrom {
// src: RTTI
class TESFileArray;
class TESForm
{
public:
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* vtable;
    TESFileArray* SourceFiles;        // src: modding community
    uint32_t iFormFlags;       // src: modding community
    uint32_t iFormID;          // src: modding community
    uint16_t sInGameFormFlags; // src: modding community
    uint8_t cFormType;         // src: modding community
};

// src: RTTI (form type 4)
class BGSKeyword : public TESForm
{
};

namespace BSStreamer
{
    // src: PC_PDB_2019 (class name from LoadFrom's signature)
    class ScrapStreamer
    {
    public:
        // src: reasoned name
        template <class T> void Read(T& value) const
        {
            uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                bytes[i] = *pLoc++;
            }
        }

        // src: reasoned name
        void Skip(uint32_t size) const { pLoc += size; }

        void* BufferA;
        void* pVoiceSound;
        mutable const uint8_t* pLoc; // src: PDB 1.10.155 (name)
        uint16_t usVersion;               // src: PDB 1.10.155 (name)
    };
}

// src: PC_PDB_2019 (class name)
class RESPONSE_DATA_FILE
{
public:
    // src: PC_PDB_2019 0x140611bc0
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    BGSKeyword* pAnimFaceArchType; // src: PDB 1.10.155 (name)
    uint64_t pVoiceSound;
    int32_t CameraTargetAliasID;
    int32_t CameraLocationAliasID;
    uint16_t uiPercent;
    uint8_t ucResponseID;
    uint8_t bUseEmotion;
};

// src: PC_PDB_2019 0x140611bc0
void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uianimarchtypeID = 0;
    if (arStreamer.usVersion < 0x56)
    {
        arStreamer.Skip(8);
    }
    else
    {
        arStreamer.Read(uianimarchtypeID);
        if (uianimarchtypeID != 0xFFFFFFFF)
        {
            TESForm* form = TESForm::GetFormByNumericID(uianimarchtypeID);
            pAnimFaceArchType = (form && form->cFormType == 4) ? static_cast<BGSKeyword*>(form) : 0;
        }
    }
    if (arStreamer.usVersion < 0x77)
    {
        arStreamer.Skip(4);
    }
    uint32_t value = 0;
    arStreamer.Read(ucResponseID);
    arStreamer.Read(value);
    arStreamer.Read(bUseEmotion);
    arStreamer.Read(uiPercent);
    if (arStreamer.usVersion >= 0x74)
    {
        arStreamer.Read(CameraTargetAliasID);
        arStreamer.Read(CameraLocationAliasID);
    }
    else
    {
        CameraTargetAliasID = -1;
        CameraLocationAliasID = -1;
    }
    pVoiceSound = value;
}
}   // namespace ns_RESPONSE_DATA_FILE_LoadFrom

// @f4 0x140611d80  shared/tesforms/character/TESResponse.cpp:92
namespace ns_TESResponse_ctor {

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
void BSFixedString_ctor_char(BSFixedString* self, const char* text);
const char* BSFixedString_QString(const BSFixedString* self);
void BSFixedStringCS_ctor_char(BSFixedStringCS* self, const char* text);
int atexit_atonexit(void (*func)());

struct ExpressionDefaults
{
    uint16_t flags;
    uint16_t FaceArchetype;
};

class TESResponse
{
public:
    TESResponse();

private:
    BSFixedStringCS ResponseText;
    TESResponse* pNext;
    uint16_t Data_uiPercent;
    ExpressionDefaults expression;
};

// src: PC_PDB_2019 0x140611d80
TESResponse::TESResponse()
{
    unsigned int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedStringCS_ctor_char(&ResponseText, BSFixedString_QString(&BSFixedString_QEmptyString_empty));
    TESResponse*& n = pNext;
    n = 0;
    Data_uiPercent = 0;
    uint32_t defaults = 0xffff0000;
    memcpy(&expression, &defaults, sizeof(expression));
}
}   // namespace ns_TESResponse_ctor

// @f4 0x140611e00  shared/tesforms/character/TESResponse.cpp:103
namespace ns_TESResponse_dtor {
extern "C" void TESResponse_SetCameraPath(void* self, int value);
extern "C" void TESResponse_SetStopOnSceneEnd(void* self, int value);
extern "C" void TESResponse_SetSpeakerIdle(void* self, int value);
extern "C" void TESResponse_SetListenerIdle(void* self, int value);
extern "C" void TESResponse_SetVoiceSound(void* self, int value);
extern "C" void TESResponse_SetCameraTargetAlias(void* self, uint32_t value);
extern "C" void TESResponse_SetCameraLocationAlias(void* self, uint32_t value);
extern "C" void BSFixedStringCS_dtor(void* self);

extern "C" void TESResponse_dtor(void* self)
{
    TESResponse_SetCameraPath(self, 0);
    TESResponse_SetStopOnSceneEnd(self, 0);
    TESResponse_SetSpeakerIdle(self, 0);
    TESResponse_SetListenerIdle(self, 0);
    TESResponse_SetVoiceSound(self, 0);
    TESResponse_SetCameraTargetAlias(self, 0xFFFFFFFFU);
    TESResponse_SetCameraLocationAlias(self, 0xFFFFFFFFU);
    BSFixedStringCS_dtor(self);
}
}   // namespace ns_TESResponse_dtor

// @f4 0x140611e70  shared/tesforms/character/TESResponse.cpp:487
namespace ns_TESResponse_Copy {
extern uint64_t BGSKeyword_GetIndexForTypedKeyword(uint64_t, uint64_t);
extern uint64_t BGSKeyword_GetTypedKeywordByIndex(uint64_t, uint64_t);
extern uint64_t TESResponse_GetSpeakerIdle(uint64_t);
extern void TESResponse_SetSpeakerIdle(uint64_t, uint64_t);
extern uint64_t TESResponse_GetListenerIdle(uint64_t);
extern void TESResponse_SetListenerIdle(uint64_t, uint64_t);
extern uint64_t TESResponse_GetVoiceSound(uint64_t);
extern void TESResponse_SetVoiceSound(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraPath(uint64_t);
extern void TESResponse_SetCameraPath(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraTargetAlias(uint64_t);
extern void TESResponse_SetCameraTargetAlias(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraLocationAlias(uint64_t);
extern void TESResponse_SetCameraLocationAlias(uint64_t, uint64_t);
extern uint64_t TESResponse_GetStopOnSceneEnd(uint64_t);
extern void TESResponse_SetStopOnSceneEnd(uint64_t, uint64_t);
extern void BSFixedStringCS_operator_assign(uint64_t, uint64_t);

void TESResponse_Copy(int64_t self,int64_t apCopy)
{
  uint8_t stopOnSceneEnd;
  uint16_t indexForTypedKeyword;
  uint32_t value3;
  uint64_t value4;

  memcpy_s((void *)(self + 0x10), (size_t)(4), (const void *)(apCopy + 0x10), (size_t)(4));
  BSFixedStringCS_operator_assign((uint64_t)(self), (uint64_t)(apCopy));
  value4 = TESResponse_GetSpeakerIdle((uint64_t)(apCopy));
  TESResponse_SetSpeakerIdle((uint64_t)(self), (uint64_t)(value4));
  value4 = TESResponse_GetListenerIdle((uint64_t)(apCopy));
  TESResponse_SetListenerIdle((uint64_t)(self), (uint64_t)(value4));
  ((fields::TESResponse *)self)->Data_uiPercent = ((fields::TESResponse *)apCopy)->Data_uiPercent;
  value4 = TESResponse_GetCameraPath((uint64_t)(apCopy));
  TESResponse_SetCameraPath((uint64_t)(self), (uint64_t)(value4));
  value3 = (uint32_t)TESResponse_GetCameraTargetAlias((uint64_t)(apCopy));
  TESResponse_SetCameraTargetAlias((uint64_t)(self), (uint64_t)(value3));
  value3 = (uint32_t)TESResponse_GetCameraLocationAlias((uint64_t)(apCopy));
  TESResponse_SetCameraLocationAlias((uint64_t)(self), (uint64_t)(value3));
  stopOnSceneEnd = (uint8_t)TESResponse_GetStopOnSceneEnd((uint64_t)(apCopy));
  TESResponse_SetStopOnSceneEnd((uint64_t)(self), (uint64_t)(stopOnSceneEnd));
  value4 = TESResponse_GetVoiceSound((uint64_t)(apCopy));
  TESResponse_SetVoiceSound((uint64_t)(self), (uint64_t)(value4));
  value4 = BGSKeyword_GetTypedKeywordByIndex((uint64_t)(0xf), (uint64_t)(((fields::TESResponse *)apCopy)->FaceArchetype_KeywordIndex));
  indexForTypedKeyword = (uint16_t)BGSKeyword_GetIndexForTypedKeyword((uint64_t)(value4), (uint64_t)(0xf));
  ((fields::TESResponse *)self)->FaceArchetype_KeywordIndex = indexForTypedKeyword;
  return;
}
}   // namespace ns_TESResponse_Copy

// @f4 0x140611f80  shared/tesforms/character/TESResponse.cpp:547
namespace ns_TESResponse_Load {
enum ChunkID
{
    CHUNK_TRDA = 0x41445254,
    CHUNK_TRDT = 0x54445254,
};

class TESFile
{
public:
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_currentform_sFormVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_actualChunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void Allocate();                                     // Allocate
        void Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            pLoc = m_data;
            usVersion = version;
        }

        // Copies the next value out of the chunk, byte by byte.  src: reasoned name
        template <class T> void Read(T& arValue) const
        {
            char* pDest = (char*)&arValue;
            for (uint32_t i = 0; i < sizeof(T); ++i)
                pDest[i] = *const_cast<ScrapStreamer*>(this)->pLoc++;
        }
        void Skip(uint32_t auiBytes) const { const_cast<ScrapStreamer*>(this)->pLoc += auiBytes; }

        char* pLoc;            // 10
        uint16_t usVersion;     // 18
    };
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad00[0x1a];
    uint8_t cFormType;      // 1a
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_FACE_ARCHETYPE = 15,     // src: reasoned name (the type of BGSTypedKeywordValue<15>)
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};


// The TRDA chunk.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom); field names: reasoned
struct RESPONSE_DATA_FILE
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSKeyword* pAnimFaceArchType;             // 00
    BGSSoundDescriptorForm* pVoiceSound;    // 08
    uint32_t CameraTargetAliasID;           // 10
    uint32_t CameraLocationAliasID;         // 14
    uint16_t uiPercent;         // 18
    uint8_t ucResponseID;                // 1a
    bool bUseEmotion;                   // 1b
};

// The old TRDT chunk.  src: reasoned name (layout from the code)
struct RESPONSE_DATA_OLD
{
    uint32_t uiEmotionType;                 // 00
    uint32_t uiEmotionValue;                // 04
    uint32_t uiUnused;                      // 08
    uint8_t cResponseNumber;                // 0c
    uint32_t uiVoiceSoundFormID;            // 10
    bool bUseEmotionAnim;                   // 14
    uint16_t usInterruptPercentage;         // 16
};

// src: PC_PDB_2019
template <int N>
struct BGSTypedKeywordValue
{
    uint16_t KeywordIndex;
};

// src: PC_PDB_2019
class TESResponse
{
public:
    // src: PC_PDB_2019 (field names: reasoned)
    struct RespData
    {
        uint16_t uiPercent;     // 00
        uint8_t ucResponseID;            // 02
        bool bUseEmotion;               // 03
    };

    void Load(TESFile* apFile);
    void SetVoiceSound(BGSSoundDescriptorForm* apSound);
    void SetCameraTargetAlias(uint32_t auiAlias);
    void SetCameraLocationAlias(uint32_t auiAlias);

    const char* ResponseText;                   // 00 (a BGSLocalizedStringIL)
    TESResponse* pNext;                         // 08
    RespData Data;                              // 10
    BGSTypedKeywordValue<15> FaceArchetype;     // 14
};

// Defined in this unit ahead of TESResponse::Load (the caller relies on it not keeping the address of the data).
// The body is reconstructed from 0x140611bc0 but not matched on its own.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom)
inline void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiFormID = 0;
    if (arStreamer.usVersion < 0x56) {
        arStreamer.Skip(8);
    } else {
        arStreamer.Read(uiFormID);
        if (uiFormID != (uint32_t)-1) {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            pAnimFaceArchType = pForm && pForm->cFormType == KYWD_ID ? (BGSKeyword*)pForm : 0;
        }
    }
    if (arStreamer.usVersion < 0x77)
        arStreamer.Skip(4);
    uiFormID = 0;
    arStreamer.Read(ucResponseID);
    arStreamer.Read(uiFormID);
    arStreamer.Read(bUseEmotion);
    arStreamer.Read(uiPercent);
    if (arStreamer.usVersion >= 0x74) {
        arStreamer.Read(CameraTargetAliasID);
        arStreamer.Read(CameraLocationAliasID);
    } else {
        CameraTargetAliasID = (uint32_t)-1;
        CameraLocationAliasID = (uint32_t)-1;
    }
    pVoiceSound = (BGSSoundDescriptorForm*)(uintptr_t)uiFormID;
}

// src: PC_PDB_2019 (TESResponse::Load)
void TESResponse::Load(TESFile* apFile)
{
    if (!apFile)
        return;
    if (apFile->GetTESChunk() == CHUNK_TRDA) {
        RESPONSE_DATA_FILE filedata;
        filedata.pAnimFaceArchType = 0;
        filedata.pVoiceSound = 0;
        filedata.CameraTargetAliasID = (uint32_t)-1;
        filedata.CameraLocationAliasID = (uint32_t)-1;
        filedata.uiPercent = 0;
        filedata.ucResponseID = 0;
        filedata.bUseEmotion = true;
        {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = apFile->m_actualChunkSize;
            stream.Allocate();
            stream.Start(apFile->m_currentform_sFormVersion);
            if (apFile->GetChunkData(stream.m_data, stream.m_size))
                filedata.LoadFrom(stream);
            stream.Free();
        }
        Data.bUseEmotion = filedata.bUseEmotion;
        Data.ucResponseID = filedata.ucResponseID;
        Data.uiPercent = filedata.uiPercent;
        SetVoiceSound(filedata.pVoiceSound);
        FaceArchetype.KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(filedata.pAnimFaceArchType, BGSKeyword::KT_FACE_ARCHETYPE);
        SetCameraTargetAlias(filedata.CameraTargetAliasID);
        SetCameraLocationAlias(filedata.CameraLocationAliasID);
    } else if (apFile->GetTESChunk() == CHUNK_TRDT) {
        RESPONSE_DATA_OLD oldData;
        oldData.uiEmotionType = 0;
        oldData.usInterruptPercentage = 0;
        oldData.uiEmotionValue = 50;
        oldData.uiUnused = 0;
        oldData.cResponseNumber = 0;
        oldData.uiVoiceSoundFormID = 0;
        oldData.bUseEmotionAnim = true;
        apFile->GetChunkData(&oldData, sizeof(oldData));
        Data.bUseEmotion = oldData.bUseEmotionAnim;
        Data.ucResponseID = oldData.cResponseNumber;
        Data.uiPercent = oldData.usInterruptPercentage;
        SetVoiceSound((BGSSoundDescriptorForm*)(uintptr_t)oldData.uiVoiceSoundFormID);
    }
}
}   // namespace ns_TESResponse_Load

// @f4 0x140612140  shared/tesforms/character/TESResponse.cpp:581
void BGSLocalizedStringIL_LoadChunk();

void TESResponse_LoadResponseText(void)
{
    BGSLocalizedStringIL_LoadChunk();
    return;
}

// @f4 0x140612150  shared/tesforms/character/TESResponse.cpp:611
namespace ns_TESResponse_InitItem {
class TESFile;
class BGSBaseAlias;
class BGSSoundDescriptorForm;
class BGSCameraPath;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);

    TESFileArray* pad08;
    unsigned int iFormFlags;      // 0x10
    unsigned int iFormID;         // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;      // 0x1a
};

class TESIdleForm : public TESForm
{
};

class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiID) const;
};

class TESTopic : public TESForm
{
public:
    char pad20[0x40 - 0x20];
    TESQuest* pOwnerQuest;        // 0x40
    TESQuest* GetOwnerQuest() const { return pOwnerQuest; }
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;       // 0x20
};

namespace BGSAudio
{
BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

// `anonymous namespace'::ResponseWarn
void ResponseWarn(const char* apType, TESForm* apOwner, unsigned int auiFormID);

class TESResponse
{
public:
    struct RespData
    {
        unsigned short uiPercent;
        unsigned short usPad;
    };

    void InitItem(TESForm* apOwner);

    BGSSoundDescriptorForm* GetVoiceSound() const;
    void SetVoiceSound(BGSSoundDescriptorForm* apSound);
    TESIdleForm* GetSpeakerIdle() const;
    void SetSpeakerIdle(TESIdleForm* apIdle);
    TESIdleForm* GetListenerIdle() const;
    void SetListenerIdle(TESIdleForm* apIdle);
    BGSCameraPath* GetCameraPath() const;
    void SetCameraPath(BGSCameraPath* apPath);
    unsigned int GetCameraTargetAlias() const;
    void SetCameraTargetAlias(unsigned int auiAlias);
    unsigned int GetCameraLocationAlias() const;
    void SetCameraLocationAlias(unsigned int auiAlias);

    void* ResponseText;           // 0x00
    TESResponse* pNext;           // 0x08
    RespData Data;                // 0x10
    unsigned int FaceArchetype;   // 0x14
};

// src: PC_PDB_2019 0x140612150
void TESResponse::InitItem(TESForm* apOwner)
{
    unsigned int formID = 0;

    BGSSoundDescriptorForm* psound = GetVoiceSound();
    if (psound)
    {
        formID = (unsigned int)(uintptr_t)psound;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            psound = BGSAudio::GetSoundDescriptor(formID);
            if (!psound)
                ResponseWarn("Sound", apOwner, formID);
        }
        SetVoiceSound(psound);
    }

    TESIdleForm* pSpeakerIdle = GetSpeakerIdle();
    if (pSpeakerIdle)
    {
        formID = (unsigned int)(uintptr_t)pSpeakerIdle;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
            if (!pSpeakerIdle)
                ResponseWarn("speaker idle", apOwner, formID);
        }
        SetSpeakerIdle(pSpeakerIdle);
    }

    TESIdleForm* pListenerIdle = GetListenerIdle();
    if (pListenerIdle)
    {
        formID = (unsigned int)(uintptr_t)pListenerIdle;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            pListenerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
            if (!pListenerIdle)
                ResponseWarn("listener idle", apOwner, formID);
        }
        SetListenerIdle(pListenerIdle);
    }

    TESTopicInfo* pInfo = (apOwner && apOwner->cFormType == INFO_ID) ? static_cast<TESTopicInfo*>(apOwner) : 0;
    TESTopic* pownerTopic = pInfo->pParentTopic;
    TESQuest* pownerQuest = pownerTopic ? pownerTopic->GetOwnerQuest() : 0;
    if (pownerQuest)
    {
        unsigned int uiTarget = GetCameraTargetAlias();
        if (uiTarget != 0xFFFFFFFF && !pownerQuest->GetAlias(uiTarget))
            SetCameraTargetAlias(0xFFFFFFFF);
        unsigned int uiLocation = GetCameraLocationAlias();
        if (uiLocation != 0xFFFFFFFF && !pownerQuest->GetAlias(uiLocation))
            SetCameraLocationAlias(0xFFFFFFFF);
    }
    else
    {
        SetCameraTargetAlias(0xFFFFFFFF);
        SetCameraLocationAlias(0xFFFFFFFF);
    }

    unsigned int uiPathID = (unsigned int)(uintptr_t)GetCameraPath();
    TESForm* pform = TESForm::GetFormByNumericID(uiPathID);
    if (pform && pform->cFormType == CPTH_ID)
        SetCameraPath((BGSCameraPath*)pform);
    else
        SetCameraPath(0);
    if (Data.uiPercent > 100)
        Data.uiPercent = 0;
}
}   // namespace ns_TESResponse_InitItem

// @f4 0x1406123a0  shared/tesforms/character/TESResponse.cpp:114
void BGSLocalizedStringIL_QString();

void TESResponse_GetResponseText(void)
{
    BGSLocalizedStringIL_QString();
    return;
}

// @f4 0x1406123b0  shared/tesforms/character/TESResponse.cpp:396
namespace ns_TESResponse_GetAudioQuestTopicCombined {
// src: PC_PDB_2019 0x1406123b0  TESResponse::GetAudioQuestTopicCombined
extern int FormatTextBuffer(char* buf, unsigned __int64 size, const char* fmt, ...);
static inline const char* GetEDID(void* o) { return ((TESForm *)o)->GetFormEditorID(); }
struct TESTopic { char pad[0x40]; void* pOwnerQuest; };

void TESResponse_GetAudioQuestTopicCombined(const TESTopic* apTopic, char* apOutBuffer, unsigned int auiBufferSize)
{
    if (!auiBufferSize) return;
    if (!apOutBuffer || !apTopic || !apTopic->pOwnerQuest) return;
    apOutBuffer[0] = 0;
    char pquestname[0x110];
    char ptopicname[0x110];
    const char* s = GetEDID(apTopic->pOwnerQuest);
    char* d = pquestname;
    while ((*d++ = *s++)) {}
    s = GetEDID((void*)apTopic);
    d = ptopicname;
    while ((*d++ = *s++)) {}
    unsigned __int64 iqlen = strlen(pquestname);
    unsigned __int64 tl = strlen(ptopicname);
    if (iqlen + tl > 0x19) {
        unsigned __int64 imaxtlen = 0xf;
        if (iqlen > 10) pquestname[10] = 0;
        else imaxtlen = 0x19 - iqlen;
        ptopicname[imaxtlen] = 0;
    }
    FormatTextBuffer(apOutBuffer, auiBufferSize, "%s_%s", pquestname, ptopicname);
}
}   // namespace ns_TESResponse_GetAudioQuestTopicCombined

// @f4 0x1406124f0  shared/tesforms/character/TESResponse.cpp:439
namespace ns_TESResponse_GetAudioFilename {
struct R24F0Form;

// A form as the name builder reads it: its id at +0x14, its topic at +0x20 and its shared info at +0x30.
struct R24F0Form {
    char unk00[0x14];         // 00
    uint32_t formID;          // 14
    char unk18[0x08];         // 18
    R24F0Form* topic;         // 20
    char unk28[0x08];         // 28
    R24F0Form* shared;        // 30
};

// A response: its number at +0x12.
struct TESResponse {
    char unk00[0x12];         // 00
    uint8_t Data_ucResponseID;           // 12
    void GetAudioFilename(char* name, R24F0Form* topic, R24F0Form* info, bool withTopic) const;
};

const char* TESTopicInfo_GetOverrideFilename(R24F0Form* info);                    // the info's editor id, or NULL
void* TESForm_GetFile(R24F0Form* form, uint32_t index);          // the form's file
bool TESFile_GetSmallFile(void* file);                                // whether the file is a light file
void TESResponse_GetAudioQuestTopicCombined(R24F0Form* topic, char* buffer, uint32_t size);  // the topic's name
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);  // formats text

// src: PDB 1.10.155 (name) (a response's file name).
// Builds the response's file name: "New Response" for response 0, else the info's editor id or its file-local id
// (with the topic's name in front when asked) followed by the response number.
void TESResponse::GetAudioFilename(char* apDest, R24F0Form* apOwnerTopic, R24F0Form* apOwnerInfo, bool abIncludeQuestAndTopic) const
{
    if (!apOwnerTopic || !apOwnerInfo) {
        return;
    }
    if (apOwnerInfo->shared) {
        apOwnerTopic = apOwnerInfo->shared->topic;
        apOwnerInfo = apOwnerInfo->shared;
    }
    const uint32_t temp = Data_ucResponseID;
    if (temp) {
        const char* poverride = TESTopicInfo_GetOverrideFilename(apOwnerInfo);
        if (poverride) {
            BSsprintf_char_uint64(apDest, 0x104, "%s_%u", poverride, temp);
            return;
        }
        void* pownerFile = TESForm_GetFile(apOwnerInfo, 0);
        const uint32_t mask = pownerFile && TESFile_GetSmallFile(pownerFile) ? 0xFFF : 0xFFFFFF;
        const uint32_t infoID = apOwnerInfo->formID & mask;
        if (abIncludeQuestAndTopic) {
            char pcombined[0x104];
            TESResponse_GetAudioQuestTopicCombined(apOwnerTopic, pcombined, sizeof(pcombined));
            BSsprintf_char_uint64(apDest, 0x104, "%s_%08X_%u", pcombined, infoID, temp);
        } else {
            BSsprintf_char_uint64(apDest, 0x104, "%08X_%u", infoID, temp);
        }
    } else {
        strcpy_s(apDest, 0x104, "New Response");
    }
}
}   // namespace ns_TESResponse_GetAudioFilename

// @f4 0x140612630  shared/tesforms/character/TESResponse.cpp:310
namespace ns_TESResponse_GetAnimFaceArchType {
struct TESResponse;

struct TESResponse
{
	char pad00[0x14];
	unsigned short FaceArchetype;
    void GetAnimFaceArchType();
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void TESResponse::GetAnimFaceArchType()
{
	BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AnimFaceArchetype, FaceArchetype);
}
}   // namespace ns_TESResponse_GetAnimFaceArchType

// @f4 0x140612650  shared/tesforms/character/TESResponse.cpp:317
namespace ns_TESResponse_SetAnimFaceArchType {
struct TESResponse;

struct TESResponse
{
	char pad00[0x14];
	unsigned short FaceArchetype;
    void SetAnimFaceArchType(unsigned __int64 auiArg1);
};

unsigned short BGSKeyword_GetIndexForTypedKeyword(unsigned __int64, unsigned int);

void TESResponse::SetAnimFaceArchType(unsigned __int64 apArchetype)
{
	unsigned short indexForTypedKeyword = BGSKeyword_GetIndexForTypedKeyword(apArchetype, BGSKeyword::AnimFaceArchetype);
	unsigned __int64 v0 = indexForTypedKeyword;
	FaceArchetype = (unsigned short)v0;
}
}   // namespace ns_TESResponse_SetAnimFaceArchType

// @f4 0x140612720  shared/tesforms/character/TESResponse.cpp:335
namespace ns_TESResponse_SetSpeakerIdle {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


class TESIdleForm;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, TESIdleForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, TESIdleForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    ResponseIdleTraits;

extern BSReadWriteLock SpeakIdleMapLock;                          // guards the response override maps
extern BSTScatterTable<ResponseIdleTraits> AllSpeakIdleMap_at_8;      // response -> speaker idle

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetSpeakerIdle(TESIdleForm* apIdle);

    void* ResponseText;         // 00 (BGSLocalizedStringIL)
    TESResponse* pNext;         // 08
    uint32_t Data;              // 10 (TESResponse::RespData)
    uint32_t FaceArchetype;     // 14 (BGSTypedKeywordValue<15>)
};

// src: PC_PDB_2019 0x140612720
void TESResponse::SetSpeakerIdle(TESIdleForm* apIdle)
{
    SpeakIdleMapLock.LockForWrite();
    if (!apIdle)
        AllSpeakIdleMap_at_8.Remove(this);
    else
        AllSpeakIdleMap_at_8.SetAt(this, apIdle);
    SpeakIdleMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetSpeakerIdle

// @f4 0x140612940  shared/tesforms/character/TESResponse.cpp:358
namespace ns_TESResponse_SetListenerIdle {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


class TESIdleForm;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, TESIdleForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, TESIdleForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock ListenIdleMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllListenIdleMap_at_8;        // TESResponse -> listener idle

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetListenerIdle(TESIdleForm* apIdle);
};

// src: PC_PDB_2019 0x140612940
void TESResponse::SetListenerIdle(TESIdleForm* apIdle)
{
    ListenIdleMapLock.LockForWrite();
    if (!apIdle)
        AllListenIdleMap_at_8.Remove(this);
    else
        AllListenIdleMap_at_8.SetAt(this, apIdle);
    ListenIdleMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetListenerIdle

// @f4 0x140612b60  shared/tesforms/character/TESResponse.cpp:381
namespace ns_TESResponse_SetVoiceSound {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock VoiceSoundMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllVoiceSoundMap_at_8;        // TESResponse -> voice sound

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetVoiceSound(BGSSoundDescriptorForm* apVoiceSound);
};

// src: PC_PDB_2019 0x140612b60
void TESResponse::SetVoiceSound(BGSSoundDescriptorForm* apVoiceSound)
{
    VoiceSoundMapLock.LockForWrite();
    if (!apVoiceSound)
        AllVoiceSoundMap_at_8.Remove(this);
    else
        AllVoiceSoundMap_at_8.SetAt(this, apVoiceSound);
    VoiceSoundMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetVoiceSound

// @f4 0x140612de0  shared/tesforms/character/TESResponse.cpp:228
namespace ns_TESResponse_SetCameraPath {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, BGSCameraPath*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, BGSCameraPath*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock CameraPathMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllCameraPathMap_at_8;        // TESResponse -> camera path

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraPath(BGSCameraPath* apPath);
};

// src: PC_PDB_2019 0x140612de0
void TESResponse::SetCameraPath(BGSCameraPath* apPath)
{
    CameraPathMapLock.LockForWrite();
    if (!apPath)
        AllCameraPathMap_at_8.Remove(this);
    else
        AllCameraPathMap_at_8.SetAt(this, apPath);
    CameraPathMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetCameraPath

// @f4 0x140613000  shared/tesforms/character/TESResponse.cpp:275
namespace ns_TESResponse_SetCameraTargetAlias {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock CamTargetMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllCamTargetMap_at_8;        // TESResponse -> camera target alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraTargetAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613000
void TESResponse::SetCameraTargetAlias(uint32_t aID)
{
    CamTargetMapLock.LockForWrite();
    if (aID == (uint32_t)-1)
        AllCamTargetMap_at_8.Remove(this);
    else
        AllCamTargetMap_at_8.SetAt(this, aID);
    CamTargetMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetCameraTargetAlias

// @f4 0x140613220  shared/tesforms/character/TESResponse.cpp:298
namespace ns_TESResponse_SetCameraLocationAlias {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock CamLocMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllCamLocMap_at_8;        // TESResponse -> camera location alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraLocationAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613220
void TESResponse::SetCameraLocationAlias(uint32_t aID)
{
    CamLocMapLock.LockForWrite();
    if (aID == (uint32_t)-1)
        AllCamLocMap_at_8.Remove(this);
    else
        AllCamLocMap_at_8.SetAt(this, aID);
    CamLocMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetCameraLocationAlias

// @f4 0x140613450  shared/tesforms/character/TESResponse.cpp:252
namespace ns_TESResponse_SetStopOnSceneEnd {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, bool, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, bool,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock StopOnSceneEndMapLock;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> AllStopOnSceneEndMap_at_8;        // TESResponse -> stop on scene end flag

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetStopOnSceneEnd(bool abFlag);
};

// src: PC_PDB_2019 0x140613450
void TESResponse::SetStopOnSceneEnd(bool abFlag)
{
    StopOnSceneEndMapLock.LockForWrite();
    if (!abFlag)
        AllStopOnSceneEndMap_at_8.Remove(this);
    else
        AllStopOnSceneEndMap_at_8.SetAt(this, abFlag);
    StopOnSceneEndMapLock.UnlockWrite();
}
}   // namespace ns_TESResponse_SetStopOnSceneEnd

// @f4 0x1406135d0  shared/tesforms/character/TESResponse.cpp:157
namespace ns_TESResponse_GetAudioFullPath {
class TESResponse;
class TESTopic;

struct TESTopicInfo
{
    uint32_t FormID() const { return pDataInfo ? pDataInfo->iFormID : iFormID; }

    char pad00[0x14];
    uint32_t iFormID;                    // 0x14
    char pad18[0x30 - 0x18];
    TESTopicInfo* pDataInfo;      // 0x30
};

struct TESFile
{
    char pad00[0x70];
    char filename[0x104];               // 0x70
};

struct FileArray
{
    TESFile** data;           // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

struct TESDataHandler
{
    TESFile* GetFile(uint32_t formID) const
    {
        uint32_t index = formID >> 24;
        if (index == 0xfe)
        {
            uint32_t lightIndex = (formID >> 12) & 0xfff;
            if (lightIndex < smallFiles.size)
                return smallFiles.data[lightIndex];
        }
        else if (index < files.size)
            return files.data[index];
        return 0;
    }

    char pad00[0xfc0];
    FileArray files;          // 0xfc0
    FileArray smallFiles;     // 0xfd8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* TESResponse_sFileTypeGame_uValue_str;
extern const char str_Data_Sound_Voice[];   // "Data\Sound\Voice"

void TESResponse_GetAudioFilename(const void* owner, char* fileName, void* speaker, TESTopicInfo* info, bool full);
bool BuildVoiceFilePath(const void* owner, char* path, const char* root, const char* plugin, const char* voiceType, const char* fileName, const char* extension);

// Builds the voice file path of a topic info line for a voice type.
bool TESResponse_GetAudioFullPath(TESResponse* owner, char* apDest, TESForm* apVoiceType, TESTopic* apOwnerTopic, TESTopicInfo* apOwnerInfo)
{
    char fileName[260];
    TESResponse_GetAudioFilename(owner, fileName, apOwnerTopic, apOwnerInfo, false);
    if (apVoiceType)
    {
        uint32_t formID = apOwnerInfo->FormID();
        TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESFile* file = dataHandler->GetFile(formID);
        if (file)
        {
            const char* voiceName = apVoiceType->GetFormEditorID();
            if (voiceName)
            {
                const char* plugin = file->filename;
                if (plugin && BuildVoiceFilePath(owner, apDest, "Data\\Sound\\Voice", plugin, voiceName, fileName, TESResponse_sFileTypeGame_uValue_str))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_TESResponse_GetAudioFullPath

// @f4 0x1406136f0  shared/tesforms/character/TESResponse.cpp:702
namespace ns_TESResponse_KillSDM {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.destroy();
      next = 0;
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
struct DialogueResponse;
struct TESIdleForm;
struct BGSSoundDescriptorForm;
void BSTScatterTableKernel_NoOpFunctor_BGSCameraPath(DialogueResponse *&, TESForm *&);
struct ResponseForm {
  DialogueResponse *key;
  TESForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_BGSCameraPath(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_TESResponse_bool(DialogueResponse *&, bool &);
struct ResponseFlag {
  DialogueResponse *key;
  bool value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_TESResponse_bool(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_TESIdleForm(DialogueResponse *&, TESIdleForm *&);
struct ResponseIdle {
  DialogueResponse *key;
  TESIdleForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_TESIdleForm(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm(DialogueResponse *&, BGSSoundDescriptorForm *&);
struct ResponseSound {
  DialogueResponse *key;
  BGSSoundDescriptorForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_TESResponse_uint(DialogueResponse *&, int &);
struct ResponseAlias {
  DialogueResponse *key;
  int value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_TESResponse_uint(key, value); }
};
extern ScatterTable<ResponseForm> AllCameraPathMap_at_8;
extern ScatterTable<ResponseFlag> AllStopOnSceneEndMap_at_8;
extern ScatterTable<ResponseIdle> AllSpeakIdleMap_at_8;
extern ScatterTable<ResponseIdle> AllListenIdleMap_at_8;
extern ScatterTable<ResponseSound> AllVoiceSoundMap_at_8;
extern ScatterTable<ResponseAlias> AllCamTargetMap_at_8;
extern ScatterTable<ResponseAlias> AllCamLocMap_at_8;

void TESResponse_KillSDM() {
  if (AllCameraPathMap_at_8.entries) {
    AllCameraPathMap_at_8.destroyEntries();
    AllCameraPathMap_at_8.releaseStorage();
  } else {
    AllCameraPathMap_at_8.capacity = 0;
  }
  AllCameraPathMap_at_8.resetFreeSlots();
  if (AllStopOnSceneEndMap_at_8.entries) {
    AllStopOnSceneEndMap_at_8.destroyEntries();
    AllStopOnSceneEndMap_at_8.releaseStorage();
  } else {
    AllStopOnSceneEndMap_at_8.capacity = 0;
  }
  AllStopOnSceneEndMap_at_8.resetFreeSlots();
  if (AllSpeakIdleMap_at_8.entries) {
    AllSpeakIdleMap_at_8.destroyEntries();
    AllSpeakIdleMap_at_8.releaseStorage();
  } else {
    AllSpeakIdleMap_at_8.capacity = 0;
  }
  AllSpeakIdleMap_at_8.resetFreeSlots();
  if (AllListenIdleMap_at_8.entries) {
    AllListenIdleMap_at_8.destroyEntries();
    AllListenIdleMap_at_8.releaseStorage();
  } else {
    AllListenIdleMap_at_8.capacity = 0;
  }
  AllListenIdleMap_at_8.resetFreeSlots();
  if (AllVoiceSoundMap_at_8.entries) {
    AllVoiceSoundMap_at_8.destroyEntries();
    AllVoiceSoundMap_at_8.releaseStorage();
  } else {
    AllVoiceSoundMap_at_8.capacity = 0;
  }
  AllVoiceSoundMap_at_8.resetFreeSlots();
  if (AllCamTargetMap_at_8.entries) {
    AllCamTargetMap_at_8.destroyEntries();
    AllCamTargetMap_at_8.releaseStorage();
  } else {
    AllCamTargetMap_at_8.capacity = 0;
  }
  AllCamTargetMap_at_8.resetFreeSlots();
  if (AllCamLocMap_at_8.entries) {
    AllCamLocMap_at_8.destroyEntries();
    AllCamLocMap_at_8.releaseStorage();
  } else {
    AllCamLocMap_at_8.capacity = 0;
  }
  AllCamLocMap_at_8.resetFreeSlots();
}
}   // namespace ns_TESResponse_KillSDM

// @f4 0x140613ad0  shared/tesforms/character/TESResponse.cpp:129
namespace ns_TESResponse_TestAudioFullPath {
// src: reasoned name: its only caller passes "Data\Sound\Voice", a plugin name, a voice type folder and a
// file name; this joins them as root\plugin\voicetype\file.extension into a MAX_PATH buffer.
bool BuildVoiceFilePath(const void* owner, char* apDest, const char* apDirPath, const char* apMPFileName,
                        const char* apVoiceTypeName, const char* apFileName, const char* apFileExt)
{
    (void)owner;
    apDest[0] = '\0';
    strcat_s(apDest, 260, apDirPath);
    strcat_s(apDest, 260, "\\");
    strcat_s(apDest, 260, apMPFileName);
    strcat_s(apDest, 260, "\\");
    strcat_s(apDest, 260, apVoiceTypeName);
    strcat_s(apDest, 260, "\\");
    strcat_s(apDest, 260, apFileName);
    strcat_s(apDest, 260, ".");
    strcat_s(apDest, 260, apFileExt);
    return true;
}
}   // namespace ns_TESResponse_TestAudioFullPath

// @f4 0x140613bb0  shared/tesforms/character/TESResponse.cpp:590
namespace ns_ResponseWarn {
extern unsigned char TESForm_RTTI_Type_Descriptor[];  // TESForm RTTI descriptor
extern unsigned char TESTopicInfo_RTTI_Type_Descriptor[];  // TESTopicInfo RTTI descriptor
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;     // MemoryManager init fence

// __RTDynamicCast  // src: PDB 1.10.155
extern void* RTDynamicCast(void* object, int baseOffset, void* fromType, void* toType, int flags);
// TESTopicInfo::GetInfoDisplayText  // src: PDB 1.10.155
extern void TESTopicInfo_GetInfoDisplayText(void* topicInfo, void* outText, bool fullText);
// BSsprintf  // src: PDB 1.10.155
extern int BSsprintf_char_uint64(char* buffer, unsigned __int64 size, const char* format, ...);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* buffer, void* memory, bool align);

struct TESForm {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;  // 0x14
};

class TESQuest;


struct BSStringT_char_1 {
    char* pString;      // 0x00
    unsigned int uiLen; // 0x08
};

struct TESFormVtable {
    unsigned char gap[0x1d0];
    const char* (*getEditorID)(TESForm*);
};

inline const char* GetEditorID(TESForm* form)
{
    return ((TESFormVtable*)form->vtbl)->getEditorID(form);
}

// `anonymous namespace'::ResponseWarn  // src: PC_PDB_2019 0x140613bb0
void ResponseWarn(const char* apTypeText, TESForm* apOwner, unsigned int auiID)
{
    char formstring[272];

    TESTopicInfo* pInfo = (TESTopicInfo*)RTDynamicCast(apOwner, 0, TESForm_RTTI_Type_Descriptor, TESTopicInfo_RTTI_Type_Descriptor, 0);
    TESTopic* ptopic = pInfo->pParentTopic;
    TESForm* pOwnerQuest = (TESForm*)ptopic->pOwnerQuest;

    BSStringT_char_1 infotext;
    infotext.pString = nullptr;
    infotext.uiLen = 0;
    TESTopicInfo_GetInfoDisplayText(pInfo, &infotext, true);

    const char* pString = "";
    if (pOwnerQuest != nullptr)
    {
        unsigned int questFormID = pOwnerQuest->iFormID;
        unsigned int topicFormID = ptopic->iFormID;
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        unsigned int iFormID = pInfo->iFormID;
        const char* topicEditorID = GetEditorID((TESForm*)ptopic);
        const char* questEditorID = GetEditorID(pOwnerQuest);
        BSsprintf_char_uint64(formstring, 0x104, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", iFormID, pString, questEditorID,
                      questFormID, topicEditorID, topicFormID);
    }
    else
    {
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        BSsprintf_char_uint64(formstring, 0x104, "TopicInfo %08X \"%s\" in UNKNOWN quest or topic", pInfo->iFormID, pString);
    }

    char* allocated = infotext.pString;
    if (allocated != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, allocated, false);
    }
}
}   // namespace ns_ResponseWarn

// @f4 0x140613d40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESResponse_lambda_770fd491_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESResponse_lambda_770fd491_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TESResponse_lambda_770fd491_operator_call

// @f4 0x140613dc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESResponse_lambda_bd474d9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESResponse_lambda_bd474d9a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESResponse_lambda_bd474d9a_operator_call

// @f4 0x140613e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESResponse_lambda_625c27b1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESResponse_lambda_625c27b1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESResponse_lambda_625c27b1_operator_call

// @f4 0x140613ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESResponse_lambda_625c27b1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESResponse_lambda_625c27b1_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESResponse_lambda_625c27b1_helper_func_cdecl

// @f4 0x140613f20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESResponse_lambda_f587d7cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESResponse_lambda_f587d7cd_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESResponse_lambda_f587d7cd_operator_call

// @f4 0x140613f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESResponse_lambda_f587d7cd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESResponse_lambda_f587d7cd_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESResponse_lambda_f587d7cd_helper_func_cdecl

// @f4 0x140613f70  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESResponse: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESResponse(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140613f90  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESResponse_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESResponse_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESResponse_BSIntToType

// @f4 0x140613fb0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_TESResponse_ptr_unsigned_int {
    uint64_t Key;
    uint64_t value;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESResponse_ptr_unsigned_int), pfree, sizeof(BSTScatterTableEntry_TESResponse_ptr_unsigned_int));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor

// @f4 0x140614080  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath {
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr
{
    void* Key;
    void* Value;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext;
};

struct PointerTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* apTable, uint32_t auiHashValue, void* const& arKey)
{
    bool removed = false;
    if (apTable)
    {
        BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pentry = apTable + (size_t(capacity - 1) & auiHashValue);
        if (pentry->pNext)
        {
            void* lookupKey = arKey;
            BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pprev = 0;
            do
            {
                if (pentry->Key == lookupKey)
                {
                    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pfree = pentry->pNext;
                    removed = true;
                    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* end = chainEnd;
                    if (pfree == end)
                    {
                        if (pprev)
                            pprev->pNext = end;
                        pentry->pNext = 0;
                    }
                    else
                    {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr), pfree, sizeof(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath

// @f4 0x140614150  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr), pfree, sizeof(BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm

// @f4 0x140614220  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr), pfree, sizeof(BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm

// @f4 0x1406142f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool {
struct BSTScatterTableEntry_TESResponse_ptr_bool
{
    void* Key;
    void* value;
    BSTScatterTableEntry_TESResponse_ptr_bool* pNext;
};

struct PointerTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_TESResponse_ptr_bool* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(BSTScatterTableEntry_TESResponse_ptr_bool* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(BSTScatterTableEntry_TESResponse_ptr_bool* apTable, uint32_t auiHashValue, void* const& arKey)
{
    bool removed = false;
    if (apTable)
    {
        BSTScatterTableEntry_TESResponse_ptr_bool* pentry = apTable + (size_t(capacity - 1) & auiHashValue);
        if (pentry->pNext)
        {
            BSTScatterTableEntry_TESResponse_ptr_bool* pprev = 0;
            do
            {
                if (pentry->Key == arKey)
                {
                    BSTScatterTableEntry_TESResponse_ptr_bool* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == chainEnd)
                    {
                        if (pprev)
                            pprev->pNext = chainEnd;
                        pentry->pNext = 0;
                    }
                    else
                    {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESResponse_ptr_bool), pfree, sizeof(BSTScatterTableEntry_TESResponse_ptr_bool));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool

// @f4 0x1406143c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESResponse {
struct BSTScatterTableEntry_TESResponse_ptr_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t pad;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pTerminator;
};
bool BSTScatterTableKernel_GetAt_TESResponse(BSTScatterTableKernel* t, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_unsigned_int* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint64_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESResponse

// @f4 0x140614430  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse {
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse

// @f4 0x1406144a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESResponse_2 {
struct BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_TESResponse_2(BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_TESResponse_2(BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESResponse_2

// @f4 0x140614510  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_TESIdleForm_TESResponse(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140614580  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.


struct BSTScatterTableKernel
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pTerminator);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse(BSTScatterTableKernel* table, ScatterEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey, unsigned char* aValue)
{
    ScatterEntry* entry = table->FindEntry(apTable, auiHashValue, *aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse

// @f4 0x1406146b0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESIdleForm_TESForm_DefaultFormIDResolver_TESIdleForm {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESIdleForm : public TESForm
{
public:
    virtual ~TESIdleForm();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_TESIdleForm_TESForm_DefaultFormIDResolver_TESIdleForm(TESIdleForm** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<TESIdleForm*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESIdleForm_TESForm_DefaultFormIDResolver_TESIdleForm

// @f4 0x140614730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESResponse_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESResponse_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESResponse_uint

// @f4 0x1406147f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCameraPath {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSCameraPath(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCameraPath

// @f4 0x1406148b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESResponse_BGSSoundDescriptorForm {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESResponse_BGSSoundDescriptorForm(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESResponse_BGSSoundDescriptorForm

// @f4 0x140614970  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESIdleForm {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


typedef void (*EntryDestroyer)(void* key, void* value);

// Hash-map bookkeeping with its bucket array at 0x20.
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;    // 0x04
    uint32_t uiFree;   // 0x08
    uint32_t uiLastFree;  // 0x0c
    uint8_t pad10[0x10];
    HashEntry* pTable;   // 0x20

    void BSTScatterTableBase_KillTable_TESIdleForm(EntryDestroyer destroy, bool freeMemory);
};

// Destroys every used bucket, optionally releases the bucket array, and resets the free list.
void BSTScatterTableBase::BSTScatterTableBase_KillTable_TESIdleForm(EntryDestroyer aFunctor, bool abFreeMemory)
{
    HashEntry* pentry = pTable;
    if (pentry)
    {
        for (uint32_t uisize = uiSize; uisize != 0; ++pentry)
        {
            --uisize;
            if (pentry->next)
            {
                aFunctor(pentry, &pentry->value);
                pentry->next = 0;
            }
        }
        if (abFreeMemory)
        {
            GameHeapFree(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESIdleForm

// @f4 0x140614a30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESResponse_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESResponse_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESResponse_BSTScatterTableHeapAllocator

// @f4 0x140614af0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_TESResponse_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_TESResponse_ptr_unsigned_int* BSTScatterTableKernel_TESResponse_ptr_unsigned_int_GetNewEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_TESResponse_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESResponse_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESResponse_ptr_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESResponse_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pentry = BSTScatterTableKernel_TESResponse_ptr_unsigned_int_GetNewEntry(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor

// @f4 0x140614c60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSCameraPath(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCameraPath(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor

// @f4 0x140614dd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor

// @f4 0x140614f40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESIdleForm(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESIdleForm(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor

// @f4 0x1406150b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor {

struct BSTScatterTableEntry_TESResponse_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_TESResponse_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESResponse_ptr_bool* pTerminator;
};

extern BSTScatterTableEntry_TESResponse_ptr_bool* BSTScatterTableKernel_GetNewEntry_TESResponse_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_TESResponse_ptr_bool* entry, BSTScatterTableEntry_TESResponse_ptr_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESResponse_ptr_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESResponse_ptr_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESResponse_ptr_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESResponse_ptr_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESResponse_ptr_bool* pentry = BSTScatterTableKernel_GetNewEntry_TESResponse_bool(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESResponse_ptr_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor

// @f4 0x140615220  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableKernel {

struct HashMap
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocatorState;
    MapEntry* entries;

    bool BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableKernel(const uint64_t& key, const uint32_t& value, bool* inserted);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(HashMap* map, MapEntry* entries, uint32_t hash,
                  const uint64_t& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_TESResponse_uint(HashMap* map);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

bool HashMap::BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableKernel(const uint64_t& aKey, const uint32_t& aValue, bool* arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    bool bresult = BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(this, entries, hash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_TESResponse_uint(this);
        bresult = BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(this, entries, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableKernel

// @f4 0x1406152b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSCameraPath(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSCameraPath(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableKernel

// @f4 0x140615340  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableKernel

// @f4 0x1406153d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESIdleForm(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESIdleForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableKernel

// @f4 0x140615460  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESResponse_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESResponse_bool(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableKernel

// @f4 0x140615a50  shared/misc/BGSLocalizedString.h:163
namespace ns_BGSLocalizedStringIL_ctor {
class BGSLocalizedStringIL;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_QString(void*);
void BSFixedStringCS_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BGSLocalizedStringIL_ctor(BGSLocalizedStringIL* object)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedStringCS_ctor_char(object, BSFixedString_QString(BSFixedString_QEmptyString_empty));
    return object;
}
}   // namespace ns_BGSLocalizedStringIL_ctor

// @f4 0x140615c40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESResponse_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESResponse_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESResponse_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESResponse_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESResponse_uint

// @f4 0x140615d00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCameraPath {
struct MemoryManager;

struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr
{
    const void* key;
    void* Value;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext;
};

struct PointerRegistry
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* chainEnd;
    void* allocator;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSCameraPath(const void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSCameraPath(PointerRegistry* table)
{
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining-- != 0;)
        {
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSCameraPath(&entry->key, &entry->Value);
                entry->pNext = 0;
            }
            ++entry;
        }
        FreeSlots(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSCameraPath

// @f4 0x140615dc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESResponse_BGSSoundDescriptorForm {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESResponse_BGSSoundDescriptorForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESResponse_BGSSoundDescriptorForm

// @f4 0x140615e80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESIdleForm {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESIdleForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESIdleForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESIdleForm(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESIdleForm

// @f4 0x140615f40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESResponse_bool {
// BSTScatterTableBase_dtor_TESResponse_bool: clears a hash map. Every occupied entry is destroyed and unlinked, the entry
// block goes back to the pool, and the map is left empty.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_TESResponse_bool(MapEntry* a_entry, void** a_value);

struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    void* unk18;
    MapEntry* pTable;
};

void BSTScatterTableBase_dtor_TESResponse_bool(BSTScatterTableBase* a_map)
{
    MapEntry* entry = a_map->pTable;
    if (entry) {
        unsigned int remaining = a_map->uiSize;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_TESResponse_bool(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        MapEntry* block = a_map->pTable;
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        a_map->uiSize = 0;
        a_map->uiFree = 0;
        a_map->pTable = 0;
        a_map->uiLastFree = 0;
    } else {
        a_map->uiSize = 0;
        a_map->uiFree = 0;
        a_map->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESResponse_bool

// @f4 0x140616110
namespace ns_BGSLocalizedStringIL_operator_assign {
void BSFixedStringCS_operator_assign(void* apThis);

void* BGSLocalizedStringIL_operator_assign(void* apThis)
{
	BSFixedStringCS_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_BGSLocalizedStringIL_operator_assign

// @f4 0x140616180  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESIdleForm_operator_call {
// src: RTTI
class TESIdleForm : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESIdleForm.
TESIdleForm* TESForm_DefaultFormIDResolver_TESIdleForm_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESIdleForm*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESIdleForm_operator_call

// @f4 0x140616200
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BSTScatterTableDefaultKVStorage

// @f4 0x140616250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCameraPath {
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr { char pad00[0x10]; BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSCameraPath(BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCameraPath

// @f4 0x1406162a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BGSSoundDescriptorForm {
struct BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr { char pad00[0x10]; BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BGSSoundDescriptorForm(BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BGSSoundDescriptorForm

// @f4 0x1406162f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESIdleForm {
struct BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr { char pad00[0x10]; BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESIdleForm(BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESIdleForm

// @f4 0x140616340
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_bool {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSTScatterTableEntry_TESResponse_ptr_bool
{
    const void* Key;
    uint64_t state;
    void* pNext;

    BSTScatterTableEntry_TESResponse_ptr_bool* BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_bool(uint32_t flags);
};

BSTScatterTableEntry_TESResponse_ptr_bool* BSTScatterTableEntry_TESResponse_ptr_bool::BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_bool(uint32_t flags)
{
    pNext = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_bool

// @f4 0x140616390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESResponse_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESResponse_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESResponse_BSTScatterTableDefaultKVStorage

// @f4 0x1406163e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCameraPath {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCameraPath(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCameraPath

// @f4 0x140616430  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESResponse_BGSSoundDescriptorForm {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESResponse_BGSSoundDescriptorForm(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESResponse_BGSSoundDescriptorForm

// @f4 0x140616480  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESIdleForm {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESIdleForm(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESIdleForm

// @f4 0x1406164d0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESResponse_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}

// @f4 0x1406166c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESResponse_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_uint

// @f4 0x140616700  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCameraPath {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCameraPath(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCameraPath

// @f4 0x140616740  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_BGSSoundDescriptorForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESResponse_BGSSoundDescriptorForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_BGSSoundDescriptorForm

// @f4 0x140616780  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESIdleForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESIdleForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESIdleForm

// @f4 0x1406167c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESResponse_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESResponse_bool

// @f4 0x1406168a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESResponse_3 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_unsigned_int {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESResponse_ptr_unsigned_int* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESResponse_ptr_unsigned_int* BSTScatterTableKernel_GetAt_TESResponse_3(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_unsigned_int* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESResponse_ptr_unsigned_int* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_unsigned_int* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESResponse_3

// @f4 0x140616900  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse_2(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_BGSCameraPath_TESResponse_2

// @f4 0x140616960  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESResponse_4 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel_GetAt_TESResponse_4(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESResponse_4

// @f4 0x1406169c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_TESIdleForm_TESResponse_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_TESIdleForm_TESResponse_2(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_TESIdleForm_TESResponse_2

// @f4 0x140616a20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_bool {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_bool* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_bool* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESResponse_ptr_bool* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESResponse_ptr_bool* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse_2(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESResponse_ptr_bool* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESResponse_ptr_bool* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESResponse_bool_TESResponse_2

// @f4 0x140616a80  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TESResponse_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x140616b20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCameraPath {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSCameraPath(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *found = 0;
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCameraPath

// @f4 0x140616bc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESResponse_BGSSoundDescriptorForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_TESResponse_BGSSoundDescriptorForm(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESResponse_BGSSoundDescriptorForm

// @f4 0x140616c60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESIdleForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_TESIdleForm(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESIdleForm

// @f4 0x140616d00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESResponse_bool {
struct BSTScatterTableEntry_TESResponse_ptr_bool {
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_TESResponse_ptr_bool* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_TESResponse_ptr_bool* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_TESResponse_ptr_bool* pTable;

    bool BSTScatterTableBase_GetAtImpl_TESResponse_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_TESResponse_bool(const uint64_t* aKey, uint8_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableEntry_TESResponse_ptr_bool* found = 0;
    if (pTable) {
        BSTScatterTableEntry_TESResponse_ptr_bool* nd = &pTable[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESResponse_bool

// @f4 0x140616dc0  bscore/BSTScatterTable.h:236
// src: PDB 1.10.155 name BSTScatterTableKernel::GetNewEntry.
struct SlotEntry { uint64_t Key; uint64_t unk08; void* pNext; };
struct SlotPool { uint32_t unk00; uint32_t uiSize; uint32_t count; uint32_t uiLastFree; };
// Walks the slot ring backwards from the cursor until an unowned entry is found.
// description (ours): from the pool's cursor/count layout and the null-owner probe.
SlotEntry* BSTScatterTableKernel_TESResponse_ptr_unsigned_int_GetNewEntry(SlotPool* pool, SlotEntry* apTable)
{
    SlotEntry* presult = nullptr;
    uint32_t count = pool->count;
    if (count != 0) {
        uint32_t mask = pool->uiSize - 1;
        uintptr_t index = pool->uiLastFree;
        do {
            uint32_t slot = (uint32_t)(index - 1) & mask;
            index = slot;
            pool->uiLastFree = (uint32_t)index;
            SlotEntry* pentry = &apTable[slot];
            if (pentry->pNext == nullptr) { presult = pentry; }
        } while (presult == nullptr);
        pool->count = count - 1;
    }
    return presult;
}

// @f4 0x140616e20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCameraPath {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* BSTScatterTableKernel_GetNewEntry_BGSCameraPath(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* apTable)
{
    BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCameraPath

// @f4 0x140616e80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* apTable)
{
    BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESResponse_ptr_BGSSoundDescriptorForm_ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm

// @f4 0x140616ee0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESIdleForm {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* BSTScatterTableKernel_GetNewEntry_TESIdleForm(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* apTable)
{
    BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESResponse_ptr_TESIdleForm_ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESIdleForm

// @f4 0x140616f40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESResponse_bool {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESResponse_ptr_bool {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESResponse_ptr_bool* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESResponse_ptr_bool* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESResponse_ptr_bool* BSTScatterTableKernel_GetNewEntry_TESResponse_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_TESResponse_ptr_bool* apTable)
{
    BSTScatterTableEntry_TESResponse_ptr_bool* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESResponse_ptr_bool* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESResponse_bool

// @f4 0x140616fb0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESResponse_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESResponse_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESResponse_Hash

// @f4 0x140617200  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESResponse_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_uint

// @f4 0x140617210  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCameraPath {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCameraPath()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCameraPath

// @f4 0x140617220  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_BGSSoundDescriptorForm

// @f4 0x140617230  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESIdleForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESIdleForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESIdleForm

// @f4 0x140617240  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESResponse_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESResponse_bool

// @f4 0x140617250  shared/tesforms/character/TESTopicInfo.h:558
namespace ns_TESTopicInfo_QDataInfo {
struct TESTopicInfo {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESTopicInfo* QDataInfo();
};

TESTopicInfo* TESTopicInfo::QDataInfo() {
    return pDataInfo;
}
}   // namespace ns_TESTopicInfo_QDataInfo

// @f4 0x140617260  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESResponse_unsigned_int_QKey(void* self) { return self; }

// @f4 0x140617270  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESResponse_BGSCameraPath_QKey(void* self) { return self; }

// @f4 0x140617280  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESResponse_BGSSoundDescriptorForm_QKey(void* self) { return self; }

// @f4 0x140617290  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESResponse_TESIdleForm_QKey(void* self) { return self; }

// @f4 0x1406172a0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESResponse_bool_QKey(void* self) { return self; }

// @f4 0x1406172b0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESResponse_uint(void* self) { return self; }

// @f4 0x1406172c0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSCameraPath(void* self) { return self; }

// @f4 0x1406172d0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESResponse_BGSSoundDescriptorForm(void* self) { return self; }

// @f4 0x1406172e0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESIdleForm(void* self) { return self; }

// @f4 0x1406172f0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESResponse_bool(void* self) { return self; }

// @f4 0x140617300  shared/tesforms/character/TESResponse.h:140
struct TESResponse {
    uint64_t ResponseText;
    TESResponse* pNext;
    TESResponse* QNext();
};

TESResponse* TESResponse::QNext() {
    return pNext;
}

// @f4 0x140617310  bscore/BSTScatterTable.h:163
extern uint8_t BSTScatterTableKernel_deadbeef_TESResponse_uint[];

// Returns the address of a static object.
void* BSTScatterTableKernel_QTerminatorAddr_TESResponse_uint()
{
    return BSTScatterTableKernel_deadbeef_TESResponse_uint;
}

// @f4 0x140617320  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSCameraPath;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143716398.
void* BSTScatterTableKernel_QTerminatorAddr_BGSCameraPath()
{
    return &BSTScatterTableKernel_deadbeef_BGSCameraPath;
}

// @f4 0x140617330  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_TESResponse_BGSSoundDescriptorForm;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437163a8.
void* BSTScatterTableKernel_QTerminatorAddr_TESResponse_BGSSoundDescriptorForm()
{
    return &BSTScatterTableKernel_deadbeef_TESResponse_BGSSoundDescriptorForm;
}

// @f4 0x140617340  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_TESIdleForm;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437163a4.
void* BSTScatterTableKernel_QTerminatorAddr_TESIdleForm()
{
    return &BSTScatterTableKernel_deadbeef_TESIdleForm;
}

// @f4 0x140617350  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_TESResponse_bool;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x14371639c.
void* BSTScatterTableKernel_QTerminatorAddr_TESResponse_bool()
{
    return &BSTScatterTableKernel_deadbeef_TESResponse_bool;
}

// @f4 0x140617360  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_TESResponse_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_unsigned_int_QValue

// @f4 0x140617370  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_BGSCameraPath_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_TESResponse_BGSCameraPath_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_BGSCameraPath_QValue

// @f4 0x140617380  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESResponse {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESResponse(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESResponse

// @f4 0x140617390  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_TESIdleForm_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_TESResponse_TESIdleForm_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_TESIdleForm_QValue

// @f4 0x1406173a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_bool_QValue {
struct BSTScatterTableDefaultKVStorage_TESResponse_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableDefaultKVStorage_TESResponse_bool_QValue(BSTScatterTableDefaultKVStorage_TESResponse_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESResponse_bool_QValue

// @f4 0x1406173b0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESResponse_uint {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_TESResponse_uint(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESResponse_uint

// @f4 0x1406173c0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCameraPath {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BGSCameraPath(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCameraPath

// @f4 0x1406173d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESResponse_BGSSoundDescriptorForm {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_TESResponse_BGSSoundDescriptorForm(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESResponse_BGSSoundDescriptorForm

// @f4 0x1406173e0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESIdleForm {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_TESIdleForm(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESIdleForm

// @f4 0x1406173f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESResponse_bool {
struct BSTScatterTableEntry_TESResponse_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableEntry_QValue_TESResponse_bool(BSTScatterTableEntry_TESResponse_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESResponse_bool

// @f4 0x140617400  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESResponse_uint {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESResponse_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESResponse_uint() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESResponse_uint

// @f4 0x140617510  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCameraPath {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSCameraPath();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSCameraPath() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCameraPath

// @f4 0x140617620  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm

// @f4 0x140617730  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESIdleForm {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESIdleForm();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESIdleForm() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESIdleForm

// @f4 0x140617840  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESResponse_bool {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESResponse_bool_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESResponse_bool();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESResponse_bool() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESResponse_bool_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESResponse_bool

// @f4 0x140617950  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESResponse_uint {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESResponse_uint(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESResponse_uint

// @f4 0x1406179a0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSCameraPath {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSCameraPath(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSCameraPath

// @f4 0x1406179f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSSoundDescriptorForm {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSSoundDescriptorForm(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSoundDescriptorForm

// @f4 0x140617a40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESIdleForm {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESIdleForm(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESIdleForm

// @f4 0x140617a90  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESResponse_bool {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESResponse_bool(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESResponse_bool

// @f4 0x140617ae0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESResponse_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESResponse_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESResponse_BSTScatterTableDefaultKVStorage

// @f4 0x140617b00  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSCameraPath {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSCameraPath(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSCameraPath

// @f4 0x140617b20  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSSoundDescriptorForm {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSSoundDescriptorForm(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSoundDescriptorForm

// @f4 0x140617b40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESIdleForm {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESIdleForm(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESIdleForm

// @f4 0x140617b60  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESResponse_bool {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESResponse_bool(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESResponse_bool

// @f4 0x140617b80  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESResponse_uint(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(a_map, a_map->entries, hash, a_key, &result);
}

// @f4 0x140617bd0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSCameraPath {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSCameraPath(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSCameraPath(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSCameraPath

// @f4 0x140617c20  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundDescriptorForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSSoundDescriptorForm(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundDescriptorForm(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundDescriptorForm

// @f4 0x140617c70  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESIdleForm {

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(ScatterTable* table, void* entries, uint32_t hash, void* const* key, uint8_t* value);

// src: unknown name (hashes the key, then looks it up in the table's entries)
bool BSTScatterTableBase_RemoveImpl_TESIdleForm(ScatterTable* table, void* const& aKey) {
    uint8_t value;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESIdleForm(table, table->entries, hash, &aKey, &value);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESIdleForm

// @f4 0x140617cc0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESResponse_bool {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESResponse_bool(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_bool(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESResponse_bool

// @f4 0x140617d60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_TESResponse_ptr_unsigned_int_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_TESResponse_ptr_unsigned_int_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BSTScatterTableHeapAllocator

// @f4 0x140617eb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSCameraPath(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCameraPath(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator

// @f4 0x140618000  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESResponse_BGSSoundDescriptorForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x140618150  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESIdleForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESIdleForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator

// @f4 0x1406182a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESResponse_bool_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESResponse_bool(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESResponse_bool_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESResponse_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESResponse_bool_BSTScatterTableHeapAllocator

// @f4 0x1406183f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESResponse_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESResponse_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_uint_BSTScatterTableHeapAllocator

// @f4 0x140618480  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSCameraPath(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_BGSCameraPath_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSCameraPath(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSCameraPath_BSTScatterTableHeapAllocator

// @f4 0x140618510  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESResponse_BGSSoundDescriptorForm(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1406185a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESIdleForm(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESResponse_TESIdleForm_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESIdleForm(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_TESIdleForm_BSTScatterTableHeapAllocator

// @f4 0x140618630  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableHeapAllocator {
// Insert position hint filled by the table's insert routine.
struct InsertHint
{
};

struct ScatterEntry;

// Scatter table keyed by a pointer, holding one byte per key.
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    void* unk18;
    ScatterEntry* pTable;

    bool BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor(ScatterEntry* table, uint32_t hash, void* const& key, const uint8_t& value, InsertHint& hint);
    void BSTScatterTableBase_Rehash_TESResponse_bool();
    void BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableHeapAllocator(void* const& key, const uint8_t& value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

// Inserts the key/value pair, growing the table until the insert succeeds.
void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableHeapAllocator(void* const& aKey, const uint8_t& aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, aKey, 0);
    uint32_t hash = crc;
    InsertHint functor;
    while (!BSTScatterTableKernel_SetAt_TESResponse_bool_NoOpPreviousValueFunctor(pTable, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_TESResponse_bool();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESResponse_bool_BSTScatterTableHeapAllocator

// @f4 0x1406186d0  shared/tesforms/character/BGSKeyword.h:228
namespace ns_BGSTypedKeywordValue_15_SetKeyword {
struct BGSTypedKeywordValue_15;

struct BGSTypedKeywordValue_15
{
	unsigned short KeywordIndex;
};

unsigned short BGSKeyword_GetIndexForTypedKeyword(unsigned __int64, unsigned int);

void BGSTypedKeywordValue_15_SetKeyword(BGSTypedKeywordValue_15* apThis, unsigned __int64 apKeyword)
{
	unsigned short indexForTypedKeyword = BGSKeyword_GetIndexForTypedKeyword(apKeyword, BGSKeyword::AnimFaceArchetype);
	unsigned __int64 v0 = indexForTypedKeyword;
	apThis->KeywordIndex = (unsigned short)v0;
}
}   // namespace ns_BGSTypedKeywordValue_15_SetKeyword

// @f4 0x1429d7f30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse

// @f4 0x1429d7f60  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse

// @f4 0x1429d7f70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse

// @f4 0x1429d7f80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse

// @f4 0x1429d7f90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse

// @f4 0x1429d7fa0  shared/tesforms/character/TESResponse.cpp:57
namespace ns_init_TESResponse_iStandardEmotionValue {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESResponse_iStandardEmotionValue[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESResponse_iStandardEmotionValue();
int atexit_atonexit(void (*callback)());

// src: string iStandardEmotionValue; registers the game setting and its exit handler.
int RegisterIStandardEmotionValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(TESResponse_iStandardEmotionValue);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESResponse_iStandardEmotionValue);
}
}   // namespace ns_init_TESResponse_iStandardEmotionValue

// @f4 0x1429d8000  shared/tesforms/character/TESResponse.cpp:56
namespace ns_init_TESResponse_sFileTypeFUZ {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESResponse_sFileTypeFUZ;   // INISetting "sFileTypeFUZ:Voice"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESResponse_sFileTypeFUZ();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeFUZ:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeFUZ:Voice" (the key of the setting at TESResponse_sFileTypeFUZ)
void InitINISetting_sFileTypeFUZ_Voice()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESResponse_sFileTypeFUZ);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESResponse_sFileTypeFUZ);
}
}   // namespace ns_init_TESResponse_sFileTypeFUZ

// @f4 0x1429d8060  shared/tesforms/character/TESResponse.cpp:52
namespace ns_init_TESResponse_sFileTypeGame {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESResponse_sFileTypeGame;   // INISetting "sFileTypeGame:Voice"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESResponse_sFileTypeGame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeGame:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeGame:Voice" (the key of the setting at TESResponse_sFileTypeGame)
void InitINISetting_sFileTypeGame_Voice()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESResponse_sFileTypeGame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESResponse_sFileTypeGame);
}
}   // namespace ns_init_TESResponse_sFileTypeGame

// @f4 0x1429d80c0  shared/tesforms/character/TESResponse.cpp:55
namespace ns_init_TESResponse_sFileTypeLTF {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESResponse_sFileTypeLTF;   // INISetting "sFileTypeLTF:Voice"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESResponse_sFileTypeLTF();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeLTF:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeLTF:Voice" (the key of the setting at TESResponse_sFileTypeLTF)
void InitINISetting_sFileTypeLTF_Voice()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESResponse_sFileTypeLTF);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESResponse_sFileTypeLTF);
}
}   // namespace ns_init_TESResponse_sFileTypeLTF

// @f4 0x1429d8120  shared/tesforms/character/TESResponse.cpp:54
namespace ns_init_TESResponse_sFileTypeLip {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESResponse_sFileTypeLip;   // INISetting "sFileTypeLip:Voice"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESResponse_sFileTypeLip();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeLip:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeLip:Voice" (the key of the setting at TESResponse_sFileTypeLip)
void InitINISetting_sFileTypeLip_Voice()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESResponse_sFileTypeLip);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESResponse_sFileTypeLip);
}
}   // namespace ns_init_TESResponse_sFileTypeLip

// @f4 0x1429d8180  shared/tesforms/character/TESResponse.cpp:53
namespace ns_init_TESResponse_sFileTypeSource {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESResponse_sFileTypeSource;   // INISetting "sFileTypeSource:Voice"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESResponse_sFileTypeSource();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeSource:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeSource:Voice" (the key of the setting at TESResponse_sFileTypeSource)
void InitINISetting_sFileTypeSource_Voice()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESResponse_sFileTypeSource);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESResponse_sFileTypeSource);
}
}   // namespace ns_init_TESResponse_sFileTypeSource

// @f4 0x1429d81e0  shared/tesforms/character/TESResponse.cpp:69
namespace ns_init_AllCamLocMap {
extern uint8_t atexit_AllCamLocMap;
void* atexit_atonexit(void*);

void* init_AllCamLocMap(void) {
    return atexit_atonexit(&atexit_AllCamLocMap);
}
}   // namespace ns_init_AllCamLocMap

// @f4 0x1429d81f0  shared/tesforms/character/TESResponse.cpp:67
namespace ns_init_AllCamTargetMap {
extern uint8_t atexit_AllCamTargetMap;
void* atexit_atonexit(void*);

void* init_AllCamTargetMap(void) {
    return atexit_atonexit(&atexit_AllCamTargetMap);
}
}   // namespace ns_init_AllCamTargetMap

// @f4 0x1429d8200  shared/tesforms/character/TESResponse.cpp:61
namespace ns_init_AllCameraPathMap {
extern uint8_t atexit_AllCameraPathMap;
void* atexit_atonexit(void*);

void* init_AllCameraPathMap(void) {
    return atexit_atonexit(&atexit_AllCameraPathMap);
}
}   // namespace ns_init_AllCameraPathMap

// @f4 0x1429d8210  shared/tesforms/character/TESResponse.cpp:74
namespace ns_init_AllListenIdleMap {
extern uint8_t atexit_AllListenIdleMap;
void* atexit_atonexit(void*);

void* init_AllListenIdleMap(void) {
    return atexit_atonexit(&atexit_AllListenIdleMap);
}
}   // namespace ns_init_AllListenIdleMap

// @f4 0x1429d8220  shared/tesforms/character/TESResponse.cpp:72
namespace ns_init_AllSpeakIdleMap {
extern uint8_t atexit_AllSpeakIdleMap;
void* atexit_atonexit(void*);

void* init_AllSpeakIdleMap(void) {
    return atexit_atonexit(&atexit_AllSpeakIdleMap);
}
}   // namespace ns_init_AllSpeakIdleMap

// @f4 0x1429d8230  shared/tesforms/character/TESResponse.cpp:64
namespace ns_init_AllStopOnSceneEndMap {
extern uint8_t atexit_AllStopOnSceneEndMap;
void* atexit_atonexit(void*);

void* init_AllStopOnSceneEndMap(void) {
    return atexit_atonexit(&atexit_AllStopOnSceneEndMap);
}
}   // namespace ns_init_AllStopOnSceneEndMap

// @f4 0x1429d8240  shared/tesforms/character/TESResponse.cpp:77
namespace ns_init_AllVoiceSoundMap {
extern uint8_t atexit_AllVoiceSoundMap;
void* atexit_atonexit(void*);

void* init_AllVoiceSoundMap(void) {
    return atexit_atonexit(&atexit_AllVoiceSoundMap);
}
}   // namespace ns_init_AllVoiceSoundMap

// @f4 0x1429d8250  shared/tesforms/character/TESResponse.cpp:70
namespace ns_init_CamLocMapLock {
extern uint8_t CamLocMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_CamLocMapLock(void) {
    return BSReadWriteLock_ctor(&CamLocMapLock);
}
}   // namespace ns_init_CamLocMapLock

// @f4 0x1429d8260  shared/tesforms/character/TESResponse.cpp:68
namespace ns_init_CamTargetMapLock {
extern uint8_t CamTargetMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_CamTargetMapLock(void) {
    return BSReadWriteLock_ctor(&CamTargetMapLock);
}
}   // namespace ns_init_CamTargetMapLock

// @f4 0x1429d8270  shared/tesforms/character/TESResponse.cpp:62
extern uint8_t CameraPathMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_CameraPathMapLock(void) {
    return BSReadWriteLock_ctor(&CameraPathMapLock);
}

// @f4 0x1429d8280  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESResponse {
extern float DEG_1_TESResponse;
extern float DEG_15_TESResponse;

void init_DEG_15_TESResponse()
{
	DEG_15_TESResponse = 15.0f * DEG_1_TESResponse;
}
}   // namespace ns_init_DEG_15_TESResponse

// @f4 0x1429d82a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESResponse {
extern float DEG_TO_RAD_TESResponse;
extern float DEG_1_TESResponse;

void init_DEG_1_TESResponse()
{
    DEG_1_TESResponse = DEG_TO_RAD_TESResponse;
}
}   // namespace ns_init_DEG_1_TESResponse

// @f4 0x1429d82c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESResponse[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESResponse()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESResponse, 0);
}

// @f4 0x1429d82d0  shared/tesforms/character/TESResponse.cpp:75
namespace ns_init_ListenIdleMapLock {
extern uint8_t ListenIdleMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_ListenIdleMapLock(void) {
    return BSReadWriteLock_ctor(&ListenIdleMapLock);
}
}   // namespace ns_init_ListenIdleMapLock

// @f4 0x1429d82e0  shared/tesforms/character/TESResponse.cpp:73
namespace ns_init_SpeakIdleMapLock {
extern uint8_t SpeakIdleMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_SpeakIdleMapLock(void) {
    return BSReadWriteLock_ctor(&SpeakIdleMapLock);
}
}   // namespace ns_init_SpeakIdleMapLock

// @f4 0x1429d82f0  shared/tesforms/character/TESResponse.cpp:65
namespace ns_init_StopOnSceneEndMapLock {
extern uint8_t StopOnSceneEndMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_StopOnSceneEndMapLock(void) {
    return BSReadWriteLock_ctor(&StopOnSceneEndMapLock);
}
}   // namespace ns_init_StopOnSceneEndMapLock

// @f4 0x1429d8300  shared/tesforms/character/TESResponse.cpp:78
namespace ns_init_VoiceSoundMapLock {
extern uint8_t VoiceSoundMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_VoiceSoundMapLock(void) {
    return BSReadWriteLock_ctor(&VoiceSoundMapLock);
}
}   // namespace ns_init_VoiceSoundMapLock

// @f4 0x1429d8310  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESResponse {
extern float fHk2BSScaleSC_TESResponse;
extern float fBS2HkScaleSC_TESResponse;

float init_bhkConvert_fBS2HkScaleSC_TESResponse()
{
    fBS2HkScaleSC_TESResponse = 1.0f / fHk2BSScaleSC_TESResponse;
    return 1.0f / fHk2BSScaleSC_TESResponse;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESResponse

// @f4 0x1429d8330  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESResponse {
extern float DEG_15_TESResponse;
extern float fMaxAngleToConsiderForwardC_TESResponse;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESResponse()
{
    fMaxAngleToConsiderForwardC_TESResponse = DEG_15_TESResponse;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESResponse

// @f4 0x1429d8350  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESResponse {
extern float DEG_1_TESResponse;
extern float fSmallAngleS_TESResponse;

void init_Movement_Constants_fSmallAngleS_TESResponse()
{
    fSmallAngleS_TESResponse = DEG_1_TESResponse;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESResponse

// @f4 0x1429d8370  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESResponse {
extern float DEG_1_TESResponse;
extern float fSmallAngleSpeedS_TESResponse;

void init_Movement_Constants_fSmallAngleSpeedS_TESResponse()
{
    fSmallAngleSpeedS_TESResponse = DEG_1_TESResponse;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESResponse

// @f4 0x1429d8390  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESResponse {
extern float fBS2HkScaleSC_TESResponse;
extern float vBS2HkScaleSC_TESResponse;
extern float vBS2HkScaleSC_m128_f32_1_TESResponse;
extern float vBS2HkScaleSC_m128_f32_2_TESResponse;

void init_bhkConvert_vBS2HkScaleSC_TESResponse()
{
	vBS2HkScaleSC_TESResponse = fBS2HkScaleSC_TESResponse;
	vBS2HkScaleSC_m128_f32_1_TESResponse = fBS2HkScaleSC_TESResponse;
	vBS2HkScaleSC_m128_f32_2_TESResponse = fBS2HkScaleSC_TESResponse;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESResponse

// @f4 0x1429d83c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESResponse {
extern float fHk2BSScaleSC_TESResponse;
extern float vHk2BSScaleSC_TESResponse;
extern float vHk2BSScaleSC_m128_f32_1_TESResponse;
extern float vHk2BSScaleSC_m128_f32_2_TESResponse;

void init_bhkConvert_vHk2BSScaleSC_TESResponse()
{
	vHk2BSScaleSC_TESResponse = fHk2BSScaleSC_TESResponse;
	vHk2BSScaleSC_m128_f32_1_TESResponse = fHk2BSScaleSC_TESResponse;
	vHk2BSScaleSC_m128_f32_2_TESResponse = fHk2BSScaleSC_TESResponse;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESResponse

// @f4 0x142b6f6e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6f740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse

// @f4 0x142b6f750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse

// @f4 0x142b6f760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse

// @f4 0x142b6f770
namespace ns_atexit_TESResponse_iStandardEmotionValue {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iStandardEmotionValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESResponse_iStandardEmotionValue;

void SettingDestructor_iStandardEmotionValue()
{
    TESResponse_iStandardEmotionValue = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESResponse_iStandardEmotionValue);

    Setting_dtor(&TESResponse_iStandardEmotionValue);
}
}   // namespace ns_atexit_TESResponse_iStandardEmotionValue

// @f4 0x142b6f7b0
namespace ns_atexit_TESResponse_sFileTypeFUZ {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "sFileTypeFUZ:Voice".
extern SettingT<INISettingCollection> TESResponse_sFileTypeFUZ;

// Exit-time destructor of the INI setting "sFileTypeFUZ:Voice".  src: STRING "sFileTypeFUZ:Voice" (the setting's key)
void DestroyINISetting_sFileTypeFUZ_Voice()
{
    TESResponse_sFileTypeFUZ.~SettingT();
}
}   // namespace ns_atexit_TESResponse_sFileTypeFUZ

// @f4 0x142b6f7f0
namespace ns_atexit_TESResponse_sFileTypeGame {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "sFileTypeGame:Voice".
extern SettingT<INISettingCollection> TESResponse_sFileTypeGame;

// Exit-time destructor of the INI setting "sFileTypeGame:Voice".  src: STRING "sFileTypeGame:Voice" (the setting's key)
void DestroyINISetting_sFileTypeGame_Voice()
{
    TESResponse_sFileTypeGame.~SettingT();
}
}   // namespace ns_atexit_TESResponse_sFileTypeGame

// @f4 0x142b6f830
namespace ns_atexit_TESResponse_sFileTypeLTF {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "sFileTypeLTF:Voice".
extern SettingT<INISettingCollection> TESResponse_sFileTypeLTF;

// Exit-time destructor of the INI setting "sFileTypeLTF:Voice".  src: STRING "sFileTypeLTF:Voice" (the setting's key)
void DestroyINISetting_sFileTypeLTF_Voice()
{
    TESResponse_sFileTypeLTF.~SettingT();
}
}   // namespace ns_atexit_TESResponse_sFileTypeLTF

// @f4 0x142b6f870
namespace ns_atexit_TESResponse_sFileTypeLip {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "sFileTypeLip:Voice".
extern SettingT<INISettingCollection> TESResponse_sFileTypeLip;

// Exit-time destructor of the INI setting "sFileTypeLip:Voice".  src: STRING "sFileTypeLip:Voice" (the setting's key)
void DestroyINISetting_sFileTypeLip_Voice()
{
    TESResponse_sFileTypeLip.~SettingT();
}
}   // namespace ns_atexit_TESResponse_sFileTypeLip

// @f4 0x142b6f8b0
namespace ns_atexit_TESResponse_sFileTypeSource {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "sFileTypeSource:Voice".
extern SettingT<INISettingCollection> TESResponse_sFileTypeSource;

// Exit-time destructor of the INI setting "sFileTypeSource:Voice".  src: STRING "sFileTypeSource:Voice" (the setting's key)
void DestroyINISetting_sFileTypeSource_Voice()
{
    TESResponse_sFileTypeSource.~SettingT();
}
}   // namespace ns_atexit_TESResponse_sFileTypeSource

// @f4 0x142b6f8f0
namespace ns_atexit_AllCamLocMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllCamLocMap'

extern char AllCamLocMap_at_8;
void BSTScatterTableBase_dtor_TESResponse_uint(void *object);

void atexit_AllCamLocMap() { BSTScatterTableBase_dtor_TESResponse_uint(&AllCamLocMap_at_8); }
}   // namespace ns_atexit_AllCamLocMap

// @f4 0x142b6f900
namespace ns_atexit_AllCamTargetMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllCamTargetMap'

extern char AllCamTargetMap_at_8;
void BSTScatterTableBase_dtor_TESResponse_uint(void *object);

void atexit_AllCamTargetMap() { BSTScatterTableBase_dtor_TESResponse_uint(&AllCamTargetMap_at_8); }
}   // namespace ns_atexit_AllCamTargetMap

// @f4 0x142b6f910
namespace ns_atexit_AllCameraPathMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllCameraPathMap'

extern char AllCameraPathMap_at_8;
void BSTScatterTableBase_dtor_BGSCameraPath(void *object);

void atexit_AllCameraPathMap() { BSTScatterTableBase_dtor_BGSCameraPath(&AllCameraPathMap_at_8); }
}   // namespace ns_atexit_AllCameraPathMap

// @f4 0x142b6f920
namespace ns_atexit_AllListenIdleMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllListenIdleMap'

extern char AllListenIdleMap_at_8;
void BSTScatterTableBase_dtor_TESIdleForm(void *object);

void atexit_AllListenIdleMap() { BSTScatterTableBase_dtor_TESIdleForm(&AllListenIdleMap_at_8); }
}   // namespace ns_atexit_AllListenIdleMap

// @f4 0x142b6f930
namespace ns_atexit_AllSpeakIdleMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllSpeakIdleMap'

extern char AllSpeakIdleMap_at_8;
void BSTScatterTableBase_dtor_TESIdleForm(void *object);

void atexit_AllSpeakIdleMap() { BSTScatterTableBase_dtor_TESIdleForm(&AllSpeakIdleMap_at_8); }
}   // namespace ns_atexit_AllSpeakIdleMap

// @f4 0x142b6f940
namespace ns_atexit_AllStopOnSceneEndMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllStopOnSceneEndMap'

extern char AllStopOnSceneEndMap_at_8;
void BSTScatterTableBase_dtor_TESResponse_bool(void *object);

void atexit_AllStopOnSceneEndMap() { BSTScatterTableBase_dtor_TESResponse_bool(&AllStopOnSceneEndMap_at_8); }
}   // namespace ns_atexit_AllStopOnSceneEndMap

// @f4 0x142b6f950
namespace ns_atexit_AllVoiceSoundMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllVoiceSoundMap'

extern char AllVoiceSoundMap_at_8;
void BSTScatterTableBase_dtor_TESResponse_BGSSoundDescriptorForm(void *object);

void atexit_AllVoiceSoundMap() { BSTScatterTableBase_dtor_TESResponse_BGSSoundDescriptorForm(&AllVoiceSoundMap_at_8); }
}   // namespace ns_atexit_AllVoiceSoundMap
