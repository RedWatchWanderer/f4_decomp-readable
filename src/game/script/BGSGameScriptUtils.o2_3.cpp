// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>
#include "NiPoint3.h"

// @f4 0x141358bb0
namespace ns_lambda_3763db3e_ctor_BGSGameScriptUtils {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSGameScriptUtils(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSGameScriptUtils

// @f4 0x141358bd0
namespace ns_lambda_3763db3e_operator_call_BGSGameScriptUtils {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_operator_call_BGSGameScriptUtils(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSGameScriptUtils

// @f4 0x141358c10
namespace ns_hkMath_quadReciprocal_BGSGameScriptUtils {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_BGSGameScriptUtils(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_BGSGameScriptUtils

// @f4 0x141358c30
namespace ns_lambda_3917b636_ctor_BGSGameScriptUtils {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_BGSGameScriptUtils(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_BGSGameScriptUtils

// @f4 0x141358c40
namespace ns_lambda_3917b636_operator_call_BGSGameScriptUtils {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSGameScriptUtils(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSGameScriptUtils

// @f4 0x141358c90
namespace ns_lambda_4b841932_operator_call_BGSGameScriptUtils {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSGameScriptUtils(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSGameScriptUtils

// @f4 0x141358ce0
namespace ns_lambda_54585f80_operator_call {
// An object visited by lambda_54585f80_operator_call; slot 6 is the action applied to it.
struct VisitedObject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Apply();
};

// Visitor callback: apply slot 6 to `object` when there is one; always continue (returns 1).
int32_t lambda_54585f80_operator_call(void* context, VisitedObject* object)
{
    if (object != NULL)
    {
        object->Apply();
    }
    return 1;
}
}   // namespace ns_lambda_54585f80_operator_call

// @f4 0x141358d10
namespace ns_lambda_54585f80_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_54585f80_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_54585f80_helper_func_cdecl

// @f4 0x141358d40
namespace ns_GameScript_SuspendedScript_Save {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript {
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long uiRefCount;       // 0x08
};
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pVM;     // 0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_45;

namespace GameScript {

struct SuspendedScript
{
    bool Save(BSStorage& arkStorage) const;

    unsigned int uiStackID;                 // 0x00
    BSScript::IVirtualMachine* pVM;         // 0x08
};

// src: PC_PDB_2019 0x141358d40
bool SuspendedScript::Save(BSStorage& arkStorage) const
{
    BSScript::IVirtualMachine* vm = 0;
    BSScript::IVirtualMachine* src = BSTSingletonSDMBase_pinstanceS_45->pVM;
    if (src)
    {
        vm = src;
        AtomicIncrement(&vm->uiRefCount);
    }
    bool result;
    if (vm == pVM)
    {
        if (arkStorage.Write(uiStackID) == BSStorageDefs::kNone)
            result = true;
        else
            result = false;
    }
    else
    {
        result = false;
    }
    if (vm && AtomicDecrement(&vm->uiRefCount) == 0)
        delete vm;
    return result;
}

}
}   // namespace ns_GameScript_SuspendedScript_Save

// @f4 0x141358e00
namespace ns_GameScript_SuspendedScript_Load {
extern "C" void* BSTSingletonSDMBase_pinstanceS_45;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    RefCounted* unk08;
};

struct Vtbl {
    void* unk00[4];
    int (*unk20)(void* self, int a, void* out);
};

extern "C" bool GameScript_SuspendedScript_Load(Cls* self, void* arg)
{
    void* rax = BSTSingletonSDMBase_pinstanceS_45;
    RefCounted* rcx = self->unk08;
    RefCounted* r8 = *reinterpret_cast<RefCounted**>(
        reinterpret_cast<uint8_t*>(rax) + 0xb0);
    if (r8 != rcx) {
        if (r8 != nullptr) {
            _InterlockedIncrement(&r8->refCount);
        }
        self->unk08 = r8;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                reinterpret_cast<void(*)(void*, int)>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(arg);
    uint32_t out;
    int edx = vtbl->unk20(arg, 4, &out);
    if (edx == 0) {
        self->unk00 = out;
    }
    return edx == 0;
}
}   // namespace ns_GameScript_SuspendedScript_Load

// @f4 0x141358e80
namespace ns_GameScript_SaveSuspendedScriptArray {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline bool WriteData(T aData)
	{
		BSStorageDefs::ErrorCode e;
		if (UseStreamBuffer && upStreamBuffer)
		{
			e = PrepareStreamBuffer(sizeof(T));
			if (e == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			e = Write(sizeof(T), &aData);
		return e == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned int size() const { return BSTArrayBase::size; }
	T* data() const { return (T*)A::data; }
};

namespace GameScript
{
	struct SuspendedScript
	{
		bool Save(BSStorage& arStorage) const;
		char pad[0x10];
	};

	struct It
	{
		const SuspendedScript* p;
		It(const SuspendedScript* a) : p(a) {}
		bool operator!=(const It& o) const { return p != o.p; }
		void operator++() { ++p; }
		const SuspendedScript& operator*() const { return *p; }
	};

	// src: PC_PDB_2019 0x141358e80
	bool SaveSuspendedScriptArray(BSStorage& arkStorage, BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator> const& akSuspendedScripts)
	{
		bool bResult = arkStorage.WriteData(akSuspendedScripts.size());
		if (bResult)
		{
			bool bOk = true;
			unsigned int n = akSuspendedScripts.size();
			const SuspendedScript* b = !n ? 0 : akSuspendedScripts.data();
			const SuspendedScript* e = !n ? 0 : akSuspendedScripts.data() + n;
			if (b != e)
			{
				bOk = true;
				do
				{
					if (!b->Save(arkStorage))
					{
						bOk = false;
						break;
					}
					++b;
				} while (b != e);
			}
			bResult = bOk;
		}
		return bResult;
	}
}
}   // namespace ns_GameScript_SaveSuspendedScriptArray

// @f4 0x14135c030
namespace ns_GameScript_GetPositionWithNode {
// src: PC_PDB_2019 0x14135c030
// GameScript::(anonymous)::GetPositionWithNode: the world position of a named node in a reference's 3D, or the
// reference's own position when the node name is empty or the node is not found.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    unsigned int QLength() const;

    void* pData;    // 00
};

// src: modding community (NiPoint3A: 16-byte aligned point)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3A& kPt) { _mm_store_ps(&x, _mm_load_ps(&kPt.x)); }
    NiPoint3A& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

// src: NetImmerse (NiTransform)
class NiTransform
{
public:
    float rotate[3][4];     // 00
    NiPoint3 translate;     // 30
    float scale;            // 3c
};

// src: NetImmerse (NiAVObject)
class NiAVObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);    // 2e

    char unk08[0x68];
    NiTransform world;  // 70
};

// src: PC_PDB_2019 (OBJ_REFR)
class OBJ_REFR
{
public:
    NiPoint3A angle;        // 00
    NiPoint3A location;     // 10
    void* objectReference;  // 20
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 8b

    char unk08[0xb8];
    OBJ_REFR data;  // c0
};

// Defined in an anonymous namespace inside GameScript in the original.
namespace GameScript {

    NiPoint3 GetPositionWithNode(const TESObjectREFR& aRefr, const BSFixedString& asNode)
    {
        NiPoint3A retVal = aRefr.data.location;
        if (asNode.QLength())
        {
            NiAVObject* p3D = aRefr.Get3D(false);
            if (p3D)
            {
                NiAVObject* pNode = p3D->GetObjectByName(asNode);
                if (pNode)
                    retVal = pNode->world.translate;
            }
        }
        return retVal;
    }

}
}   // namespace ns_GameScript_GetPositionWithNode

// @f4 0x14135c1d0
namespace ns_lambda_c5ed8583_operator_call {
struct Form
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

struct EventKey
{
    Form* form;       // 0x00
    uint16_t type;              // 0x08
};

class Sink
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Send(void* event, void* argument);   // 0x78
};

struct Manager
{
    char pad000[0x1e0];
    Sink sink;        // 0x1E0
};

extern Manager* BSTSingletonSDMBase_pinstanceS_45;

void* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t type, uint32_t formID);

// Builds the event for the key's type and form ID and sends it to the manager's sink with the argument.
void lambda_c5ed8583_operator_call(EventKey* key, void* argument)
{
    Sink* sink = &BSTSingletonSDMBase_pinstanceS_45->sink;
    uint32_t formID = key->form ? key->form->formID : 0;
    void* event = GameScript_HandlePolicy_GetHandleForInventoryID(key->type, formID);
    sink->Send(event, argument);
}
}   // namespace ns_lambda_c5ed8583_operator_call

// @f4 0x14135c320
namespace ns_lambda_669174e3_operator_call {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct Target_lambda_669174e3_operator_call {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void Apply(void* a, void* b);
};

struct Source_lambda_669174e3_operator_call {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual Target_lambda_669174e3_operator_call* GetTarget();
};

struct Owner_lambda_669174e3_operator_call {
    Source_lambda_669174e3_operator_call* source;  // +0x00
    void* value;                   // +0x08
};

void lambda_669174e3_operator_call(Owner_lambda_669174e3_operator_call* owner, void* arg)
{
    ContextSave context(0x12);
    Target_lambda_669174e3_operator_call* target = owner->source->GetTarget();
    target->Apply(owner->value, arg);
    context.Restore();
}
}   // namespace ns_lambda_669174e3_operator_call

// @f4 0x14135c3b0
namespace ns_lambda_3f05b228_operator_call {
// Describes a tracked quest for the debug display: formats "Quest <name> (<form id>) being tracked..." into a
// 1 KB stack string (BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF) and stores it in the given BSFixedString. Real names unknown.

extern const char string_2[];   // ""

// src: symbol map (BSFixedString assignment from a C string is bound)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A string with a 1 KB inline buffer for formatted text (name unknown).
struct DebugString
{
    DebugString() : text(0), length(0) {}
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...);   // printf into the buffer
    const char* c_str() const { return text ? text : string_2; }

    char buffer[0x400];   // 000
    char* text;           // 400
    uint32_t length;      // 408
};

class TESQuest
{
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetName() const;   // slot 58

    char unk08[0x14 - 0x08];
    uint32_t formID;   // 14
};

struct QuestTracker
{
    void Describe(BSFixedString& description);

    TESQuest* quest;   // 00
};

void QuestTracker::Describe(BSFixedString& description)
{
    DebugString text;
    TESQuest* trackedQuest = quest;
    uint32_t formID = trackedQuest->formID;
    text.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("Quest %s (%08X) being tracked...", trackedQuest->GetName(), formID);
    description = text.c_str();
}
}   // namespace ns_lambda_3f05b228_operator_call

// @f4 0x14135c440
namespace ns_lambda_336031de_operator_call {
extern const char string_2[]; // ""
extern const char string_1091[]; // the "%s (%08X)"-style form format

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	void* pData;
};

class FixedLengthMemoryManagementPol
{
public:
	char cBuffer[1024];
};

template <class T, unsigned int N, class Pol> class BSStringT : public Pol
{
public:
	BSStringT() : pString(0), uiLength(0) {}
	int SPrintF(const char* apFormat, ...);
	const T* c_str() const { return pString ? pString : string_2; }

	T* pString;
	unsigned int uiLength;
};

class TESForm
{
public:
	virtual void V00();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual void V05();
	virtual void V06();
	virtual void V07();
	virtual void V08();
	virtual void V09();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual const char* GetFormEditorID() const;

	char pad08[0x14 - 0x8];
	unsigned int uiFormID;
};

// The error carries the form it is about.
struct FormError
{
	TESForm* pForm;
};

// src: PC_PDB_2019 0x14135c440 (Game/Script/BGSGameScriptUtils.cpp); formats the form named in an error
void lambda_336031de_operator_call(const FormError& arError, BSFixedString& arText)
{
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
	TESForm* pForm = arError.pForm;
	const unsigned int uiFormID = pForm->uiFormID;
	buffer.SPrintF(string_1091, pForm->GetFormEditorID(), uiFormID);
	arText = buffer.c_str();
}
}   // namespace ns_lambda_336031de_operator_call

// @f4 0x14135c4d0
namespace ns_lambda_b3124df4_operator_call {
struct Name;

// A fixed text buffer with the formatted result.  src: reasoned name
struct TextBuffer {
    char data[0x400];
    const char* text;
    uint32_t length;
};

// src: string "Cannot convert ..."
extern const char string_1092[];
// The empty string.  src: reasoned name
extern const char string_2[];

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer* buffer, const char* format, const char* value);
void BSFixedString_operator_shl(Name* name, const char* text);

// Sets the name to the "cannot convert" warning for the given text.
void lambda_b3124df4_operator_call(const char* const* value, Name* name)
{
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_1092, *value);
    BSFixedString_operator_shl(name, buffer.text ? buffer.text : string_2);
}
}   // namespace ns_lambda_b3124df4_operator_call

// @f4 0x14135c540
namespace ns_lambda_02b7b793_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_2;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14135c540 {
    uint32_t id;

    bool lambda_02b7b793_operator_call(void* const* object);
};

bool Visitor14135c540::lambda_02b7b793_operator_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->handles, *object, id);
    }
    return false;
}
}   // namespace ns_lambda_02b7b793_operator_call

