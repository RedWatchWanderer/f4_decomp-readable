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
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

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
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESResponse_lambda_a86b6985_operator_call(void* self, BGSBaseAlias* apAlias)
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
  memcpy_s((void *)(self + 0x10), (size_t)(4), (const void *)(apCopy + 0x10), (size_t)(4));
  BSFixedStringCS_operator_assign((uint64_t)(self), (uint64_t)(apCopy));
  uint64_t value4 = TESResponse_GetSpeakerIdle((uint64_t)(apCopy));
  TESResponse_SetSpeakerIdle((uint64_t)(self), value4);
  value4 = TESResponse_GetListenerIdle((uint64_t)(apCopy));
  TESResponse_SetListenerIdle((uint64_t)(self), value4);
  ((fields::TESResponse *)self)->Data_uiPercent = ((fields::TESResponse *)apCopy)->Data_uiPercent;
  value4 = TESResponse_GetCameraPath((uint64_t)(apCopy));
  TESResponse_SetCameraPath((uint64_t)(self), value4);
  uint32_t value3 = (uint32_t)TESResponse_GetCameraTargetAlias((uint64_t)(apCopy));
  TESResponse_SetCameraTargetAlias((uint64_t)(self), (uint64_t)(value3));
  value3 = (uint32_t)TESResponse_GetCameraLocationAlias((uint64_t)(apCopy));
  TESResponse_SetCameraLocationAlias((uint64_t)(self), (uint64_t)(value3));
  uint8_t stopOnSceneEnd = (uint8_t)TESResponse_GetStopOnSceneEnd((uint64_t)(apCopy));
  TESResponse_SetStopOnSceneEnd((uint64_t)(self), (uint64_t)(stopOnSceneEnd));
  value4 = TESResponse_GetVoiceSound((uint64_t)(apCopy));
  TESResponse_SetVoiceSound((uint64_t)(self), value4);
  value4 = BGSKeyword_GetTypedKeywordByIndex((uint64_t)(0xf), (uint64_t)(((fields::TESResponse *)apCopy)->FaceArchetype_KeywordIndex));
  uint16_t indexForTypedKeyword = (uint16_t)BGSKeyword_GetIndexForTypedKeyword(value4, (uint64_t)(0xf));
  ((fields::TESResponse *)self)->FaceArchetype_KeywordIndex = indexForTypedKeyword;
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
const char* BGSLocalizedStringIL_QString();

const char* TESResponse_GetResponseText(void)
{
    return BGSLocalizedStringIL_QString();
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
    BGSKeyword* GetAnimFaceArchType();
};

BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

BGSKeyword* TESResponse::GetAnimFaceArchType()
{
	return BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AnimFaceArchetype, FaceArchetype);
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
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
    MemoryManager::Instance().Deallocate(p, false);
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

// __RTDynamicCast  // src: PDB 1.10.155
extern void* RTDynamicCast(void* object, int baseOffset, void* fromType, void* toType, int flags);
// TESTopicInfo::GetInfoDisplayText  // src: PDB 1.10.155
extern void TESTopicInfo_GetInfoDisplayText(void* topicInfo, void* outText, bool fullText);
// BSsprintf  // src: PDB 1.10.155
extern int BSsprintf_char_uint64(char* buffer, unsigned __int64 size, const char* format, ...);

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
        MemoryManager::Instance().Deallocate(allocated, false);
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
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, const TESResponse* const&, BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x140614080  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, const TESResponse* const&, BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x140614150  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const TESResponse* const&, BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x140614220  bscore/BSTScatterTable.h:606
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, const TESResponse* const&, BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x1406142f0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, const TESResponse* const&, BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x1406143c0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, const TESResponse* const&, unsigned int&) const;

// @f4 0x140614430  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, const TESResponse* const&, BGSCameraPath*&) const;

// @f4 0x1406144a0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const TESResponse* const&, BGSSoundDescriptorForm*&) const;

// @f4 0x140614510  bscore/BSTScatterTable.h:342
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, const TESResponse* const&, TESIdleForm*&) const;

// @f4 0x140614580  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, const TESResponse* const&, bool&) const;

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
template void BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::KillTable(void (&)(const TESResponse* const&, const unsigned int&), bool);

// @f4 0x1406147f0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::KillTable(void (&)(const TESResponse* const&, BGSCameraPath* const&), bool);

// @f4 0x1406148b0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::KillTable(void (&)(const TESResponse* const&, BGSSoundDescriptorForm* const&), bool);

