// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x140281220
namespace ns_MovementHandlerAgentAnimationDriven_UpdateLargeDelta {
// Does nothing (an empty override or callback).
void MovementHandlerAgentAnimationDriven_UpdateLargeDelta()
{
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_UpdateLargeDelta

// @f4 0x140281230
namespace ns_MovementHandlerAgentAnimationDriven_SaveGame {
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementHandlerAgentAnimationDriven_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface_19*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    reinterpret_cast<DispatchInterface_27*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface_35*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface_43*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x48);
    reinterpret_cast<DispatchInterface_51*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x4c);
    reinterpret_cast<DispatchInterface_5f*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x50);
    return reinterpret_cast<DispatchInterface_77*>(arg2)->Invoke(value20);
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_SaveGame

// @f4 0x1402812c0
namespace ns_MovementHandlerAgentAnimationDriven_LoadGame {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// The key of the movement interface the handler switches.
class Unknown_InterfaceID;
extern const Unknown_InterfaceID IMovementMotionDrivenControl_TypeString;

// A movement interface that can be turned on and off.
class Unknown_Interface {
public:
    virtual ~Unknown_Interface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual Unknown_Interface* QueryInterface(const Unknown_InterfaceID& arID);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;
class TESObjectREFR;

// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// The interface of a movement handler.  src: RTTI (IMovementHandlerAgent)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A movement handler driven by animation.  src: PC_PDB_2019 MovementHandlerAgentAnimationDriven
class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        TRANSITION_STATE eTransitionState;
        NiPoint3 vLastDelta;
        NiPoint3 vLastRotationDelta;
        NiPoint3 vThisDelta;
        NiPoint3 vThisRotationDelta;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state and this frame's deltas; outside state 1 the switched interface is turned on again.
// src: PC_PDB_2019 0x1402812c0
void MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t uiState;
    arStream.ReadUInt32(uiState);
    State.eTransitionState = static_cast<StateData::TRANSITION_STATE>(uiState);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisDelta);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisRotationDelta);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown_Interface* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_LoadGame

// @f4 0x140281390
namespace ns_lambda_f683f703_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f683f703_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_f683f703_operator_call

// @f4 0x140281410
namespace ns_lambda_029f7e6b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_029f7e6b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_029f7e6b_operator_call

// @f4 0x1402814a0
namespace ns_lambda_cc6e57e2_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc6e57e2_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cc6e57e2_operator_call

// @f4 0x1402814f0
namespace ns_lambda_cc6e57e2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc6e57e2_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cc6e57e2_helper_func_cdecl

// @f4 0x140281570
namespace ns_lambda_81038996_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_81038996_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_81038996_operator_call

// @f4 0x140281590
namespace ns_lambda_81038996_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_81038996_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_81038996_helper_func_cdecl

// @f4 0x1402815d0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_MovementAgent_bool {
// src: PC_PDB_2019 0x1402815d0
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { BSFixedString key; void* value; void* extra; };
struct Table {
    uint8_t pad0[4];
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad1[0x608];
    Entry* table;
};
void BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_MovementAgent_bool(Table* self, void(__cdecl* cb)(BSFixedString const&, void* const&), bool freeMem) {
    Table* s = self;
    Entry* p = s->table;
    if (p) {
        uint32_t n = s->count;
        if (n) {
            do {
                --n;
                if (p->extra) { cb(p->key, p->value); p->extra = nullptr; p->key.~BSFixedString(); }
                p = (Entry*)((uint8_t*)p + 0x18);
            } while (n);
        }
        if (freeMem) { s->count = 0; s->table = nullptr; }
    } else { s->count = 0; }
    uint32_t c = s->count; s->f8 = c; s->fc = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_MovementAgent_bool

// @f4 0x140281680
namespace ns_BSPathingStreamRead_Read_NiPoint3 {
struct VTable {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object {
    VTable* vtable;
};

extern "C" bool BSPathingStreamRead_Read_NiPoint3(Object* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_NiPoint3

// @f4 0x1402816c0
namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentAnimationDriven {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentAnimationDriven(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentAnimationDriven

// @f4 0x1402816e0
namespace ns_BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven

// @f4 0x140281850
namespace ns_BSTScatterTableBase_SetAtImpl_MovementHandlerAgentAnimationDriven {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* outIndex, void* key, unsigned int flags);
unsigned char BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(void* self);
}

struct EntryOwner
{
    char pad_0[0x618];
    void* entryList_618;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(self, self->entryList_618, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(self);
        result = BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(self, self->entryList_618, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MovementHandlerAgentAnimationDriven

// @f4 0x140281900
namespace ns_BSPathingStreamWrite_Write_NiPoint3 {
struct BSPathingStreamWrite_Write_NiPoint3_Struct
{
    void** vtable;
};

typedef void (*BSPathingStreamWrite_Write_NiPoint3_VFunc)(void*, float);

extern "C" bool BSPathingStreamWrite_Write_NiPoint3(BSPathingStreamWrite_Write_NiPoint3_Struct* self, float* values)
{
    BSPathingStreamWrite_Write_NiPoint3_VFunc fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_NiPoint3

// @f4 0x140281960
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnimationDriven {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_7;
// vtable of AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterCreator_vftable_7;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_7;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_7;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x1402819b0
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnimationDriven {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_7;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_7;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x140281a00
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_7;
extern void* AutoRegisterMovementAgentCreator_vftable;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_7;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x140281b20
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_MovementAgent {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_MovementAgent(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_MovementAgent

// @f4 0x140281b50
namespace ns_BSTScatterTableEntry_ctor_MovementHandlerAgentAnimationDriven {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_MovementHandlerAgentAnimationDriven(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_MovementHandlerAgentAnimationDriven(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x140281c10
namespace ns_MovementVector_ctor {
// addr: 0x140281c10
// src: reasoned name

struct V3_140281c10
{
    float x;
    float y;
    float z;
};

struct S140281c10
{
    float ex;
    float ey;
    float ez;
    char pad0[4];
    float speed;
};

S140281c10* MovementVector_ctor(S140281c10* self, int type, const V3_140281c10* v, float speed)
{
    self->speed = speed;
    switch (type)
    {
    case 0:
        self->ex = v->x;
        self->ey = v->y;
        self->ez = v->z;
        break;
    case 1:
        {
            __m128 vy = _mm_load_ss(&v->y);
            __m128 vx = _mm_load_ss(&v->x);
            __m128 q = _mm_sqrt_ps(_mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy)));
            self->ex = -atan2f(v->z, q.m128_f32[0]);
            self->ey = 0.0f;
            self->ez = atan2f(_mm_cvtss_f32(vx), _mm_cvtss_f32(vy));
        }
        break;
    }
    return self;
}
}   // namespace ns_MovementVector_ctor

// @f4 0x140281cb0
namespace ns_MovementHandlerAgentAnimationDriven_StateData_ctor {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

Object* MovementHandlerAgentAnimationDriven_StateData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->f4 = NiPoint3_ZERO_2;
	apThis->f8 = NiPoint3_ZERO_y;
	apThis->fc = NiPoint3_ZERO_z;
	apThis->f10 = NiPoint3_ZERO_2;
	apThis->f14 = NiPoint3_ZERO_y;
	apThis->f18 = NiPoint3_ZERO_z;
	apThis->f1c = NiPoint3_ZERO_2;
	apThis->f20 = NiPoint3_ZERO_y;
	apThis->f24 = NiPoint3_ZERO_z;
	apThis->f28 = NiPoint3_ZERO_2;
	float v0 = NiPoint3_ZERO_y;
	apThis->f2c = v0;
	apThis->f30 = NiPoint3_ZERO_z;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_StateData_ctor

// @f4 0x140281d60
namespace ns_AutoRegisterCreator_dtor_MovementHandlerAgentAnimationDriven {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281d70
namespace ns_AutoRegisterFactory_dtor_MovementHandlerAgentAnimationDriven {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281d80
namespace ns_AutoRegisterMovementAgentCreator_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_dtor

// @f4 0x140281d90
namespace ns_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_dtor

// @f4 0x140281da0
namespace ns_BSTFactoryManager_dtor_MovementHandlerAgentAnimationDriven {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(void*);

void BSTFactoryManager_dtor_MovementHandlerAgentAnimationDriven(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281db0
namespace ns_BSTHashMap_dtor_MovementHandlerAgentAnimationDriven {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(void*);

void BSTHashMap_dtor_MovementHandlerAgentAnimationDriven(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281dc0
namespace ns_BSTHashMapBase_dtor_MovementHandlerAgentAnimationDriven {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(void*);

void BSTHashMapBase_dtor_MovementHandlerAgentAnimationDriven(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281dd0
namespace ns_BSTScatterTable_dtor_MovementHandlerAgentAnimationDriven {
void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven();

void BSTScatterTable_dtor_MovementHandlerAgentAnimationDriven(void)
{
    BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven();
    return;
}
}   // namespace ns_BSTScatterTable_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281de0
namespace ns_BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven {
struct BSFixedString {
    ~BSFixedString();
};

struct ScatterEntry {
    BSFixedString key;
    uint64_t val;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_MovementAgent(ScatterEntry* a_entry, uint64_t* a_val);

struct Pad64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Pad512 {
    Pad64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    Pad512 p10;
    Pad512 p210;
    Pad512 p410;
    uint64_t p610;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven();
};

void ScatterTable::BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven() {
    ScatterEntry* cur = entries;
    if (cur != nullptr) {
        uint32_t n = capacity;
        while (n != 0) {
            --n;
            if (cur->next != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_MovementAgent(cur, &cur->val);
                cur->next = nullptr;
                cur->key.~BSFixedString();
            }
            ++cur;
        }
        capacity = 0;
        freeCount = 0;
        entries = nullptr;
        unk0c = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281f20
namespace ns_MovementHandlerAgentAnimationDriven_vector_deleting_dtor {
struct MovementHandlerAgentAnimationDrivenPrimaryBase {
    virtual ~MovementHandlerAgentAnimationDrivenPrimaryBase();
    char pad[0x10];
};

struct MovementHandlerAgentAnimationDrivenSecondaryBase {
    virtual ~MovementHandlerAgentAnimationDrivenSecondaryBase();
};

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgentAnimationDrivenPrimaryBase, public MovementHandlerAgentAnimationDrivenSecondaryBase {
public:
    // src: RTTI 0x140281f20
    virtual ~MovementHandlerAgentAnimationDriven();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementHandlerAgentAnimationDriven>();
}   // namespace ns_MovementHandlerAgentAnimationDriven_vector_deleting_dtor

// @f4 0x140281f30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
class MovementAgent;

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
//   AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281f80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
class MovementAgent;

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
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281fd0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_MovementAgent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_MovementAgent_vftable;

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
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140282020
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
class MovementAgent;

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

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140282070
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x1402820d0
namespace ns_IBSTCreator_MovementAgent_scalar_deleting_dtor {
class MovementAgent;

// Interface of a factory that creates products of one type.
template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Deleting destructor of the movement-agent creator interface.
IBSTCreator<MovementAgent>* IBSTCreator_MovementAgent_scalar_deleting_dtor(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_MovementAgent_scalar_deleting_dtor

// @f4 0x140282120
namespace ns_MovementHandlerAgentAnimationDriven_scalar_deleting_dtor {
extern "C" void MovementHandlerAgent_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" char MovementHandlerAgentAnimationDriven_vftable[];
extern "C" char MovementHandlerAgentAnimationDriven_vftable_2[];
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

struct MovementHandlerAgentAnimationDriven {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

extern "C" MovementHandlerAgentAnimationDriven* MovementHandlerAgentAnimationDriven_scalar_deleting_dtor(MovementHandlerAgentAnimationDriven* self, uint32_t flags)
{
    void* vt0 = MovementHandlerAgentAnimationDriven_vftable;
    uint32_t f = flags;
    void* vt18 = MovementHandlerAgentAnimationDriven_vftable_2;
    MovementHandlerAgentAnimationDriven* obj = self;
    self->vtable0 = vt0;
    self->vtable18 = vt18;
    if (self->unk58 != nullptr) {
        self->unk58 = nullptr;
    }
    MovementHandlerAgent_dtor(self);
    if (f & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence ? (void*)&MemoryManager_Instance_uiinitFence : (void*)&MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_scalar_deleting_dtor

// @f4 0x1402821c0
namespace ns_BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_MovementHandlerAgentAnimationDriven

// @f4 0x1402822b0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentAnimationDriven {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentAnimationDriven(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentAnimationDriven
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1402822d0
namespace ns_BSTScatterTableKernel_DestructEntry_MovementHandlerAgentAnimationDriven {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_MovementHandlerAgentAnimationDriven();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_MovementHandlerAgentAnimationDriven()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_MovementHandlerAgentAnimationDriven

// @f4 0x1402822e0
namespace ns_MovementVector_GetDirection {
void MovementUtils_ComputeDirectionFromEulerAngles();

void MovementVector_GetDirection(void)
{
    MovementUtils_ComputeDirectionFromEulerAngles();
    return;
}
}   // namespace ns_MovementVector_GetDirection

// @f4 0x1402822f0
namespace ns_BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementAgentEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementAgent>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementAgentEntry* BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(BSFixedStringIBSTCreatorMovementAgentEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementAgentEntry* BSFixedStringIBSTCreatorMovementAgentEntryKernel::BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(BSFixedStringIBSTCreatorMovementAgentEntry* entries)
{
    BSFixedStringIBSTCreatorMovementAgentEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven

// @f4 0x1402823b0
namespace ns_MovementVector_MakeVector {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementUtils_ComputeDirectionFromEulerAngles();

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Scaler {
    char unk00[0x10];
    float scale;
};

void MovementVector_MakeVector(Scaler* scaler, Vector3* vector)
{
    if (!(0.0f >= scaler->scale))
    {
        MovementUtils_ComputeDirectionFromEulerAngles();
        float s = scaler->scale;
        vector->x *= s;
        vector->y *= s;
        vector->z *= s;
    }
    else
    {
        vector->x = NiPoint3_ZERO_2;
        vector->y = NiPoint3_ZERO_y;
        vector->z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_MovementVector_MakeVector

// @f4 0x140282440
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_MovementAgent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_MovementAgent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_MovementAgent

// @f4 0x140282450
namespace ns_IMovementMotionDrivenControl_QClassType {
// src: reasoned name

extern unsigned char IMovementMotionDrivenControl_TypeString[];

void* IMovementMotionDrivenControl_QClassType()
{
    return IMovementMotionDrivenControl_TypeString;
}
}   // namespace ns_IMovementMotionDrivenControl_QClassType

// @f4 0x140282460
namespace ns_MovementVector_QEulerAngles {
// Returns the object itself.
void* MovementVector_QEulerAngles(void* self) { return self; }
}   // namespace ns_MovementVector_QEulerAngles

// @f4 0x140282470
namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven {
// src: PC_PDB_2019 0x140282470
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MovementAgent;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_55;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_55), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_5;
extern uint32_t BSTSingletonImplicit_local_static_guard_9;
extern FactoryInstance BSTSingletonImplicit_instance_5;
void atexit_BSTSingletonImplicit_instance_MovementHandlerAgentAnimationDriven();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_5;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_5, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_5;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_9 & 1))
    {
        BSTSingletonImplicit_local_static_guard_9 |= 1;
        new (&BSTSingletonImplicit_instance_5) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_MovementHandlerAgentAnimationDriven);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_5 = 2;
    }
    return BSTSingletonImplicit_instance_5;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven

// @f4 0x1402825d0
namespace ns_BSPathingStream_Trait_NiPoint3_Read {
struct VTable {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object {
    VTable* vtable;
};

extern "C" bool BSPathingStream_Trait_NiPoint3_Read(Object* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_NiPoint3_Read

// @f4 0x140282610
namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_MovementAgent {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_MovementAgent(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_MovementAgent(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&member, first, &second);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_MovementAgent

// @f4 0x140282630
namespace ns_BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven {
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven

// @f4 0x1402826f0
namespace ns_BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementHandlerAgentAnimationDriven(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven_2

// @f4 0x140282840
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent {
struct MovementAgent;
struct BSFixedString;
struct IBSTCreator;
struct NoOpPreviousValueFunctor
{
    uint8_t unused;
};

struct BSTScatterTableBase_282840
{
    uint8_t pad0[0x618];
    void* entries;
};

extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, const void* key, unsigned int seed);
extern "C" bool BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(void* table, void* entries, unsigned int hash, const void* key,
                              const void* value, NoOpPreviousValueFunctor* functor);
extern "C" void BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(void* table);

// src: PC_PDB_2019 0x140282840
void BSTScatterTableBase_282840_SetAtImpl(BSTScatterTableBase_282840* table, const BSFixedString* key,
                                          IBSTCreator const* const* value)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashOut, *(const void**)key, 0);
    unsigned int hash = hashOut;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(table, table->entries, hash, key, value, &functor)) {
        do {
            BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(table);
        } while (!BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(table, table->entries, hash, key, value, &functor));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent

// @f4 0x1402828d0
namespace ns_MovementVector_SetDirection {
// src: PC_PDB_2019 layout of MovementVector
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x1402828d0
class MovementVector
{
public:
    void SetDirection(const NiPoint3& arDirection);

private:
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1402828d0
void MovementVector::SetDirection(const NiPoint3& arDirection)
{
    // Q14: Save the horizontal components in this order before computing the angles.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const __m128 xSquared = _mm_mul_ss(x, x);
    const __m128 ySquared = _mm_mul_ss(y, y);
    const float horizontalLength = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(xSquared, ySquared)));
    const float pitch = -atan2f(arDirection.z, horizontalLength);
    EulerAngles.y = 0.0f;
    EulerAngles.x = pitch;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace ns_MovementVector_SetDirection

// @f4 0x140282940
namespace ns_MovementVector_SetDirectionAndSpeed_NiPoint3 {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x140282940
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed) {
    const __m128 vx = _mm_load_ss(&arDirectionAndSpeed.x);
    const __m128 vy = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 vz = _mm_load_ss(&arDirectionAndSpeed.z);
    const __m128 planarSquared = _mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy));
    fSpeed = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(planarSquared, _mm_mul_ss(vz, vz))));

    // Q14: Read y before x and keep the horizontal length in a scalar temporary.
    const __m128 y = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 x = _mm_load_ss(&arDirectionAndSpeed.x);
    const float z = arDirectionAndSpeed.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace ns_MovementVector_SetDirectionAndSpeed_NiPoint3

// @f4 0x140282a50
namespace ns_BSPathingStream_Trait_NiPoint3_Write {
struct Vector3
{
    float x;
    float y;
    float z;
};

class FloatWriter
{
public:
    virtual ~FloatWriter();
    virtual void WriteFloat(float value);
};

bool BSPathingStream_Trait_NiPoint3_Write(FloatWriter* writer, const Vector3& vector)
{
    writer->WriteFloat(vector.x);
    writer->WriteFloat(vector.y);
    writer->WriteFloat(vector.z);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_NiPoint3_Write
