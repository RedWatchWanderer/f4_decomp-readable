// Functions of shared/ai/BGSProcedureDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c81b0
namespace ns_BGSProcedureDialogue_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureDialogue_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3763db3e_ctor

// @f4 0x1406c81d0
namespace ns_BGSProcedureDialogue_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureDialogue_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureDialogue_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3763db3e_operator_call

// @f4 0x1406c8210
namespace ns_BGSProcedureDialogue_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureDialogue_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3917b636_ctor

// @f4 0x1406c8220
namespace ns_BGSProcedureDialogue_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogue_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3917b636_operator_call

// @f4 0x1406c8270
namespace ns_BGSProcedureDialogue_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSProcedureDialogue_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureDialogue_lambda_4b841932_operator_call

// @f4 0x1406c82c0
namespace ns_BGSProcedureDialogue_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureDialogue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogue {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureDialogue::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureDialogue_GetNumParamsExpected

// @f4 0x1406c82d0
namespace ns_BGSProcedureDialogue_Process {
struct BGSProcedureDialogue;

struct ProcedureKey {
    void* key;
};

struct ProcedureSlot {
    ProcedureKey* keyHolder;
    void* value;
};

int Actor_GetProcessLevel(void* key);
int BGSProcedureDialogueExecState_ProcessHigh(void* value, ProcedureSlot* slot);
int BGSProcedureDialogueExecState_ProcessLow(void* value, ProcedureSlot* slot);

int BGSProcedureDialogue_Process(BGSProcedureDialogue* dialogue, ProcedureSlot* slot)
{
    ProcedureKey* keyHolder = slot->keyHolder;
    void* value = slot->value;
    void* key = keyHolder->key;
    int kind = Actor_GetProcessLevel(key);
    int result = kind;
    if (kind >= 0) {
        if (kind > 1) {
            if (kind <= 3) {
                return BGSProcedureDialogueExecState_ProcessLow(value, slot);
            }
        } else {
            result = BGSProcedureDialogueExecState_ProcessHigh(value, slot);
        }
    }
    return result;
}
}   // namespace ns_BGSProcedureDialogue_Process

// @f4 0x1406c8330
namespace ns_BGSProcedureDialogue_InitSDM {
class BGSProcedureDialogue; // src: RTTI
class IProcedure;           // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDialogue, IProcedure>     ProcedureDialogueCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
extern "C" uint64_t      autoRegBGSProcedureDialogue;
extern "C" uint32_t      S14_BGSProcedureDialogue;
extern "C" void          atexit_BGSProcedureDialogue_InitSDM_autoRegBGSProcedureDialogue();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureDialogueFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes.Assign( "Dialogue" );

    if ( ( S14_BGSProcedureDialogue & 1 ) == 0 )
    {
        S14_BGSProcedureDialogue |= 1;
        void* self = new ( &autoRegBGSProcedureDialogue )
            AutoRegisterFactory<ProcedureDialogueCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureDialogue ) AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureDialogue_InitSDM_autoRegBGSProcedureDialogue );
    }
}
}   // namespace ns_BGSProcedureDialogue_InitSDM

// @f4 0x1406c8460
namespace ns_BGSProcedureDialogueExecState_dtor {
struct Member14
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14 k14;
};
extern void* BGSProcedureDialogueExecState_vftable[];
void BGSTopicSubtypeUnion_dtor(void* apThis);
extern void* IProcedureTreeExecState_vftable[];

void BGSProcedureDialogueExecState_dtor(Object* apThis)
{
	apThis->pVtable = BGSProcedureDialogueExecState_vftable;
	BGSTopicSubtypeUnion_dtor(&apThis->k14);
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureDialogueExecState_dtor

// @f4 0x1406c84a0
namespace ns_BGSProcedureDialogueExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureDialogueExecState_RecycleChildren

// @f4 0x1406c84b0
namespace ns_BGSProcedureDialogueExecState_Process {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureDialogueExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureDialogueExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureDialogueExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureDialogueExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureDialogueExecState_ProcessHigh(self, arg);
}
}   // namespace ns_BGSProcedureDialogueExecState_Process