// @f4 0x140614970  bscore/BSTScatterTable.h:962
class TESIdleForm;
template void BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::KillTable(void (&)(const TESResponse* const&, TESIdleForm* const&), bool);

// @f4 0x140614a30  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::KillTable(void (&)(const TESResponse* const&, const bool&), bool);

// @f4 0x140614af0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, const TESResponse* const&, const unsigned int&, BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140614c60  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, const TESResponse* const&, BGSCameraPath* const&, BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140614dd0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const TESResponse* const&, BGSSoundDescriptorForm* const&, BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140614f40  bscore/BSTScatterTable.h:438
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, const TESResponse* const&, TESIdleForm* const&, BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1406150b0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, const TESResponse* const&, const bool&, BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140615220  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::SetAtImpl(const TESResponse* const&, const unsigned int&, BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1406152b0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::SetAtImpl(const TESResponse* const&, BGSCameraPath* const&, BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140615340  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::SetAtImpl(const TESResponse* const&, BGSSoundDescriptorForm* const&, BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1406153d0  bscore/BSTScatterTable.h:1058
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::SetAtImpl(const TESResponse* const&, TESIdleForm* const&, BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140615460  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::SetAtImpl(const TESResponse* const&, const bool&, BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::NoOpPreviousValueFunctor&);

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
template BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::~BSTScatterTableBase();

// @f4 0x140615d00  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::~BSTScatterTableBase();

// @f4 0x140615dc0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::~BSTScatterTableBase();

// @f4 0x140615e80  bscore/BSTScatterTable.h:1024
class TESIdleForm;
template BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::~BSTScatterTableBase();

// @f4 0x140615f40  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::~BSTScatterTableBase();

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
void* BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_BSTScatterTableDefaultKVStorage

// @f4 0x140616250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCameraPath {
struct BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr { char pad00[0x10]; BSTScatterTableEntry_TESResponse_ptr_BGSCameraPath_ptr* pNext; };   // the members used here

static inline void HeapFree(void* ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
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

static inline void HeapFree(void* ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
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

static inline void HeapFree(void* ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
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
        MemoryManager::Instance().Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESResponse_bool

// @f4 0x140616390  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1406163e0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140616430  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140616480  bscore/BSTScatterTable.h:1665
class TESIdleForm;
template BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1406164d0  bscore/BSTScatterTable.h:1665
class ArrayAllocator;
template BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1406166c0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140616700  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140616740  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140616780  bscore/BSTScatterTable.h:1666
class TESIdleForm;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1406167c0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1406168a0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry* BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, const TESResponse* const&) const;

// @f4 0x140616900  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, const TESResponse* const&) const;

// @f4 0x140616960  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const TESResponse* const&) const;

// @f4 0x1406169c0  bscore/BSTScatterTable.h:301
class TESIdleForm;
template const BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, const TESResponse* const&) const;

// @f4 0x140616a20  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry* BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::GetAt(const BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, const TESResponse* const&) const;

// @f4 0x140616a80  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::GetAtImpl(const TESResponse* const&, unsigned int&) const;

// @f4 0x140616b20  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::GetAtImpl(const TESResponse* const&, BGSCameraPath*&) const;

// @f4 0x140616bc0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::GetAtImpl(const TESResponse* const&, BGSSoundDescriptorForm*&) const;

// @f4 0x140616c60  bscore/BSTScatterTable.h:1133
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::GetAtImpl(const TESResponse* const&, TESIdleForm*&) const;

// @f4 0x140616d00  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::GetAtImpl(const TESResponse* const&, bool&) const;

// @f4 0x140616dc0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry* BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*);

// @f4 0x140616e20  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*);

// @f4 0x140616e80  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x140616ee0  bscore/BSTScatterTable.h:236
class TESIdleForm;
template BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*);

// @f4 0x140616f40  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry* BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*);

// @f4 0x140616fb0  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<TESResponse const*>::Hash(const TESResponse* const&) const;

// @f4 0x140617200  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::NoOpFunctor(const TESResponse* const&, const unsigned int&);

// @f4 0x140617210  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::NoOpFunctor(const TESResponse* const&, BGSCameraPath* const&);

// @f4 0x140617220  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::NoOpFunctor(const TESResponse* const&, BGSSoundDescriptorForm* const&);

// @f4 0x140617230  bscore/BSTScatterTable.h:148
class TESIdleForm;
template void BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::NoOpFunctor(const TESResponse* const&, TESIdleForm* const&);

// @f4 0x140617240  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::NoOpFunctor(const TESResponse* const&, const bool&);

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
template const TESResponse* const& BSTScatterTableDefaultKVStorage<TESResponse const*, unsigned int>::QKey() const;

// @f4 0x140617270  bscore/BSTScatterTable.h:1615
template const TESResponse* const& BSTScatterTableDefaultKVStorage<TESResponse const*, BGSCameraPath*>::QKey() const;

// @f4 0x140617280  bscore/BSTScatterTable.h:1615
template const TESResponse* const& BSTScatterTableDefaultKVStorage<TESResponse const*, BGSSoundDescriptorForm*>::QKey() const;

// @f4 0x140617290  bscore/BSTScatterTable.h:1615
class TESIdleForm;
template const TESResponse* const& BSTScatterTableDefaultKVStorage<TESResponse const*, TESIdleForm*>::QKey() const;

// @f4 0x1406172a0  bscore/BSTScatterTable.h:1615
template const TESResponse* const& BSTScatterTableDefaultKVStorage<TESResponse const*, bool>::QKey() const;

// @f4 0x1406172b0  bscore/BSTScatterTable.h:77
template const TESResponse* const& BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1406172c0  bscore/BSTScatterTable.h:77
template const TESResponse* const& BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1406172d0  bscore/BSTScatterTable.h:77
template const TESResponse* const& BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1406172e0  bscore/BSTScatterTable.h:77
class TESIdleForm;
template const TESResponse* const& BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1406172f0  bscore/BSTScatterTable.h:77
template const TESResponse* const& BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>::QKey() const;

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
template BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry* BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::QTerminatorAddr();

// @f4 0x140617320  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::QTerminatorAddr();

// @f4 0x140617330  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::QTerminatorAddr();

// @f4 0x140617340  bscore/BSTScatterTable.h:163
class TESIdleForm;
template BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry* BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::QTerminatorAddr();

// @f4 0x140617350  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry* BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::QTerminatorAddr();

// @f4 0x140617360  bscore/BSTScatterTable.h:1616
template const unsigned int& BSTScatterTableDefaultKVStorage<TESResponse const*, unsigned int>::QValue() const;

// @f4 0x140617370  bscore/BSTScatterTable.h:1616
template BGSCameraPath* const& BSTScatterTableDefaultKVStorage<TESResponse const*, BGSCameraPath*>::QValue() const;

// @f4 0x140617380  bscore/BSTScatterTable.h:1616
template BGSSoundDescriptorForm* const& BSTScatterTableDefaultKVStorage<TESResponse const*, BGSSoundDescriptorForm*>::QValue() const;

// @f4 0x140617390  bscore/BSTScatterTable.h:1616
class TESIdleForm;
template TESIdleForm* const& BSTScatterTableDefaultKVStorage<TESResponse const*, TESIdleForm*>::QValue() const;

// @f4 0x1406173a0  bscore/BSTScatterTable.h:1616
template const bool& BSTScatterTableDefaultKVStorage<TESResponse const*, bool>::QValue() const;

// @f4 0x1406173b0  bscore/BSTScatterTable.h:78
template const unsigned int& BSTScatterTableEntry<TESResponse const*, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1406173c0  bscore/BSTScatterTable.h:78
template BGSCameraPath* const& BSTScatterTableEntry<TESResponse const*, BGSCameraPath*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1406173d0  bscore/BSTScatterTable.h:78
template BGSSoundDescriptorForm* const& BSTScatterTableEntry<TESResponse const*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1406173e0  bscore/BSTScatterTable.h:78
class TESIdleForm;
template TESIdleForm* const& BSTScatterTableEntry<TESResponse const*, TESIdleForm*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1406173f0  bscore/BSTScatterTable.h:78
template const bool& BSTScatterTableEntry<TESResponse const*, bool, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140617400  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::Rehash();

// @f4 0x140617510  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::Rehash();

// @f4 0x140617620  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::Rehash();

// @f4 0x140617730  bscore/BSTScatterTable.h:916
class TESIdleForm;
template void BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::Rehash();

// @f4 0x140617840  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::Rehash();

// @f4 0x140617950  bscore/bsthashmap.h:238
template bool BSTHashMap<TESResponse const*, unsigned int>::MapBase::Remove(const TESResponse* const&);

// @f4 0x1406179a0  bscore/bsthashmap.h:238
template bool BSTHashMap<TESResponse const*, BGSCameraPath*>::MapBase::Remove(const TESResponse* const&);

// @f4 0x1406179f0  bscore/bsthashmap.h:238
template bool BSTHashMap<TESResponse const*, BGSSoundDescriptorForm*>::MapBase::Remove(const TESResponse* const&);

// @f4 0x140617a40  bscore/bsthashmap.h:238
class TESIdleForm;
template bool BSTHashMap<TESResponse const*, TESIdleForm*>::MapBase::Remove(const TESResponse* const&);

// @f4 0x140617a90  bscore/bsthashmap.h:238
template bool BSTHashMap<TESResponse const*, bool>::MapBase::Remove(const TESResponse* const&);

// @f4 0x140617ae0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::Remove(BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, const TESResponse* const&);

// @f4 0x140617b00  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::Remove(BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, const TESResponse* const&);

// @f4 0x140617b20  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::Remove(BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const TESResponse* const&);

// @f4 0x140617b40  bscore/BSTScatterTable.h:691
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::Remove(BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, const TESResponse* const&);

// @f4 0x140617b60  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::Remove(BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, const TESResponse* const&);

// @f4 0x140617b80  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESResponse_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::RemoveImpl(const TESResponse* const&);

// @f4 0x140617bd0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::RemoveImpl(const TESResponse* const&);

// @f4 0x140617c20  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::RemoveImpl(const TESResponse* const&);

// @f4 0x140617c70  bscore/BSTScatterTable.h:1159
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::RemoveImpl(const TESResponse* const&);

// @f4 0x140617cc0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::RemoveImpl(const TESResponse* const&);

// @f4 0x140617d60  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableEntry*);

// @f4 0x140617eb0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableEntry*);

// @f4 0x140618000  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x140618150  bscore/BSTScatterTable.h:370
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableEntry*);

// @f4 0x1406182a0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableKernel::SetAt(BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESResponse const*, bool>::TableEntry*);

// @f4 0x1406183f0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<TESResponse const*, unsigned int>::TableBase::SetAtImpl(const TESResponse* const&, const unsigned int&);

// @f4 0x140618480  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<TESResponse const*, BGSCameraPath*>::TableBase::SetAtImpl(const TESResponse* const&, BGSCameraPath* const&);

// @f4 0x140618510  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<TESResponse const*, BGSSoundDescriptorForm*>::TableBase::SetAtImpl(const TESResponse* const&, BGSSoundDescriptorForm* const&);

// @f4 0x1406185a0  bscore/BSTScatterTable.h:1077
class TESIdleForm;
template bool BSTDefaultScatterTable<TESResponse const*, TESIdleForm*>::TableBase::SetAtImpl(const TESResponse* const&, TESIdleForm* const&);

// @f4 0x140618630  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<TESResponse const*, bool>::TableBase::SetAtImpl(const TESResponse* const&, const bool&);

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
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESResponse

// @f4 0x1429d7f60  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESResponse

// @f4 0x1429d7f70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESResponse

// @f4 0x1429d7f80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESResponse

// @f4 0x1429d7f90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESResponse);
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
void RegisterIStandardEmotionValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(TESResponse_iStandardEmotionValue);
    etMemContextS = previousCategory;
    atexit_atonexit(atexit_TESResponse_iStandardEmotionValue);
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

void init_AllCamLocMap(void) {
    atexit_atonexit(&atexit_AllCamLocMap);
}
}   // namespace ns_init_AllCamLocMap

// @f4 0x1429d81f0  shared/tesforms/character/TESResponse.cpp:67
namespace ns_init_AllCamTargetMap {
extern uint8_t atexit_AllCamTargetMap;
void* atexit_atonexit(void*);

void init_AllCamTargetMap(void) {
    atexit_atonexit(&atexit_AllCamTargetMap);
}
}   // namespace ns_init_AllCamTargetMap

// @f4 0x1429d8200  shared/tesforms/character/TESResponse.cpp:61
namespace ns_init_AllCameraPathMap {
extern uint8_t atexit_AllCameraPathMap;
void* atexit_atonexit(void*);

void init_AllCameraPathMap(void) {
    atexit_atonexit(&atexit_AllCameraPathMap);
}
}   // namespace ns_init_AllCameraPathMap

// @f4 0x1429d8210  shared/tesforms/character/TESResponse.cpp:74
namespace ns_init_AllListenIdleMap {
extern uint8_t atexit_AllListenIdleMap;
void* atexit_atonexit(void*);

void init_AllListenIdleMap(void) {
    atexit_atonexit(&atexit_AllListenIdleMap);
}
}   // namespace ns_init_AllListenIdleMap

// @f4 0x1429d8220  shared/tesforms/character/TESResponse.cpp:72
namespace ns_init_AllSpeakIdleMap {
extern uint8_t atexit_AllSpeakIdleMap;
void* atexit_atonexit(void*);

void init_AllSpeakIdleMap(void) {
    atexit_atonexit(&atexit_AllSpeakIdleMap);
}
}   // namespace ns_init_AllSpeakIdleMap

// @f4 0x1429d8230  shared/tesforms/character/TESResponse.cpp:64
namespace ns_init_AllStopOnSceneEndMap {
extern uint8_t atexit_AllStopOnSceneEndMap;
void* atexit_atonexit(void*);

void init_AllStopOnSceneEndMap(void) {
    atexit_atonexit(&atexit_AllStopOnSceneEndMap);
}
}   // namespace ns_init_AllStopOnSceneEndMap

// @f4 0x1429d8240  shared/tesforms/character/TESResponse.cpp:77
namespace ns_init_AllVoiceSoundMap {
extern uint8_t atexit_AllVoiceSoundMap;
void* atexit_atonexit(void*);

void init_AllVoiceSoundMap(void) {
    atexit_atonexit(&atexit_AllVoiceSoundMap);
}
}   // namespace ns_init_AllVoiceSoundMap

// @f4 0x1429d8250  shared/tesforms/character/TESResponse.cpp:70
namespace ns_init_CamLocMapLock {
extern uint8_t CamLocMapLock;
void* BSReadWriteLock_ctor(void*);

void init_CamLocMapLock(void) {
    BSReadWriteLock_ctor(&CamLocMapLock);
}
}   // namespace ns_init_CamLocMapLock

// @f4 0x1429d8260  shared/tesforms/character/TESResponse.cpp:68
namespace ns_init_CamTargetMapLock {
extern uint8_t CamTargetMapLock;
void* BSReadWriteLock_ctor(void*);

void init_CamTargetMapLock(void) {
    BSReadWriteLock_ctor(&CamTargetMapLock);
}
}   // namespace ns_init_CamTargetMapLock

// @f4 0x1429d8270  shared/tesforms/character/TESResponse.cpp:62
extern uint8_t CameraPathMapLock;
void* BSReadWriteLock_ctor(void*);

void init_CameraPathMapLock(void) {
    BSReadWriteLock_ctor(&CameraPathMapLock);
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

void init_ListenIdleMapLock(void) {
    BSReadWriteLock_ctor(&ListenIdleMapLock);
}
}   // namespace ns_init_ListenIdleMapLock

// @f4 0x1429d82e0  shared/tesforms/character/TESResponse.cpp:73
namespace ns_init_SpeakIdleMapLock {
extern uint8_t SpeakIdleMapLock;
void* BSReadWriteLock_ctor(void*);

void init_SpeakIdleMapLock(void) {
    BSReadWriteLock_ctor(&SpeakIdleMapLock);
}
}   // namespace ns_init_SpeakIdleMapLock

// @f4 0x1429d82f0  shared/tesforms/character/TESResponse.cpp:65
namespace ns_init_StopOnSceneEndMapLock {
extern uint8_t StopOnSceneEndMapLock;
void* BSReadWriteLock_ctor(void*);

void init_StopOnSceneEndMapLock(void) {
    BSReadWriteLock_ctor(&StopOnSceneEndMapLock);
}
}   // namespace ns_init_StopOnSceneEndMapLock

// @f4 0x1429d8300  shared/tesforms/character/TESResponse.cpp:78
namespace ns_init_VoiceSoundMapLock {
extern uint8_t VoiceSoundMapLock;
void* BSReadWriteLock_ctor(void*);

void init_VoiceSoundMapLock(void) {
    BSReadWriteLock_ctor(&VoiceSoundMapLock);
}
}   // namespace ns_init_VoiceSoundMapLock

// @f4 0x1429d8310  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESResponse {
extern float fHk2BSScaleSC_TESResponse;
extern float fBS2HkScaleSC_TESResponse;

void init_bhkConvert_fBS2HkScaleSC_TESResponse()
{
    fBS2HkScaleSC_TESResponse = 1.0f / fHk2BSScaleSC_TESResponse;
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