// @f4 0x14135c5c0
namespace ns_lambda_4d51ef46_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4d51ef46_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_4d51ef46_operator_call

// @f4 0x14135c630
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSScriptTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils

// @f4 0x14135ca90
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeDesc* BSScript_TypeInfo_ctor_BSScriptTypeInfo(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils

// @f4 0x14135cf10
namespace ns_lambda_20fdb143_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_20fdb143_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_20fdb143_operator_call

// @f4 0x14135cf30
namespace ns_lambda_20fdb143_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_20fdb143_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_20fdb143_helper_func_cdecl

// @f4 0x14135cf80
namespace ns_lambda_13ab586e_operator_call {
struct ScriptObjectEntry
{
    char unk00[0xc];
    volatile unsigned int uiFlags;  // 0C, state in bits 28-30
};

struct ScriptObjectManager;
extern ScriptObjectManager* BSTSingletonSDMBase_pinstanceS;
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* pkList, ScriptObjectEntry* pkEntry);

bool lambda_13ab586e_operator_call(void*, ScriptObjectEntry* const& pkEntry)
{
    ScriptObjectEntry* pkObj = pkEntry;
    char* pkMgr = (char*)BSTSingletonSDMBase_pinstanceS;
    unsigned int uiState = pkObj->uiFlags & 0x70000000;
    if (uiState == 0x10000000 || uiState == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(pkMgr + 0x100, pkObj);
        uiState = pkObj->uiFlags;  // the state is re-read after the call; the value goes unused
    }
    return true;
}
}   // namespace ns_lambda_13ab586e_operator_call

// @f4 0x14135cfd0
namespace ns_lambda_13ab586e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_13ab586e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_13ab586e_helper_func_cdecl