// @f4 0x1406c8510
namespace ns_BGSProcedureDialogueExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: RTTI (BGSProcedureDialogueExecState); the layout is reasoned from this function
class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    float fTimer;                           // 08
    ActorHandle hSpeaker;                   // 0c
    ActorHandle hTarget;                    // 10
    BGSTopicSubtypeUnion TopicSelection;    // 14
    bool bStarted;                          // 1c
};

// src: PC_PDB_2019 0x1406c8510
void BGSProcedureDialogueExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(fTimer);
    SaveActor(apSaveGameBuffer, hSpeaker);
    SaveActor(apSaveGameBuffer, hTarget);
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bStarted);
}
}   // namespace ns_BGSProcedureDialogueExecState_SaveGame

// @f4 0x1406c8640
namespace ns_BGSProcedureDialogueExecState_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member1c_Object k1c;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSTopicSubtypeUnion_LoadGame(void*, unsigned __int64);

void BGSProcedureDialogueExecState_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(auiArg1, &apThis->kc);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(auiArg1, &apThis->k10);
	BGSTopicSubtypeUnion_LoadGame(&apThis->k14, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k1c, 1, 1);
}
}   // namespace ns_BGSProcedureDialogueExecState_LoadGame

// @f4 0x1406c86b0
namespace ns_BGSProcedureDialogueExecState_InitLoadGame {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::InitLoadGame()
{
}
}   // namespace ns_BGSProcedureDialogueExecState_InitLoadGame

// @f4 0x1406c86c0
namespace ns_BGSProcedureDialogueExecState_ProcessHigh {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class AIProcess {
public:
  void SetTalkingtoPC(bool);
};
class BGSScene;
class BSFadeNode {
public:
  bool IsFullyVisible() const;
};
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*AsFadeNode)(NiAVObject *);
  } *methods;
  char objectState[0x108 - 8];
  unsigned long long m_uFlags;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  BSFadeNode *GetFadeNode() {
    return TestFlag(14) ? methods->AsFadeNode(this) : 0;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const Actor *);
    void *dialogueMethods[4];
    void (*StopCurrentDialogue)(Actor *, bool);
    void *visualMethods[42];
    NiAVObject *(*Get3D)(const Actor *);
    void *actorMethods[105];
    void (*EndDialogue)(Actor *);
  };
  const Methods *methods() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool IsKnockedOut() const;
  bool GetGhost() const;
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - 0x308];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
  char controlState[2];
  unsigned char : 6;
  unsigned char bSayingHello : 1;
  bool IsImportantConversationRunning();
  bool GetCanForceGreet();
};
class MenuTopicManager {
public:
  char topicState[0x4c];
  bool bMenuOpen;
};
class TESTopicInfo;
class BGSTopicSubtypeUnion {
public:
  unsigned eMode, eGeneralTopicSubtype;
  bool IsForceGreet() const {
    return eMode == 1 && eGeneralTopicSubtype == 0x58;
  }
  TESTopicInfo *GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
};
class TaskQueueInterface {
public:
  void QueueActorGreetPlayer(Actor &, TESTopicInfo *);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCharacter *pPlayer_2;
extern unsigned hPlayer_2;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
    char packageData[0x28 - 8];
    float fDeltaTime;
  } *pData;
  void SetNodeSucceeded();
};
class BGSProcedureDialogueExecState {
public:
  void *methods;
  float fEventWaitTimer;
  ActorHandle hInitiatingActor, hTargetActor;
  BGSTopicSubtypeUnion TopicSelection;
  bool bCompleted;

protected:
  void ProcessHigh(BGSProcessContext &arContext) throw();
};
// src: PC_PDB_2019 0x1406c86c0
void BGSProcedureDialogueExecState::ProcessHigh(
    BGSProcessContext &arContext) throw() {
  Actor *actor = arContext.pData->pActor;
  if (!actor->pCurrentProcess)
    return;
  if (bCompleted) {
    arContext.SetNodeSucceeded();
    return;
  }
  if (hInitiatingActor.iBits != hPlayer_2 &&
      hTargetActor.iBits != hPlayer_2) {
    bool finish = false;
    if (fEventWaitTimer < 0)
      finish = true;
    else {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hInitiatingActor, spactor);
      NiPointer<Actor> sptarget;
      ActorHandles::GetSmartPointer(hTargetActor, sptarget);
      if (!spactor || !sptarget)
        finish = true;
      else if (!actor->methods()->GetCurrentScene(actor))
        fEventWaitTimer -= arContext.pData->fDeltaTime;
    }
    if (finish) {
      bCompleted = true;
      actor->methods()->EndDialogue(actor);
      arContext.SetNodeSucceeded();
    }
  } else {
    bool bdispositionFailure = false;
    actor->pCurrentProcess->SetTalkingtoPC(true);
    TESTopicInfo *info = 0;
    if (!TopicSelection.IsForceGreet())
      info = TopicSelection.GetTopicInfo(actor, pPlayer_2,
                                         bdispositionFailure);
    actor->pCurrentProcess->SetTalkingtoPC(false);
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && !pPlayer_2->bSayingHello &&
        !pPlayer_2->IsImportantConversationRunning() &&
        !pPlayer_2->bGreetingPlayer) {
      actor->methods()->EndDialogue(actor);
      BSFadeNode *fade = actor->methods()->Get3D(actor)
                             ? actor->methods()->Get3D(actor)->GetFadeNode()
                             : 0;
      if ((!actor->IsKnockedOut() && pPlayer_2->GetCanForceGreet() &&
           fade && fade->IsFullyVisible()) ||
          actor->GetGhost()) {
        bCompleted = true;
        arContext.SetNodeSucceeded();
        actor->methods()->StopCurrentDialogue(actor, false);
        TaskQueueInterface_pInstance->QueueActorGreetPlayer(*actor, info);
      }
    }
  }
}
}   // namespace ns_BGSProcedureDialogueExecState_ProcessHigh

// @f4 0x1406c8a60
namespace ns_BGSProcedureDialogue_lambda_9b5fd980_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureDialogue_lambda_9b5fd980_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureDialogue_lambda_9b5fd980_operator_call

// @f4 0x1406c8a90
namespace ns_BGSProcedureDialogue_lambda_c55c6dc3_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureDialogue_lambda_c55c6dc3_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureDialogue_lambda_c55c6dc3_operator_call

// @f4 0x1406c8ab0
namespace ns_UnitTestBGSProcedureDialogue {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureDialogue

// @f4 0x1406c8b70
namespace ns_BGSProcedureDialogue_lambda_98851a3b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogue_lambda_98851a3b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureDialogue_lambda_98851a3b_operator_call

// @f4 0x1406c8bf0
namespace ns_BGSProcedureDialogue_lambda_311b9663_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogue_lambda_311b9663_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureDialogue_lambda_311b9663_operator_call

// @f4 0x1406c8ca0
namespace ns_BGSProcedureDialogue_lambda_16eafc96_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureDialogue_lambda_16eafc96_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureDialogue_lambda_16eafc96_operator_call

// @f4 0x1406c8cc0
namespace ns_BGSProcedureDialogue_lambda_16eafc96_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureDialogue_lambda_16eafc96_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureDialogue_lambda_16eafc96_helper_func_cdecl

// @f4 0x1406c8d10
namespace ns_BGSProcedureDialogue_lambda_3a834034_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSProcedureDialogue_lambda_3a834034_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3a834034_operator_call

// @f4 0x1406c8d60
namespace ns_BGSProcedureDialogue_lambda_3a834034_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureDialogue_lambda_3a834034_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureDialogue_lambda_3a834034_helper_func_cdecl

// @f4 0x1406c8de0
namespace ns_BGSProcedureDialogue_lambda_af0710db_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSProcedureDialogue_lambda_af0710db_operator_call

// @f4 0x1406c8e20
namespace ns_BGSProcedureDialogue_lambda_66ede129_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureDialogue_lambda_66ede129_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureDialogue_lambda_66ede129_operator_call

// @f4 0x1406c8e60
namespace ns_BGSProcedureDialogue_lambda_4cebe8e3_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureDialogue_lambda_4cebe8e3_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureDialogue_lambda_4cebe8e3_operator_call

// @f4 0x1406c8e90
namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogue {
// Constructor of the auto-registering creator for the dialogue AI procedure: registers the creator with the procedure
// factory manager under its name.  src: RTTI (class and vtable names)

class IProcedure;            // src: RTTI
class BGSProcedureDialogue;  // src: RTTI
class BSFixedString;         // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();  // the singleton

	uint64_t unk00;       // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 0x100> ProcedureFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<IProcedure>  // src: RTTI
{
public:
	AutoRegisterFactory(const BSFixedString& a_name)
	{
		IBSTCreator<IProcedure>* creator = this;
		Manager::BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(a_name, creator);
	}

	virtual IProcedure* Create();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const BSFixedString& a_name);

	virtual IProcedure* Create();
};

template <>
AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>::AutoRegisterCreator(const BSFixedString& a_name) :
	AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, ProcedureFactoryManager>(a_name)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogue

// @f4 0x1406c8ee0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogue {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureDialogue;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureDialogue(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureDialogue;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogue

// @f4 0x1406c8f40
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList {
    ParamList() { flag = false; }

    ParamArray array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_ctor

// @f4 0x1406c8fa0
namespace ns_BGSProcedureDialogue_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureDialogue)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureDialogue : public BGSProcedureBase
{
public:
    BGSProcedureDialogue();
};

BGSProcedureDialogue::BGSProcedureDialogue()
{
}
}   // namespace ns_BGSProcedureDialogue_ctor

