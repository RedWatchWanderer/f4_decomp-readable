// Functions of game/ai/combat/CombatViewController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <type_traits>

// @f4 0x1409bbce0
namespace ns_CombatViewController_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatViewController_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatViewController_lambda_3763db3e_ctor

// @f4 0x1409bbd00
namespace ns_CombatViewController_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatViewController_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatViewController_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_CombatViewController_lambda_3763db3e_operator_call

// @f4 0x1409bbd40
namespace ns_CombatViewController_lambda_3917b636_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatViewController_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatViewController_lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_CombatViewController_lambda_3917b636_ctor

// @f4 0x1409bbd50
namespace ns_CombatViewController_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatViewController_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatViewController_lambda_3917b636_operator_call

// @f4 0x1409bbda0
namespace ns_CombatViewController_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatViewController_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatViewController_lambda_4b841932_operator_call

// @f4 0x1409bbdf0
namespace ns_CombatViewController_ctor {
void CombatController_AddViewController(void* target, void* controller);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode);

    virtual void Slot1();

    char unknown10[0x10];
    void* target;
    int mode;
    CombatZero unknown2C;
};

// src: RTTI
CombatViewController::CombatViewController(void* target, int mode) : target(target), mode(mode)
{
    CombatController_AddViewController(this->target, this);
}
}   // namespace ns_CombatViewController_ctor

// @f4 0x1409bbe40
namespace ns_CombatViewController_dtor {
extern "C" void* CombatViewController_vftable;
extern "C" void CombatController_RemoveViewController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatViewController {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewController_dtor(CombatViewController* self)
{
    self->vtable = &CombatViewController_vftable;
    void* p = self->unk20;
    if (p != nullptr) {
        CombatController_RemoveViewController(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatViewController_dtor

// @f4 0x1409bbe80
namespace ns_CombatViewController_Update {
// Does nothing (an empty override or callback).
void CombatViewController_Update()
{
}
}   // namespace ns_CombatViewController_Update

// @f4 0x1409bbe90
namespace ns_CombatViewController_SetView {
struct PlacedObject
{
    uint64_t unk00;
    uint64_t unk08;
    NiPoint3 position;    // 0x10
    uint64_t unk1c;
    uint32_t unk24;
    uint32_t dirtyFlags;  // 0x2c
};

// Copies the new position into the object and marks it changed.
void CombatViewController_SetView(PlacedObject* object, const NiPoint3* newPosition)
{
    NiPoint3* destination = &object->position;
    *destination = *newPosition;
    object->dirtyFlags |= 1;
}
}   // namespace ns_CombatViewController_SetView

// @f4 0x1409bbeb0
namespace ns_CombatViewController_ClearView {
// ClearLowBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearLowBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearLowBit()
{
    m_flags &= 0xfffffffe;
}
}   // namespace ns_CombatViewController_ClearView

// @f4 0x1409bbec0
namespace ns_CombatViewController_SaveGame {
extern "C" void CombatObjectT_SaveGame_CombatObject();
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void CombatFlagsT_int_SaveGame(void* self, void* writer);

struct Cls {
    uint8_t unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c[0xc];
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

struct Writer {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatViewController_SaveGame(Cls* self, Writer* writer)
{
    CombatObjectT_SaveGame_CombatObject();
    uint32_t newSize = writer->size + 0xc;
    float f0 = self->unk10;
    float f1 = self->unk14;
    float f2 = self->unk18;
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    uint8_t* dst = writer->data + writer->size;
    *reinterpret_cast<float*>(dst) = f0;
    *reinterpret_cast<float*>(dst + 4) = f1;
    *reinterpret_cast<float*>(dst + 8) = f2;
    writer->size = newSize;
    BGSSaveGameBuffer_SaveDataEndian(writer, self->unk28, 4, 4, 0);
    CombatFlagsT_int_SaveGame(self->unk2c, writer);
}
}   // namespace ns_CombatViewController_SaveGame

// @f4 0x1409bbf80
namespace ns_CombatViewController_LoadGame {
extern "C" void CombatObjectT_LoadGame_CombatObject(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* dest, uint32_t count, uint32_t itemSize);
extern "C" void CombatFlagsT_int_LoadGame(void* self, void* src);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    void* ptr20;
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

extern "C" void CombatViewController_LoadGame(Cls* self, void* src)
{
    CombatObjectT_LoadGame_CombatObject(self);
    self->ptr20 = nullptr;
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk10, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk28, 4, 4);
    CombatFlagsT_int_LoadGame(self->unk2c, src);
}
}   // namespace ns_CombatViewController_LoadGame

// @f4 0x1409bbff0
namespace ns_CombatViewController_FinishLoadGame {
// Does nothing (an empty override or callback).
void CombatViewController_FinishLoadGame()
{
}
}   // namespace ns_CombatViewController_FinishLoadGame

// @f4 0x1409bc000
namespace ns_CombatViewController_GetObjectType {
extern uint32_t CombatViewController_GetClassType_local_static_guard;
extern const char str_CombatViewController[];
extern uint32_t CombatViewController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewController_GetObjectType()
{
    if ((CombatViewController_GetClassType_local_static_guard & 1) == 0) {
        CombatViewController_GetClassType_local_static_guard |= 1;
        CombatViewController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewController);
    }
    return CombatViewController_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewController_GetObjectType

// @f4 0x1409bc040
namespace ns_CombatViewControllerStandard_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatViewController_vftable[];
extern unsigned char CombatViewControllerStandard_vftable[];
void CombatController_AddViewController(void*, void*, int);

void* CombatViewControllerStandard_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m20 = apArg2;
    apArg1->m28 = apArg3;
    (&apArg1->m0)[0] = CombatViewController_vftable;
    apArg1->m2c = 0;
    CombatController_AddViewController(apArg1->m20, apArg1, apArg3);
    apArg1->m0 = CombatViewControllerStandard_vftable;
    return apArg1;
}
}   // namespace ns_CombatViewControllerStandard_ctor

// @f4 0x1409bc380
namespace ns_CombatViewControllerStandard_GetObjectType {
extern uint32_t CombatViewControllerStandard_GetClassType_local_static_guard;
extern const char str_CombatViewControllerStandard[];
extern uint32_t CombatViewControllerStandard_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerStandard_GetObjectType()
{
    if ((CombatViewControllerStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerStandard_GetClassType_local_static_guard |= 1;
        CombatViewControllerStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerStandard);
    }
    return CombatViewControllerStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerStandard_GetObjectType

// @f4 0x1409bc3c0
namespace ns_CombatViewControllerGlance_ctor_NiPoint3 {
void CombatController_AddViewController(void* target, void* controller);
float BSRandom_Float(float first, float second);

extern long NiRefObject_ms_uiObjects;
extern float fCombatViewGlanceTimeMin_uValue_str;
extern float fCombatViewGlanceTimeMax_uValue_str;
extern float AITimer_fTimer;

struct CombatVector {
    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode) : target(target), mode(mode)
    {
        CombatController_AddViewController(this->target, this);
    }

    virtual void Slot1();

    CombatVector position;
    char unknown1C[4];
    void* target;
    int mode;
    CombatZero unknown2C;
};

struct CombatGlanceState {
    CombatGlanceState()
    {
        unknown30 = 0;
        unknown34 = -3.402823466e+38f;
        unknown38 = -3.402823466e+38f;
    }

    int unknown30;
    float unknown34;
    float unknown38;
};

class CombatViewControllerGlance : public CombatViewController {
public:
    CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length);

    virtual void Slot2();

    CombatGlanceState state;
};

// src: RTTI
CombatViewControllerGlance::CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length)
    : CombatViewController(target, mode)
{
    position = *start;
    if (!(length > 0.0f)) {
        length = BSRandom_Float(fCombatViewGlanceTimeMin_uValue_str, fCombatViewGlanceTimeMax_uValue_str);
    }
    state.unknown34 = AITimer_fTimer + offset - length;
    state.unknown38 = length;
}
}   // namespace ns_CombatViewControllerGlance_ctor_NiPoint3

// @f4 0x1409bc560
namespace ns_CombatViewControllerGlance_Update {
// src: PC_PDB_2019 0x1409bc560  CombatViewControllerGlance::Update
extern "C" float AITimer_fTimer;

struct CombatViewControllerGlance
{
    char pad00[0x20];           // 0x00
    void* owner;                // 0x20  pCombatController
    char pad28[4];              // 0x28
    uint32_t flags;             // 0x2c  Flags.Flags
    char pad30[4];              // 0x30
    float started;              // 0x34  Timer.fStartTime
    float duration;             // 0x38  Timer.fTargetTime

    void Update();  // src: PC_PDB_2019 0x1409bc560
};

extern "C" void CombatController_RemoveCombatObject(void* pCombatController, void* pCombatObject);
extern "C" void CombatViewControllerGlance_UpdateViewLocation(CombatViewControllerGlance* glance);

void CombatViewControllerGlance::Update()
{
    float elapsed = AITimer_fTimer - started;
    if ((static_cast<uint8_t>(flags) & 1) != 0)
    {
        if (elapsed >= duration)
        {
            flags |= 2;
            CombatController_RemoveCombatObject(owner, this);
        }
        else
        {
            CombatViewControllerGlance_UpdateViewLocation(this);
        }
    }
    else if (elapsed >= duration)
    {
        CombatViewControllerGlance_UpdateViewLocation(this);
        flags |= 1;
        float d = duration;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float now = AITimer_fTimer;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        duration = d;
        started = now;
    }
}
}   // namespace ns_CombatViewControllerGlance_Update

// @f4 0x1409bc670
namespace ns_CombatViewControllerGlance_LoadGame {
void CombatObjectT_LoadGame_CombatObject(void* object, void* arg);
void BGSLoadGameBuffer_LoadDataEndian(void* arg, void* dest, uint32_t first, uint32_t second);
void CombatFlagsT_int_LoadGame(void* dest, void* arg);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* arg, void* dest);
void AITimer_LoadGame(void* dest, void* arg);

struct GlanceViewState {
    char before[0x10];
    char array10[0x10];
    void* pointer20;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
};

void CombatViewControllerGlance_LoadGame(GlanceViewState* self, void* arg) {
    const uint32_t count = 4;
    CombatObjectT_LoadGame_CombatObject(self, arg);
    self->pointer20 = 0;
    BGSLoadGameBuffer_LoadDataEndian(arg, &self->array10, count + 8, count);
    BGSLoadGameBuffer_LoadDataEndian(arg, &self->field28, count, count);
    CombatFlagsT_int_LoadGame(&self->field2c, arg);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(arg, &self->field30);
    AITimer_LoadGame(&self->field34, arg);
}
}   // namespace ns_CombatViewControllerGlance_LoadGame

// @f4 0x1409bc6f0
namespace ns_CombatViewControllerGlance_GetObjectType {
extern uint32_t CombatViewControllerGlance_GetClassType_local_static_guard;
extern const char str_CombatViewControllerGlance[];
extern uint32_t CombatViewControllerGlance_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerGlance_GetObjectType()
{
    if ((CombatViewControllerGlance_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerGlance_GetClassType_local_static_guard |= 1;
        CombatViewControllerGlance_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerGlance);
    }
    return CombatViewControllerGlance_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerGlance_GetObjectType

// @f4 0x1409bc7b0
namespace ns_CombatViewControllerPath_ctor {
struct CombatViewControllerPath;

struct CombatViewControllerPath
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    unsigned int m30; // +0x30
    unsigned int m34; // +0x34
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int CombatEventT_CombatPathStateChangeEvent_uiEventID;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatViewController_vftable[];
extern unsigned char CombatViewControllerPath_vftable[];
void CombatEventSource_Register(void*, int, void*);
void CombatController_AddViewController(void*, void*, int);
void CombatPtr_ctor(void*, void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath();

void* CombatViewControllerPath_ctor(CombatViewControllerPath* apThis, void* apCombatController, int aePriority)
{
    StackObj20 tmp;
    apThis->m0 = NiRefObject_vftable;
    apThis->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apThis->m20 = apCombatController;
    apThis->m28 = aePriority;
    apThis->m0 = CombatViewController_vftable;
    (&apThis->m2c)[0] = 0;
    CombatController_AddViewController(apThis->m20, apThis, aePriority);
    (&apThis->m0)[0] = CombatViewControllerPath_vftable;
    apThis->m30 = 0xff7fffff;
    apThis->m34 = 0xff7fffff;
    CombatPtr_ctor(&tmp, apThis);
    tmp.m10 = (void*)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath;
    CombatEventSource_Register(apCombatController, CombatEventT_CombatPathStateChangeEvent_uiEventID, &tmp);
    apThis->m2c |= 2;
    return apThis;
}
}   // namespace ns_CombatViewControllerPath_ctor

// @f4 0x1409bc860
namespace ns_CombatViewControllerPath_dtor {
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

struct EventHandle
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void CombatPtr_ctor(EventHandle* result, CombatViewControllerPath* path);
void CombatEventSource_Unregister(void* owner, uint32_t eventID, EventHandle* handle);
void CombatController_RemoveViewController(void* owner, void* controller);

class NiRefObject_CombatObjectBase_dtor
{
public:
    virtual ~NiRefObject_CombatObjectBase_dtor() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_CombatObjectBase_dtor
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            CombatController_RemoveViewController(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(owner, CombatEventT_CombatPathStateChangeEvent_uiEventID, &handle);
        }
    }

    void CombatViewControllerPath_dtor();
};

void CombatViewControllerPath::CombatViewControllerPath_dtor()
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
}
}   // namespace ns_CombatViewControllerPath_dtor

// @f4 0x1409bca70
namespace ns_CombatViewControllerPath_ClearCombatController {
extern "C" void CombatPtr_ctor(void* out, void* self);
extern "C" void CombatEventSource_Unregister(void* a, uint32_t b, void* c);
extern "C" uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

struct Cls {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void CombatViewControllerPath_ClearCombatController(Cls* self)
{
    if (self->ptr20 != nullptr) {
        uint8_t local[0x10];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->ptr20, CombatEventT_CombatPathStateChangeEvent_uiEventID, local);
    }
    self->ptr20 = nullptr;
}
}   // namespace ns_CombatViewControllerPath_ClearCombatController

// @f4 0x1409bcb10
namespace ns_CombatViewControllerPath_SaveGame {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    Member member;

    void CombatViewControllerPath_SaveGame(Arg* arg);
};

void CombatViewController_SaveGame(Owner* owner, Arg* arg);
void AITimer_SaveGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::CombatViewControllerPath_SaveGame(Arg* arg)
{
    CombatViewController_SaveGame(this, arg);
    AITimer_SaveGame(&member, arg);
}
}   // namespace ns_CombatViewControllerPath_SaveGame

// @f4 0x1409bcb50
namespace ns_CombatViewControllerPath_LoadGame {
struct LoadBuffer;

// A position.
struct Point3
{
    float x;
    float y;
    float z;
};

struct SavedHandle
{
    uint32_t value;
};

struct SavedPath
{
    uint64_t data;
};

// Combat view controller that follows a path.  src: RTTI (CombatViewControllerPath)
struct CombatViewControllerPath
{
    uint8_t unk00[0x10];
    Point3 position;     // 0x10
    uint8_t unk1c[0x4];
    void* cachedPath;    // 0x20
    float progress;      // 0x28
    SavedHandle target;  // 0x2c
    SavedPath path;      // 0x30

    void LoadGame(LoadBuffer* buffer);
};

void CombatObjectT_LoadGame_CombatObject(CombatViewControllerPath* controller, LoadBuffer* buffer);
void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void CombatFlagsT_int_LoadGame(SavedHandle* handle, LoadBuffer* buffer);
void AITimer_LoadGame(SavedPath* path, LoadBuffer* buffer);

// Loads the controller from a save: base data, position, progress, target and path.
void CombatViewControllerPath::LoadGame(LoadBuffer* buffer)
{
    CombatObjectT_LoadGame_CombatObject(this, buffer);
    cachedPath = 0;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &position, sizeof(Point3), 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &progress, 4, 4);
    CombatFlagsT_int_LoadGame(&target, buffer);
    AITimer_LoadGame(&path, buffer);
}
}   // namespace ns_CombatViewControllerPath_LoadGame

// @f4 0x1409bcbc0
namespace ns_CombatViewControllerPath_FinishLoadGame {
extern "C" void CombatPtr_ctor(void* out, void* self);
extern "C" void CombatEventSource_Register(void* self, uint32_t id, void* out);
extern "C" void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath();
extern "C" uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

struct CombatViewControllerPath_FinishLoadGame_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewControllerPath_FinishLoadGame(CombatViewControllerPath_FinishLoadGame_Struct* self)
{
    if (self->unk20 != nullptr) {
        uint8_t buffer[0x20];
        CombatPtr_ctor(buffer, self);
        uint32_t id = CombatEventT_CombatPathStateChangeEvent_uiEventID;
        void* target = self->unk20;
        *reinterpret_cast<void**>(buffer + 0x10) = reinterpret_cast<void*>(&CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath);
        CombatEventSource_Register(target, id, buffer);
    }
}
}   // namespace ns_CombatViewControllerPath_FinishLoadGame

// @f4 0x1409bcc10
namespace ns_CombatViewControllerPath_GetObjectType {
extern uint32_t CombatViewControllerPath_GetClassType_local_static_guard;
extern const char str_CombatViewControllerPath[];
extern uint32_t CombatViewControllerPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerPath_GetObjectType()
{
    if ((CombatViewControllerPath_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerPath_GetClassType_local_static_guard |= 1;
        CombatViewControllerPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerPath);
    }
    return CombatViewControllerPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerPath_GetObjectType

// @f4 0x1409bcc60
namespace ns_CombatViewController_lambda_ec5838b6_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatViewController_lambda_ec5838b6_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatViewController_lambda_ec5838b6_operator_call

// @f4 0x1409bcce0
namespace ns_CombatViewController_lambda_342c3b41_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatViewController_lambda_342c3b41_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatViewController_lambda_342c3b41_operator_call

// @f4 0x1409bcd70
namespace ns_CombatViewController_lambda_a28ae833_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatViewController_lambda_a28ae833_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatViewController_lambda_a28ae833_operator_call

// @f4 0x1409bcd90
namespace ns_CombatViewController_lambda_a28ae833_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatViewController_lambda_a28ae833_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_CombatViewController_lambda_a28ae833_helper_func_cdecl

// @f4 0x1409bcde0
namespace ns_CombatViewController_lambda_ea34f255_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatViewController_lambda_ea34f255_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatViewController_lambda_ea34f255_operator_call

// @f4 0x1409bce30
namespace ns_CombatViewController_lambda_ea34f255_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatViewController_lambda_ea34f255_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatViewController_lambda_ea34f255_helper_func_cdecl

// @f4 0x1409bcea0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatViewControllerPath {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatViewControllerPath(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatViewControllerPath

// @f4 0x1409bced0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath {
struct StateHandle;

struct TransitionState
{
    uint32_t transitionState[11];
    uint32_t flags;
    float lowerLimit;
    float upperLimit;
};

struct StateChange
{
    uintptr_t eventState[2];
    uint32_t kind;
    uint32_t phase;
};

TransitionState* CombatPtr_GetObjectA(const StateHandle* handle);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath(const StateHandle* handle, const StateChange& change)
{
    TransitionState* state = CombatPtr_GetObjectA(handle);
    const uint32_t phase = change.phase;
    const uint32_t kHasLimits = 2;
    if (phase == 2)
    {
        state->flags &= ~kHasLimits;
    }
    else if (change.kind - 1 <= 3 && phase >= 5)
    {
        float& lowerLimit = state->lowerLimit;
        float& upperLimit = state->upperLimit;
        lowerLimit = -FLT_MAX;
        upperLimit = -FLT_MAX;
        state->flags |= kHasLimits;
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatViewControllerPath

// @f4 0x1409bcf30
namespace ns_AutoRegisterCombatObject_CombatViewControllerGlance_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatViewControllerGlance;
extern char AutoRegisterCombatObject_CombatViewControllerGlance_vftable;
extern unsigned int CombatViewControllerGlance_GetClassType_uiclassType;
extern unsigned int CombatViewControllerGlance_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatViewControllerGlance_ctor(Registrant* object)
{
    if ((CombatViewControllerGlance_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerGlance_GetClassType_local_static_guard |= 1;
        CombatViewControllerGlance_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatViewControllerGlance");
    }
    unsigned int handle;
    unsigned int id = CombatViewControllerGlance_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatViewControllerGlance;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatViewControllerGlance_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatViewControllerGlance_ctor

// @f4 0x1409bd020
namespace ns_AutoRegisterCombatObject_CombatViewControllerPath_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatViewControllerPath;
extern char AutoRegisterCombatObject_CombatViewControllerPath_vftable;
extern unsigned int CombatViewControllerPath_GetClassType_uiclassType;
extern unsigned int CombatViewControllerPath_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatViewControllerPath_ctor(Registrant* object)
{
    if ((CombatViewControllerPath_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerPath_GetClassType_local_static_guard |= 1;
        CombatViewControllerPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatViewControllerPath");
    }
    unsigned int handle;
    unsigned int id = CombatViewControllerPath_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatViewControllerPath;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatViewControllerPath_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatViewControllerPath_ctor

// @f4 0x1409bd110
namespace ns_AutoRegisterCombatObject_CombatViewControllerStandard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatViewControllerStandard;
extern char AutoRegisterCombatObject_CombatViewControllerStandard_vftable;
extern unsigned int CombatViewControllerStandard_GetClassType_uiclassType;
extern unsigned int CombatViewControllerStandard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatViewControllerStandard_ctor(Registrant* object)
{
    if ((CombatViewControllerStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerStandard_GetClassType_local_static_guard |= 1;
        CombatViewControllerStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatViewControllerStandard");
    }
    unsigned int handle;
    unsigned int id = CombatViewControllerStandard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatViewControllerStandard;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatViewControllerStandard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatViewControllerStandard_ctor

// @f4 0x1409bd200
namespace ns_AutoRegisterCreator_ctor_CombatViewControllerGlance {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatViewControllerGlance

// @f4 0x1409bd250
namespace ns_AutoRegisterCreator_ctor_CombatViewControllerPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatViewControllerPath

// @f4 0x1409bd2a0
namespace ns_AutoRegisterCreator_ctor_CombatViewControllerStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatViewControllerStandard

// @f4 0x1409bd2f0
namespace ns_AutoRegisterFactory_ctor_CombatViewControllerGlance {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatViewControllerGlance

// @f4 0x1409bd340
namespace ns_AutoRegisterFactory_ctor_CombatViewControllerPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatViewControllerPath

// @f4 0x1409bd390
namespace ns_AutoRegisterFactory_ctor_CombatViewControllerStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatViewControllerStandard

// @f4 0x1409bd5b0
namespace ns_CombatViewControllerGlance_dtor {
extern const unsigned char CombatViewController_vftable[];
void CombatController_RemoveViewController(void* controller, void* viewController);
void CombatObjectBase_dtor(void* object);

// src: PDB 1.10.155
struct CombatViewControllerGlance
{
    const void* vftable;      // 0x00
    char pad[0x18];           // 0x08
    void* pCombatController;  // 0x20
};

// CombatViewControllerGlance::~CombatViewControllerGlance  // src: PDB 1.10.155
void CombatViewControllerGlance_dtor(CombatViewControllerGlance* pThis)
{
    pThis->vftable = CombatViewController_vftable;
    void* pController = pThis->pCombatController;
    if (pController != nullptr)
        CombatController_RemoveViewController(pController, pThis);
    CombatObjectBase_dtor(pThis);
}
}   // namespace ns_CombatViewControllerGlance_dtor

// @f4 0x1409bd5f0
namespace ns_CombatViewControllerStandard_dtor {
extern "C" void* CombatViewController_vftable;
extern "C" void CombatController_RemoveViewController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatViewController {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewControllerStandard_dtor(CombatViewController* self)
{
    self->vtable = &CombatViewController_vftable;
    void* p = self->unk20;
    if (p != nullptr) {
        CombatController_RemoveViewController(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatViewControllerStandard_dtor

// @f4 0x1409bd640
namespace ns_AutoRegisterCombatObject_CombatViewControllerGlance_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_CombatViewControllerGlance_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_CombatViewControllerGlance_scalar_deleting_dtor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_CombatViewControllerGlance_scalar_deleting_dtor

// @f4 0x1409bd690
namespace ns_AutoRegisterCombatObject_CombatViewControllerPath_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_CombatViewControllerPath_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_CombatViewControllerPath_scalar_deleting_dtor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_CombatViewControllerPath_scalar_deleting_dtor

// @f4 0x1409bd6e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatViewControllerStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatViewControllerStandard

// @f4 0x1409bd730
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerGlance {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerGlance_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerGlance

// @f4 0x1409bd780
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerPath {
class CombatObjectBase;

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
//   AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerPath

// @f4 0x1409bd7d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatViewControllerStandard

// @f4 0x1409bd820
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerGlance {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerGlance(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerGlance(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerGlance

// @f4 0x1409bd870
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerPath

// @f4 0x1409bd8c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatViewControllerStandard

// @f4 0x1409bd910
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerGlance {
class CombatObjectBase;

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
//   BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerGlance_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerGlance

// @f4 0x1409bd960
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerPath {
// BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerPath: deleting destructor of a creator for CombatObjectBase
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatObjectBase;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatObjectBaseDerivedCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBaseDerivedCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerPath(unsigned int a_flags);
};

CombatObjectBaseDerivedCreator* CombatObjectBaseDerivedCreator::BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerPath(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerPath

// @f4 0x1409bd9b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerStandard {
class CombatObjectBase;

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
//   BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerStandard_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatViewControllerStandard

// @f4 0x1409bda00
namespace ns_CombatViewController_scalar_deleting_dtor {
struct CombatViewManager;
struct MemoryManager;

struct CombatViewController
{
    const void* vtable;
    void* camera;
    void* target;
    void* view;
    CombatViewManager* manager;
};

extern const void* CombatViewController_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatController_RemoveViewController(CombatViewManager* manager, CombatViewController* controller);
void CombatObjectBase_dtor(CombatViewController* controller);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatViewController* CombatViewController_scalar_deleting_dtor(CombatViewController* controller, uint32_t flags)
{
    controller->vtable = CombatViewController_vftable;
    if (controller->manager)
        CombatController_RemoveViewController(controller->manager, controller);

    CombatObjectBase_dtor(controller);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, controller, false);
    }
    return controller;
}
}   // namespace ns_CombatViewController_scalar_deleting_dtor

// @f4 0x1409bda80
namespace ns_CombatViewControllerGlance_scalar_deleting_dtor {
// A combat view controller: a vtabled object holding a child at 0x20.
struct CombatViewController {
    void** vfptr;      // 0x00
    char pad0[0x18];
    void* child;       // 0x20
};

extern void* CombatViewController_vftable;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void CombatController_RemoveViewController(void* child, void* self);
void CombatObjectBase_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int alignment);

// Deleting destructor: restores the vtable, releases the child and the base part, then frees the object.
// src: RTTI CombatViewController, vtable at the address stored here
void* CombatViewController_DeleteThis(CombatViewController* self, unsigned int flags)
{
    self->vfptr = &CombatViewController_vftable;
    if (self->child != 0)
        CombatController_RemoveViewController(self->child, self);
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_CombatViewControllerGlance_scalar_deleting_dtor

// @f4 0x1409bdb00
namespace ns_CombatViewControllerPath_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct EventHandle
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void CombatPtr_ctor(EventHandle* result, CombatViewControllerPath* path);
void CombatEventSource_Unregister(void* owner, uint32_t eventID, EventHandle* handle);
void CombatController_RemoveViewController(void* owner, void* controller);

class NiRefObject_CombatObjectBase_dtor
{
public:
    virtual ~NiRefObject_CombatObjectBase_dtor() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_CombatObjectBase_dtor
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            CombatController_RemoveViewController(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(owner, CombatEventT_CombatPathStateChangeEvent_uiEventID, &handle);
        }
    }

    void* CombatViewControllerPath_scalar_deleting_dtor(uint32_t flags);
};

void* CombatViewControllerPath::CombatViewControllerPath_scalar_deleting_dtor(uint32_t flags)
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_CombatViewControllerPath_scalar_deleting_dtor

// @f4 0x1409bdbb0
namespace ns_CombatViewControllerStandard_scalar_deleting_dtor {
extern "C" void* CombatViewController_vftable;
extern "C" void CombatController_RemoveViewController(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct CombatViewController {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" CombatViewController* CombatViewControllerStandard_scalar_deleting_dtor(CombatViewController* self, int flags)
{
    self->vtable = &CombatViewController_vftable;
    if (self->unk20 != nullptr) {
        CombatController_RemoveViewController(self->unk20, self);
    }
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatViewControllerStandard_scalar_deleting_dtor

// @f4 0x1409bdc30
namespace ns_CombatViewController_ClearCombatController {
void CombatViewController_ClearCombatController(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x20) = 0;
}
}   // namespace ns_CombatViewController_ClearCombatController

// @f4 0x1409bdc40
namespace ns_BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Live NiRefObject count.
extern long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    uint32_t refCount;  // +0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: RTTI
template <class T, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

// src: RTTI
class CombatViewController : public CombatObject {
public:
    CombatViewController() : unk2c(0) {}

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

// src: RTTI
class CombatViewControllerGlance : public CombatViewController {
public:
    struct Timer {
        Timer() : start(-FLT_MAX), end(-FLT_MAX) {}
        float start;
        float end;
    };

    CombatViewControllerGlance() : unk30(0) {}

    uint32_t unk30;
    Timer timer;
};

// src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual T* Create() = 0;
};

// src: RTTI
template <class T, class Base>
struct BSTDerivedCreator : public IBSTCreator<Base> {
    virtual T* Create();
};

// src: RTTI (BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase> vtable, slot 1)
template <>
CombatViewControllerGlance* BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Create() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(CombatViewControllerGlance), 0, false);
    return memory ? new (memory) CombatViewControllerGlance() : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Create

// @f4 0x1409bdcc0
namespace ns_BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Create {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

private:
    long referenceCount;
};

class CombatViewController : public NiRefObject
{
protected:
    CombatViewController() throw() : pathFlags(0) {}

private:
    std::aligned_storage<0x1c, 4>::type controllerState;
    uint32_t pathFlags;
};

struct PathBounds
{
    float minimumDistance;
    float maximumDistance;

    PathBounds() throw() : minimumDistance(-FLT_MAX), maximumDistance(-FLT_MAX) {}
};

class CombatViewControllerPath : public CombatViewController
{
public:
    CombatViewControllerPath() throw() {}

private:
    PathBounds bounds;
};

CombatViewControllerPath* BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatViewControllerPath), 0, false);
    return memory ? new (memory) CombatViewControllerPath() : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Create

// @f4 0x1409bdd40
namespace ns_BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// Turns a combat actor to look at things.  src: RTTI (vtable name); layout src: reasoned
class CombatViewControllerStandard : public CombatObjectBase {
public:
    CombatViewControllerStandard() : flags(0)
    {
    }
    ~CombatViewControllerStandard();

    uint8_t unknown10[0x1c];
    uint32_t flags;
};

// Allocates and constructs a new CombatViewControllerStandard.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatViewControllerStandard)
    return memory ? new (memory) CombatViewControllerStandard : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Create

// @f4 0x1409bddb0
namespace ns_BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Destroy {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerGlance_CombatObjectBase_Destroy

// @f4 0x1409bddd0
namespace ns_BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Destroy {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerPath_CombatObjectBase_Destroy

// @f4 0x1409bddf0
namespace ns_BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Destroy {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_CombatViewControllerStandard_CombatObjectBase_Destroy

// @f4 0x1409bde10
namespace ns_CombatViewController_Disable {
// SetSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void SetSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::SetSecondBit()
{
    m_flags |= 2;
}
}   // namespace ns_CombatViewController_Disable

// @f4 0x1409bde20
namespace ns_CombatViewController_Enable {
// ClearSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearSecondBit()
{
    m_flags &= 0xfffffffd;
}
}   // namespace ns_CombatViewController_Enable

// @f4 0x1409bde30
namespace ns_CombatViewController_GetClassType {
extern uint32_t CombatViewController_GetClassType_local_static_guard;
extern const char str_CombatViewController[];
extern uint32_t CombatViewController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewController_GetClassType()
{
    if ((CombatViewController_GetClassType_local_static_guard & 1) == 0) {
        CombatViewController_GetClassType_local_static_guard |= 1;
        CombatViewController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewController);
    }
    return CombatViewController_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewController_GetClassType

// @f4 0x1409bde70
namespace ns_CombatViewControllerGlance_GetClassType {
extern uint32_t CombatViewControllerGlance_GetClassType_local_static_guard;
extern const char str_CombatViewControllerGlance[];
extern uint32_t CombatViewControllerGlance_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerGlance_GetClassType()
{
    if ((CombatViewControllerGlance_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerGlance_GetClassType_local_static_guard |= 1;
        CombatViewControllerGlance_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerGlance);
    }
    return CombatViewControllerGlance_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerGlance_GetClassType

// @f4 0x1409bdeb0
namespace ns_CombatViewControllerPath_GetClassType {
extern uint32_t CombatViewControllerPath_GetClassType_local_static_guard;
extern const char str_CombatViewControllerPath[];
extern uint32_t CombatViewControllerPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerPath_GetClassType()
{
    if ((CombatViewControllerPath_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerPath_GetClassType_local_static_guard |= 1;
        CombatViewControllerPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerPath);
    }
    return CombatViewControllerPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerPath_GetClassType

// @f4 0x1409bdef0
namespace ns_CombatViewControllerStandard_GetClassType {
extern uint32_t CombatViewControllerStandard_GetClassType_local_static_guard;
extern const char str_CombatViewControllerStandard[];
extern uint32_t CombatViewControllerStandard_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerStandard_GetClassType()
{
    if ((CombatViewControllerStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatViewControllerStandard_GetClassType_local_static_guard |= 1;
        CombatViewControllerStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatViewControllerStandard);
    }
    return CombatViewControllerStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatViewControllerStandard_GetClassType

// @f4 0x142a737b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController

// @f4 0x142a737e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatViewController {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatViewController()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatViewController

// @f4 0x142a737f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController

// @f4 0x142a73800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController

// @f4 0x142a73810
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController

// @f4 0x142a73820
namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatViewController {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

void init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatViewController()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStateChangeEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatViewController

// @f4 0x142a73840
namespace ns_init_DEG_15_CombatViewController {
extern float DEG_1_CombatViewController;
extern float real_41700000;
extern float DEG_15_CombatViewController;

void init_DEG_15_CombatViewController()
{
	DEG_15_CombatViewController = real_41700000 * DEG_1_CombatViewController;
}
}   // namespace ns_init_DEG_15_CombatViewController

// @f4 0x142a73860
namespace ns_init_DEG_1_CombatViewController {
extern float DEG_TO_RAD_CombatViewController;
extern float DEG_1_CombatViewController;

void init_DEG_1_CombatViewController()
{
    DEG_1_CombatViewController = DEG_TO_RAD_CombatViewController;
}
}   // namespace ns_init_DEG_1_CombatViewController

// @f4 0x142a73880
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatViewController {
extern unsigned char EmptyIdentifierSC_CombatViewController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatViewController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatViewController, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatViewController

// @f4 0x142a73890
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatViewController {
extern float fHk2BSScaleSC_CombatViewController;
extern float fBS2HkScaleSC_CombatViewController;

float init_bhkConvert_fBS2HkScaleSC_CombatViewController()
{
    fBS2HkScaleSC_CombatViewController = 1.0f / fHk2BSScaleSC_CombatViewController;
    return 1.0f / fHk2BSScaleSC_CombatViewController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatViewController

// @f4 0x142a738b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatViewController {
extern float DEG_15_CombatViewController;
extern float fMaxAngleToConsiderForwardC_CombatViewController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatViewController()
{
    fMaxAngleToConsiderForwardC_CombatViewController = DEG_15_CombatViewController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatViewController

// @f4 0x142a738d0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatViewController {
extern float DEG_1_CombatViewController;
extern float fSmallAngleS_CombatViewController;

void init_Movement_Constants_fSmallAngleS_CombatViewController()
{
    fSmallAngleS_CombatViewController = DEG_1_CombatViewController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatViewController

// @f4 0x142a738f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatViewController {
extern float DEG_1_CombatViewController;
extern float fSmallAngleSpeedS_CombatViewController;

void init_Movement_Constants_fSmallAngleSpeedS_CombatViewController()
{
    fSmallAngleSpeedS_CombatViewController = DEG_1_CombatViewController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatViewController

// @f4 0x142a73910
namespace ns_init_registerCombatViewControllerGlance {
extern unsigned char registerCombatViewControllerGlance[];
void AutoRegisterCombatObject_CombatViewControllerGlance_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatViewControllerGlance();

void init_registerCombatViewControllerGlance()
{
    AutoRegisterCombatObject_CombatViewControllerGlance_ctor(registerCombatViewControllerGlance);
    atexit_atonexit(atexit_registerCombatViewControllerGlance);
}
}   // namespace ns_init_registerCombatViewControllerGlance

// @f4 0x142a73930
namespace ns_init_registerCombatViewControllerPath {
extern unsigned char registerCombatViewControllerPath[];
void AutoRegisterCombatObject_CombatViewControllerPath_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatViewControllerPath();

void init_registerCombatViewControllerPath()
{
    AutoRegisterCombatObject_CombatViewControllerPath_ctor(registerCombatViewControllerPath);
    atexit_atonexit(atexit_registerCombatViewControllerPath);
}
}   // namespace ns_init_registerCombatViewControllerPath

// @f4 0x142a73950
namespace ns_init_registerCombatViewControllerStandard {
extern unsigned char registerCombatViewControllerStandard[];
void AutoRegisterCombatObject_CombatViewControllerStandard_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatViewControllerStandard();

void init_registerCombatViewControllerStandard()
{
    AutoRegisterCombatObject_CombatViewControllerStandard_ctor(registerCombatViewControllerStandard);
    atexit_atonexit(atexit_registerCombatViewControllerStandard);
}
}   // namespace ns_init_registerCombatViewControllerStandard

// @f4 0x142a73970
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatViewController {
extern float fBS2HkScaleSC_CombatViewController;
extern float vBS2HkScaleSC_CombatViewController;
extern float vBS2HkScaleSC_m128_f32_1_CombatViewController;
extern float vBS2HkScaleSC_m128_f32_2_CombatViewController;

void init_bhkConvert_vBS2HkScaleSC_CombatViewController()
{
	vBS2HkScaleSC_CombatViewController = fBS2HkScaleSC_CombatViewController;
	vBS2HkScaleSC_m128_f32_1_CombatViewController = fBS2HkScaleSC_CombatViewController;
	vBS2HkScaleSC_m128_f32_2_CombatViewController = fBS2HkScaleSC_CombatViewController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatViewController

// @f4 0x142a739a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatViewController {
extern float fHk2BSScaleSC_CombatViewController;
extern float vHk2BSScaleSC_CombatViewController;
extern float vHk2BSScaleSC_m128_f32_1_CombatViewController;
extern float vHk2BSScaleSC_m128_f32_2_CombatViewController;

void init_bhkConvert_vHk2BSScaleSC_CombatViewController()
{
	vHk2BSScaleSC_CombatViewController = fHk2BSScaleSC_CombatViewController;
	vHk2BSScaleSC_m128_f32_1_CombatViewController = fHk2BSScaleSC_CombatViewController;
	vHk2BSScaleSC_m128_f32_2_CombatViewController = fHk2BSScaleSC_CombatViewController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatViewController

// @f4 0x142bc5f20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatViewController

// @f4 0x142bc5f80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatViewController

// @f4 0x142bc5f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatViewController

// @f4 0x142bc5fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatViewController

// @f4 0x142bc5fb0
namespace ns_atexit_registerCombatViewControllerGlance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatViewControllerGlance;

void atexit_registerCombatViewControllerGlance()
{
    registerCombatViewControllerGlance = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatViewControllerGlance

// @f4 0x142bc5fc0
namespace ns_atexit_registerCombatViewControllerPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatViewControllerPath;

void atexit_registerCombatViewControllerPath()
{
    registerCombatViewControllerPath = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatViewControllerPath

// @f4 0x142bc5fd0
namespace ns_atexit_registerCombatViewControllerStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatViewControllerStandard;

void atexit_registerCombatViewControllerStandard()
{
    registerCombatViewControllerStandard = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatViewControllerStandard
