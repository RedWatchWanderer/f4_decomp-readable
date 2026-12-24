// Functions of shared/ai/BGSProcedureFlightGrab in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d8760
namespace ns_BGSProcedureFlightGrab_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFlightGrab_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_3763db3e_ctor

// @f4 0x1406d8780
namespace ns_BGSProcedureFlightGrab_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFlightGrab_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureFlightGrab_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_3763db3e_operator_call

// @f4 0x1406d87c0
namespace ns_BGSProcedureFlightGrab_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFlightGrab_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_3917b636_ctor

// @f4 0x1406d87d0
namespace ns_BGSProcedureFlightGrab_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_3917b636_operator_call

// @f4 0x1406d8820
namespace ns_BGSProcedureFlightGrab_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureFlightGrab_lambda_4b841932_operator_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_4b841932_operator_call

// @f4 0x1406d8870
namespace ns_BGSProcedureFlightGrab_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFlightGrab@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrab {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureFlightGrab::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureFlightGrab_GetNumParamsExpected

// @f4 0x1406d8880
namespace ns_BGSProcedureFlightGrab_InitActorLocation {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m1f; // +0x1f
    unsigned char m20; // +0x20
};

struct Object2
{
    Object5* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object8* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0xd0];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
};

struct Object5
{
    Object7* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x97];
    void* mb8; // +0xb8
};

struct Object7
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf105();
    virtual void vf104();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf152();
    virtual void vf151();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf185();
    virtual void vf184();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual float vf199();
};

struct Object8
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj40
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};


extern void* TaskQueueInterface_pInstance;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_MoveRefToNewSpace(void*, void*, void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* BGSProcedureFlightGrab_UpdateExecState(void*, Object2*, Object*);
void* TaskQueueInterface_QueueActorSetPosition(void*, void*, void*, void*, float, unsigned char, unsigned char);
void* Actor_StartFlight(void*, int);

void BGSProcedureFlightGrab_InitActorLocation(void* apArg1, Object2* apArg2, Object* apArg3)
{
    Object4* tmp;
    StackObj40 tmp2;
    if (apArg3->m1f != 0)
    {
        apArg3->m20 = 0;
        return;
    }
    Object3* value = apArg2->m8;
    BGSProcedureFlightGrab_UpdateExecState(apArg1, apArg2, apArg3);
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&value->m8, &tmp);
    unsigned __int64 value23 = (unsigned __int64)apArg2;
    void* value24 = tmp;
    if (tmp != 0)
    {
        Object7* value5 = apArg2->m0->m0;
        Object6* value8 = (Object6*)tmp;
        tmp2.m0 = tmp->md0;
        tmp2.m4 = tmp->md4;
        tmp2.m8 = tmp->md8 + 1e+03f;

        TESObjectREFR_SetLocationOnReference(value5, &tmp2);
        void* value10 = value8->mb8;
        void* result4 = TESObjectREFR_GetWorldSpace(value8);
        void* value12 = TaskQueueInterface_pInstance;
        float result5 = value5->vf199();
        TaskQueueInterface_QueueActorSetPosition(value12, value5, value10, &tmp2, result5, 0, 0);
        Actor_StartFlight(value5, 2);
        TESObjectREFR_MoveRefToNewSpace(value5, value10, result4);
        union { Object6* value19; unsigned char pad_1[4]; }; value19 = value8;
        if (value->m10 != 0)
        {
            Object8* value17 = value->m10;
            value->m10 = 0;
            if (_InterlockedDecrement((long*)&value17->m8) == 0)
            {
                value17->vf0(-1 + 2);
            }
            value19 = (Object6*)tmp;
        }
        Object9* sub = (Object9*)&value19->m20;
        long result10 = _InterlockedDecrement((long*)&sub->m8);
        if (((result10) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value23 = result10;
        value24 = value19;
    }
}
}   // namespace ns_BGSProcedureFlightGrab_InitActorLocation

// @f4 0x1406d8a10
namespace ns_BGSProcedureFlightGrab_InitActorAnimPose {
extern "C" {
    bool Actor_DoesFly(void* param1);
}

void BGSProcedureFlightGrab_InitActorAnimPose(void* param1, void** param2) {
    void* arg_rax_ptr = *param2;
    void* arg_rbx_ptr = param2;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (Actor_DoesFly(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}
}   // namespace ns_BGSProcedureFlightGrab_InitActorAnimPose

// @f4 0x1406d8a40
namespace ns_BGSProcedureFlightGrab_Process {
struct BGSProcedureFlightGrab_Process_Data
{
    uint8_t unk00[0x2c];
    int32_t state; // 0x2c
};

struct BGSProcedureFlightGrab_Process_Object;
void BGSProcedureFlightGrab_ProcessHigh(BGSProcedureFlightGrab_Process_Object* object, BGSProcedureFlightGrab_Process_Data** data);
void BGSProcedureFlightGrab_ProcessLow(BGSProcedureFlightGrab_Process_Object* object, BGSProcedureFlightGrab_Process_Data** data);

// Reasoned: dispatches on the data's state: 0-1 and 2-3.
struct BGSProcedureFlightGrab_Process_Object
{
    void BGSProcedureFlightGrab_Process(BGSProcedureFlightGrab_Process_Data** data);
};

void BGSProcedureFlightGrab_Process_Object::BGSProcedureFlightGrab_Process(BGSProcedureFlightGrab_Process_Data** data)
{
    switch ((*data)->state)
    {
    case 0:
    case 1:
        BGSProcedureFlightGrab_ProcessHigh(this, data);
        break;
    case 2:
    case 3:
        BGSProcedureFlightGrab_ProcessLow(this, data);
        break;
    }
}
}   // namespace ns_BGSProcedureFlightGrab_Process

// @f4 0x1406d8a70
namespace ns_BGSProcedureFlightGrab_InitSDM {
class BGSProcedureFlightGrab; // src: RTTI
class IProcedure;             // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>   ProcedureFlightGrabCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFlightGrab;
extern "C" uint32_t      S17_BGSProcedureFlightGrab;
extern "C" void          atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab();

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

void RegisterProcedureFlightGrabFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes.Assign( "FlightGrab" );

    if ( ( S17_BGSProcedureFlightGrab & 1 ) == 0 )
    {
        S17_BGSProcedureFlightGrab |= 1;
        void* self = new ( &autoRegBGSProcedureFlightGrab )
            AutoRegisterFactory<ProcedureFlightGrabCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFlightGrab )
            AutoRegisterCreator<BGSProcedureFlightGrab, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab );
    }
}
}   // namespace ns_BGSProcedureFlightGrab_InitSDM

// @f4 0x1406d9550
namespace ns_BGSProcedureFlightGrabExecState_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* BGSProcedureFlightGrabExecState_vftable[];

Object* BGSProcedureFlightGrabExecState_ctor(Object* apThis)
{
	apThis->pVtable = BGSProcedureFlightGrabExecState_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_ctor

// @f4 0x1406d9580
namespace ns_BGSProcedureFlightGrabExecState_dtor {
extern "C" void* BGSProcedureFlightGrabExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;

struct RefCounted {
    virtual void Release(uint32_t flags);
    long refCount;
};

struct Obj {
    void* vtable;
    uint64_t unk08;
    RefCounted* ref;
};

extern "C" void BGSProcedureFlightGrabExecState_dtor(Obj* self)
{
    self->vtable = &BGSProcedureFlightGrabExecState_vftable;
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_dtor

// @f4 0x1406d95d0
namespace ns_BGSProcedureFlightGrabExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureFlightGrabExecState_RecycleChildren

// @f4 0x1406d95e0
namespace ns_BGSProcedureFlightGrabExecState_CleanUp {
extern "C" void Actor_StartFlight(void* self, int mode);

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BGSProcedureFlightGrabExecState_CleanUp(Cls* self, void** arg)
{
    if (self->unk18 != 0 || self->unk19 != 0) {
        void* obj = *arg;
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (rax != nullptr) {
            self->unk18 = 0;
            self->unk19 = 0;
            Actor_StartFlight(*arg, 2);
        }
    }
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        self->unk10 = nullptr;
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ptr, 1);
        }
    }
}
}   // namespace ns_BGSProcedureFlightGrabExecState_CleanUp

// @f4 0x1406d9660
namespace ns_BGSProcedureFlightGrabExecState_SaveGame {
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

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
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

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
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

// src: PC_PDB_2019 (BGSProcedureFlightGrabExecState)
class BGSProcedureFlightGrabExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    ObjectRefHandle hTarget;                                // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 10
    bool bInitInFlight;                                     // 18
    bool bGrabStarted;                                      // 19
};

// src: PC_PDB_2019 0x1406d9660
void BGSProcedureFlightGrabExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bInitInFlight);
    apSaveGameBuffer->Write(bGrabStarted);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureFlightGrabExecState_SaveGame

// @f4 0x1406d9790
namespace ns_BGSProcedureFlightGrabExecState_LoadGame {
struct RefObject
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Stream;

struct Reader
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual void ReadObject(RefObject** out);     // slot 13 (+0x68)
};

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Stream* stream, void* dest) throw();
void PathingStreamLoadGame_ctor(void* reader, Stream* stream) throw();
void PathingStreamLoadGame_dtor(void* reader) throw();
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* dest, uint32_t a, uint32_t b) throw();