// @f4 0x1406c9050
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogue {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogue

// @f4 0x1406c90a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogue {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogue(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogue

// @f4 0x1406c90f0
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTopic {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTopic(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTopic

// @f4 0x1406c9140
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueParamTypes

// @f4 0x1406c91a0
namespace ns_BSTDerivedCreator_BGSProcedureDialogue_IProcedure_scalar_deleting_dtor {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureDialogue, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureDialogue_IProcedure_scalar_deleting_dtor

// @f4 0x1406c91f0
namespace ns_BGSProcedureDialogue_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BGSProcedureDialogue_vftable[];

struct DialogueProcedure
{
    const void* const* dispatch;
};

void BGSProcedureBase_dtor(DialogueProcedure* procedure);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

DialogueProcedure* BGSProcedureDialogue_scalar_deleting_dtor(DialogueProcedure* procedure, unsigned int flags)
{
    procedure->dispatch = BGSProcedureDialogue_vftable;
    BGSProcedureBase_dtor(procedure);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, procedure, false);
    }
    return procedure;
}
}   // namespace ns_BGSProcedureDialogue_scalar_deleting_dtor

// @f4 0x1406c92f0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureDialogue_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureDialogue_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureDialogue_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c9310
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTopic {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTopic()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTopic

// @f4 0x1406c9320
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDialogueParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureDialogueParamTypes(const void*, uint32_t index)
{
    return kProcedureDialogueParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDialogueParamTypes

// @f4 0x1406c9340
namespace ns_PlayerCharacter_GetPlayerGreetFlag {
struct Flags
{
	char pad00[0xdfd];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool PlayerCharacter_GetPlayerGreetFlag(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_GetPlayerGreetFlag

// @f4 0x1406c9350
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTopic {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTopic()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTopic

// @f4 0x1406c9360
namespace ns_BSFadeNode_IsFullyVisible {
// src: PC_PDB_2019 0x1406c9360
// BSFadeNode::IsFullyVisible
// Original source file: Shared/AI/BGSProcedureDialogue.cpp
//
// A fade node is fully visible when it carries the always-visible flag, when the engine-wide fade
// system is switched off (the global in BSFadeNode_bFadeEnabled), or when it has faded all the way in, that is
// when its current fade has reached the threshold in real_3f800000.

extern "C" uint8_t BSFadeNode_bFadeEnabled;    // fade system enabled
extern "C" float real_3f800000;      // fade level counted as fully visible

// The fade node's own state, on top of the NiNode it extends: the object flags at 0x108 and the
// per-frame fade bookkeeping from 0x1A0.
class BSFadeNode
{
public:
	uint8_t pad000[0x108];
	unsigned long long uiFlags;      // 0x108
	uint8_t pad110[0x1A0 - 0x110];
	float fCurrentFade;              // 0x1A0

	bool IsFullyVisible() const;
};

bool BSFadeNode::IsFullyVisible() const
{
	unsigned long long u = uiFlags >> 15;
	if (((unsigned char)u) & 1)
		return true;
	if (BSFadeNode_bFadeEnabled) {
		if (real_3f800000 > fCurrentFade)
			return false;
	}
	return true;
}
}   // namespace ns_BSFadeNode_IsFullyVisible

// @f4 0x1406c9390
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDialogueParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureDialogueParamTypes(const void*, uint32_t index)
{
    return kProcedureDialogueParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDialogueParamTypes

// @f4 0x1406c93b0
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureDialogueParamTypes {
extern "C" {
    extern void* kProcedureDialogueParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureDialogueParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureDialogueParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureDialogueParamTypes

// @f4 0x1406c93d0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureDialogueParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry {
    Inner* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureDialogueParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueParamTypes(uint32_t a_index)
{
    kProcedureDialogueParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueParamTypes

// @f4 0x1406c93f0
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTopic {
extern "C" void atexit_atonexit(void* self);
extern "C" void* BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable;
extern "C" uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
extern "C" void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
extern "C" void* atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;

extern "C" void* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTopic()
{
    uint32_t flags = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
    if ((flags & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic = flags | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic = &BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTopic

// @f4 0x1406c9440
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_QType

// @f4 0x1406c9450
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureDialogueParamTypes_QTypeS

// @f4 0x142a586b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue

// @f4 0x142a586e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogue {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogue(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogue

// @f4 0x142a586f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue

// @f4 0x142a58700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue

// @f4 0x142a58710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue

// @f4 0x142a58720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue

// @f4 0x142a58730
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue

// @f4 0x142a58750
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue

// @f4 0x142a58770
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue

// @f4 0x142a58790
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue

// @f4 0x142a587b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue

// @f4 0x142a587d0
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142a587f0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue

// @f4 0x142a58810
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142a58830
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue

// @f4 0x142a58850
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue

// @f4 0x142a58870
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue

// @f4 0x142a58890
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142a588b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue

// @f4 0x142a588d0
namespace ns_init_DEG_15_BGSProcedureDialogue {
extern float DEG_1_BGSProcedureDialogue;
extern float real_41700000;
extern float DEG_15_BGSProcedureDialogue;

void init_DEG_15_BGSProcedureDialogue()
{
	DEG_15_BGSProcedureDialogue = real_41700000 * DEG_1_BGSProcedureDialogue;
}
}   // namespace ns_init_DEG_15_BGSProcedureDialogue

// @f4 0x142a588f0
namespace ns_init_DEG_1_BGSProcedureDialogue {
extern float DEG_TO_RAD_BGSProcedureDialogue;
extern float DEG_1_BGSProcedureDialogue;

void init_DEG_1_BGSProcedureDialogue()
{
    DEG_1_BGSProcedureDialogue = DEG_TO_RAD_BGSProcedureDialogue;
}
}   // namespace ns_init_DEG_1_BGSProcedureDialogue

// @f4 0x142a58910
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogue {
extern unsigned char EmptyIdentifierSC_BGSProcedureDialogue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureDialogue, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogue

// @f4 0x142a58920
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogue {
extern float fHk2BSScaleSC_BGSProcedureDialogue;
extern float fBS2HkScaleSC_BGSProcedureDialogue;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogue()
{
    fBS2HkScaleSC_BGSProcedureDialogue = 1.0f / fHk2BSScaleSC_BGSProcedureDialogue;
    return 1.0f / fHk2BSScaleSC_BGSProcedureDialogue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogue

// @f4 0x142a58940
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogue {
extern float DEG_15_BGSProcedureDialogue;
extern float fMaxAngleToConsiderForwardC_BGSProcedureDialogue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogue()
{
    fMaxAngleToConsiderForwardC_BGSProcedureDialogue = DEG_15_BGSProcedureDialogue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogue

// @f4 0x142a58960
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogue {
extern float DEG_15_BGSProcedureDialogue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogue = DEG_15_BGSProcedureDialogue;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogue

// @f4 0x142a58980
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogue {
extern float DEG_1_BGSProcedureDialogue;
extern float fSmallAngleS_BGSProcedureDialogue;

void init_Movement_Constants_fSmallAngleS_BGSProcedureDialogue()
{
    fSmallAngleS_BGSProcedureDialogue = DEG_1_BGSProcedureDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogue

// @f4 0x142a589a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogue {
extern float DEG_1_BGSProcedureDialogue;
extern float fSmallAngleSpeedS_BGSProcedureDialogue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogue()
{
    fSmallAngleSpeedS_BGSProcedureDialogue = DEG_1_BGSProcedureDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogue

// @f4 0x142a589c0
namespace ns_init_kProcedureDialogueParamTypes {
extern const char* kProcedureDialogueParamTypes_1_pParamName;
extern const char* kProcedureDialogueParamTypes_2_pParamName;
extern const char* kProcedureDialogueParamTypes_3_pParamName;
extern const char* kProcedureDialogueParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable[];
extern unsigned char kProcedureDialogueParamTypes_0_bRequired;
extern unsigned char kProcedureDialogueParamTypes_1_bRequired;
extern unsigned char kProcedureDialogueParamTypes_2_bRequired;
extern unsigned char kProcedureDialogueParamTypes_3_bRequired;
extern unsigned char kProcedureDialogueParamTypes_4_bRequired;
extern void* kProcedureDialogueParamTypes_0_pTypeCheck;
extern void* kProcedureDialogueParamTypes_1_pTypeCheck;
extern void* kProcedureDialogueParamTypes_2_pTypeCheck;
extern void* kProcedureDialogueParamTypes_3_pTypeCheck;
extern void* kProcedureDialogueParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic();

void init_kProcedureDialogueParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic = BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic);
    }
    kProcedureDialogueParamTypes_0_bRequired = 1;
    kProcedureDialogueParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
    kProcedureDialogueParamTypes_1_pParamName = "Target";
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureDialogueParamTypes_1_bRequired = 1;
    kProcedureDialogueParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureDialogueParamTypes_2_pParamName = "FinishSpeaking";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureDialogueParamTypes_2_bRequired = 1;
    kProcedureDialogueParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureDialogueParamTypes_3_pParamName = "LookAtTarget";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureDialogueParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureDialogueParamTypes_3_bRequired = 1;
    kProcedureDialogueParamTypes_4_pParamName = "ForceSubtitle";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureDialogueParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureDialogueParamTypes_4_bRequired = 1;
}
}   // namespace ns_init_kProcedureDialogueParamTypes

// @f4 0x142a58b40
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogue {
extern float fBS2HkScaleSC_BGSProcedureDialogue;
extern float vBS2HkScaleSC_BGSProcedureDialogue;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogue;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogue;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogue()
{
	vBS2HkScaleSC_BGSProcedureDialogue = fBS2HkScaleSC_BGSProcedureDialogue;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogue = fBS2HkScaleSC_BGSProcedureDialogue;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogue = fBS2HkScaleSC_BGSProcedureDialogue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogue

// @f4 0x142a58b70
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogue {
extern float fHk2BSScaleSC_BGSProcedureDialogue;
extern float vHk2BSScaleSC_BGSProcedureDialogue;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogue;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogue;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogue()
{
	vHk2BSScaleSC_BGSProcedureDialogue = fHk2BSScaleSC_BGSProcedureDialogue;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogue = fHk2BSScaleSC_BGSProcedureDialogue;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogue = fHk2BSScaleSC_BGSProcedureDialogue;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogue

// @f4 0x142bb9530
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogue

// @f4 0x142bb9590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogue

// @f4 0x142bb95a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogue

// @f4 0x142bb95b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogue

// @f4 0x142bb95c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogue

// @f4 0x142bb95d0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogue

// @f4 0x142bb95e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogue

// @f4 0x142bb95f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogue

// @f4 0x142bb9600
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogue

// @f4 0x142bb9610
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogue

// @f4 0x142bb9620
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142bb9630
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogue

// @f4 0x142bb9640
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142bb9650
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogue

// @f4 0x142bb9660
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogue

// @f4 0x142bb9670
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogue

// @f4 0x142bb9680
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogue

// @f4 0x142bb9690
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogue

// @f4 0x142bb96a0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic

// @f4 0x142bb96b0
namespace ns_atexit_BGSProcedureDialogue_InitSDM_autoRegBGSProcedureDialogue {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureDialogue;

void atexit_BGSProcedureDialogue_InitSDM_autoRegBGSProcedureDialogue()
{
    autoRegBGSProcedureDialogue = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureDialogue_InitSDM_autoRegBGSProcedureDialogue