class BGSProcedureFlightGrabExecState
{
public:
    void LoadGame(Stream* stream) throw();

    uint8_t pad00[8];
    uint8_t base[8];                // 0x08
    RefObject* object;    // 0x10
    bool flagA;                     // 0x18
    bool flagB;                     // 0x19
};

void BGSProcedureFlightGrabExecState::LoadGame(Stream* stream) throw()
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, base);
    uint64_t storage[2];
    Reader* reader = (Reader*)storage;
    PathingStreamLoadGame_ctor(storage, stream);
    RefObject* loaded = 0;
    reader->ReadObject(&loaded);
    RefObject* p = loaded;
    RefObject* old = object;
    if (p != old)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
    }
    BGSLoadGameBuffer_LoadDataEndian(stream, &flagA, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(stream, &flagB, 1, 1);
    RefObject* last = loaded;
    if (last && _InterlockedDecrement(&last->refCount) == 0)
        last->Delete(1);
    PathingStreamLoadGame_dtor(storage);
}
}   // namespace ns_BGSProcedureFlightGrabExecState_LoadGame

// @f4 0x1406d9870
namespace ns_BGSProcedureFlightGrabExecState_InitLoadGame {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::InitLoadGame()
{
}
}   // namespace ns_BGSProcedureFlightGrabExecState_InitLoadGame

// @f4 0x1406d9880
namespace ns_BGSProcedureFlightGrab_lambda_8e906526_ctor {
void* BGSProcedureFlightGrab_lambda_8e906526_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSProcedureFlightGrab_lambda_8e906526_ctor

// @f4 0x1406d9890
namespace ns_BGSProcedureFlightGrab_lambda_8e906526_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlightGrab_lambda_8e906526_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_8e906526_operator_call

// @f4 0x1406d98c0
namespace ns_BGSProcedureFlightGrab_lambda_2460296e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlightGrab_lambda_2460296e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_2460296e_operator_call

// @f4 0x1406d98f0
namespace ns_BGSProcedureFlightGrab_lambda_769b800b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_769b800b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_769b800b_operator_call

// @f4 0x1406d9970
namespace ns_BGSProcedureFlightGrab_lambda_71224f94_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_71224f94_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_71224f94_operator_call

// @f4 0x1406d9a20
namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFlightGrab_lambda_dc1428d4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_operator_call

// @f4 0x1406d9a40
namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl

// @f4 0x1406d9a90
namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlightGrab_lambda_bc558ebe_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_operator_call

// @f4 0x1406d9ae0
namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl

// @f4 0x1406d9b60
namespace ns_BGSProcedureFlightGrab_lambda_31664758_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFlightGrab_lambda_31664758_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_31664758_operator_call

// @f4 0x1406d9ba0
namespace ns_BGSProcedureFlightGrab_lambda_c883d716_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFlightGrab_lambda_c883d716_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_c883d716_operator_call

// @f4 0x1406d9be0
namespace ns_BGSProcedureFlightGrab_lambda_1a938e01_operator_call {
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
int BGSProcedureFlightGrab_lambda_1a938e01_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_1a938e01_operator_call

// @f4 0x1406d9c30
namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly

// @f4 0x1406d9c70
namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyAction {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_PathingRequestFlyAction(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyAction

// @f4 0x1406d9cb0
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlightGrab {
// vtables of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, ...> and
// AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
extern const void* const AutoRegisterCreator_vftable_BGSProcedureFlightGrab;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<...>> (constructor): registers the
// creator under its name with the procedure factory manager.
const void** AutoRegisterCreator_BGSProcedureFlightGrab(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureFlightGrab;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlightGrab

// @f4 0x1406d9d00
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlightGrab {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFlightGrab;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFlightGrab(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlightGrab

// @f4 0x1406d9d50
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_ctor

// @f4 0x1406d9e00
namespace ns_BGSProcedureFlightGrab_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlightGrab)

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
class BGSProcedureFlightGrab : public BGSProcedureBase
{
public:
    BGSProcedureFlightGrab();
};

BGSProcedureFlightGrab::BGSProcedureFlightGrab()
{
}
}   // namespace ns_BGSProcedureFlightGrab_ctor

// @f4 0x1406d9f10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab {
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
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab

// @f4 0x1406d9f60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab

// @f4 0x1406d9fb0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes

// @f4 0x1406da010
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState

// @f4 0x1406da060
namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlightGrab_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_scalar_deleting_dtor

// @f4 0x1406da0b0
namespace ns_BGSProcedureFlightGrab_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFlightGrab, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFlightGrab
{
public:
	virtual ~BGSProcedureFlightGrab() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFlightGrab_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureFlightGrab::BGSProcedureFlightGrab_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureFlightGrab::~BGSProcedureFlightGrab();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureFlightGrab_scalar_deleting_dtor

// @f4 0x1406da110
namespace ns_BGSProcedureFlightGrabExecState_scalar_deleting_dtor {
extern "C" {
    extern uint64_t BGSProcedureFlightGrabExecState_vftable;
    extern uint64_t IProcedureTreeExecState_vftable;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
}

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct BGSProcedureFlightGrabExecState {
    void** vtable;
    uint64_t unk08;
    RefCounted* unk10;
};

extern "C" BGSProcedureFlightGrabExecState* BGSProcedureFlightGrabExecState_scalar_deleting_dtor(BGSProcedureFlightGrabExecState* self, uint32_t flags)
{
    self->vtable = (void**)&BGSProcedureFlightGrabExecState_vftable;
    RefCounted* obj = self->unk10;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*Dtor)(RefCounted*, int);
            Dtor dtor = reinterpret_cast<Dtor>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    self->vtable = (void**)&IProcedureTreeExecState_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_scalar_deleting_dtor

// @f4 0x1406da250
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406da270
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes(const void*, uint32_t index)
{
    return kProcedureFlightGrabParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes

// @f4 0x1406da290
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes(const void*, uint32_t index)
{
    return kProcedureFlightGrabParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes

// @f4 0x1406da2b0
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFlightGrabParamTypes {
extern "C" {
    extern void* kProcedureFlightGrabParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureFlightGrabParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureFlightGrabParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFlightGrabParamTypes

// @f4 0x1406da2d0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFlightGrabParamTypes_0_pTypeCheck.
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

extern Entry kProcedureFlightGrabParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes(uint32_t a_index)
{
    kProcedureFlightGrabParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes

// @f4 0x1406da2f0
namespace ns_BGSVisitProceduresInitActorLocation_QLookingForSafePos {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t unk1F;
};

unsigned int BGSVisitProceduresInitActorLocation_QLookingForSafePos(UnkObject* self) {
    return self->unk1F;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_QLookingForSafePos

// @f4 0x1406da300
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QType

// @f4 0x1406da310
namespace ns_BGSTypedItem_QType_BGSProcedureFlightGrabExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;

class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureFlightGrabExecState

// @f4 0x1406da320
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS

// @f4 0x1406da330
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release

// @f4 0x1406da350
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release

// @f4 0x1406da370
namespace ns_PathingRequestFlyAction_SetActionType {
struct Obj {
    char m_pad[0x160];
    int m_value;
};

void PathingRequestFlyAction_SetActionType(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_PathingRequestFlyAction_SetActionType

// @f4 0x1406da380
namespace ns_BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos {
struct Object
{
    uint8_t unk00[0x20];
    uint8_t value; // 0x20
};

// Sets the 8-bit field at offset 0x20.
void BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos(Object* object, uint8_t value)
{
    object->value = value;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos

// @f4 0x1406da390
namespace ns_PathingRequestFlyAction_SetDisableCollisionChecks {
struct Obj {
    char m_pad[0x190];
    unsigned char m_value;
};

void PathingRequestFlyAction_SetDisableCollisionChecks(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestFlyAction_SetDisableCollisionChecks

// @f4 0x1406da3a0
namespace ns_PathingRequestFly_SetRef {
struct Object
{
    void PathingRequestFly_SetRef(const uint32_t& value);

    uint8_t unk00[0x140];
    uint32_t value; // 0x140
};

// Sets the value.
void Object::PathingRequestFly_SetRef(const uint32_t& value)
{
    this->value = value;
}
}   // namespace ns_PathingRequestFly_SetRef

// @f4 0x1406da3b0
namespace ns_PathingRequestFlyAction_SetTarget {
struct Object
{
    void PathingRequestFlyAction_SetTarget(const uint32_t& value);

    uint8_t unk00[0x164];
    uint32_t value; // 0x164
};

// Sets the value.
void Object::PathingRequestFlyAction_SetTarget(const uint32_t& value)
{
    this->value = value;
}
}   // namespace ns_PathingRequestFlyAction_SetTarget

// @f4 0x142a5aa70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab

// @f4 0x142a5aaa0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFlightGrab {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFlightGrab(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFlightGrab

// @f4 0x142a5aab0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab

// @f4 0x142a5aac0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab

// @f4 0x142a5aad0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab

// @f4 0x142a5aae0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab

// @f4 0x142a5aaf0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab

// @f4 0x142a5ab10
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab

// @f4 0x142a5ab30
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5ab50
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab

// @f4 0x142a5ab70
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab

// @f4 0x142a5ab90
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5abb0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab

// @f4 0x142a5abd0
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5abf0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac10
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab

// @f4 0x142a5ac30
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac50
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5ac70
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac90
namespace ns_init_DEG_15_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float real_41700000;
extern float DEG_15_BGSProcedureFlightGrab;

void init_DEG_15_BGSProcedureFlightGrab()
{
	DEG_15_BGSProcedureFlightGrab = real_41700000 * DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_DEG_15_BGSProcedureFlightGrab

// @f4 0x142a5acb0
namespace ns_init_DEG_1_BGSProcedureFlightGrab {
extern float DEG_TO_RAD_BGSProcedureFlightGrab;
extern float DEG_1_BGSProcedureFlightGrab;

void init_DEG_1_BGSProcedureFlightGrab()
{
    DEG_1_BGSProcedureFlightGrab = DEG_TO_RAD_BGSProcedureFlightGrab;
}
}   // namespace ns_init_DEG_1_BGSProcedureFlightGrab

// @f4 0x142a5acd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFlightGrab {
extern unsigned char EmptyIdentifierSC_BGSProcedureFlightGrab[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFlightGrab()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFlightGrab, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFlightGrab

// @f4 0x142a5ace0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab {
extern float fHk2BSScaleSC_BGSProcedureFlightGrab;
extern float fBS2HkScaleSC_BGSProcedureFlightGrab;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab()
{
    fBS2HkScaleSC_BGSProcedureFlightGrab = 1.0f / fHk2BSScaleSC_BGSProcedureFlightGrab;
    return 1.0f / fHk2BSScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab

// @f4 0x142a5ad00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab {
extern float DEG_15_BGSProcedureFlightGrab;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab = DEG_15_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab

// @f4 0x142a5ad20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab {
extern float DEG_15_BGSProcedureFlightGrab;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab = DEG_15_BGSProcedureFlightGrab;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab

// @f4 0x142a5ad40
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float fSmallAngleS_BGSProcedureFlightGrab;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab()
{
    fSmallAngleS_BGSProcedureFlightGrab = DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab

// @f4 0x142a5ad60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float fSmallAngleSpeedS_BGSProcedureFlightGrab;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab()
{
    fSmallAngleSpeedS_BGSProcedureFlightGrab = DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab

// @f4 0x142a5ad80
namespace ns_init_kProcedureFlightGrabParamTypes {
int atexit_atonexit(void (*func)());

struct PackageDataTypeCheck
{
    const void* const* vtable;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern const void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern const void* BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

extern PackageDataTypeCheck* kProcedureFlightGrabParamTypes_0_pTypeCheck;
extern bool kProcedureFlightGrabParamTypes_0_bRequired;
extern const char* kProcedureFlightGrabParamTypes_1_pParamName;
extern PackageDataTypeCheck* kProcedureFlightGrabParamTypes_1_pTypeCheck;
extern bool kProcedureFlightGrabParamTypes_1_bRequired;

void init_kProcedureFlightGrabParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance.vtable = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureFlightGrabParamTypes_0_bRequired = true;
    kProcedureFlightGrabParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureFlightGrabParamTypes_1_pParamName = "DisableCollisionChecks";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFlightGrabParamTypes_1_bRequired = true;
    kProcedureFlightGrabParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureFlightGrabParamTypes

// @f4 0x142a5ae20
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab {
extern float fBS2HkScaleSC_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureFlightGrab;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab()
{
	vBS2HkScaleSC_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab

// @f4 0x142a5ae50
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab {
extern float fHk2BSScaleSC_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureFlightGrab;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab()
{
	vHk2BSScaleSC_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab

// @f4 0x142bb9fa0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab

// @f4 0x142bba000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab

// @f4 0x142bba010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab

// @f4 0x142bba020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab

// @f4 0x142bba030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab

// @f4 0x142bba040
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab

// @f4 0x142bba050
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab

// @f4 0x142bba060
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba070
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab

// @f4 0x142bba080
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab

// @f4 0x142bba090
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba0a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab

// @f4 0x142bba0b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba0c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab

// @f4 0x142bba0d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab

// @f4 0x142bba0e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab

// @f4 0x142bba0f0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba100
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab

// @f4 0x142bba110
namespace ns_atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFlightGrab;

void atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab()
{
    autoRegBGSProcedureFlightGrab = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab
