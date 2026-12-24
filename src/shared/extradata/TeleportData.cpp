// Functions of shared/extradata/TeleportData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSTArray.h"

// @f4 0x1400dfe30
namespace ns_TeleportData_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TeleportData_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TeleportData_lambda_3763db3e_ctor

// @f4 0x1400dfe50
namespace ns_TeleportData_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TeleportData_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TeleportData_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TeleportData_lambda_3763db3e_operator_call

// @f4 0x1400dfe90
namespace ns_DoorTeleportData_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct BoundPoint
{
    float x;
    float y;
    float z;

    void Reset(float coordinate)
    {
        x = coordinate;
        y = coordinate;
        z = coordinate;
    }
};

struct BoundingBox
{
    BoundPoint minimum;
    BoundPoint maximum;
    bool initialized;

    void Reset()
    {
        const float unsetCoordinate = 3.4028135e38f;
        initialized = false;
        minimum.Reset(unsetCoordinate);
        maximum.Reset(unsetCoordinate);
    }
};

struct BoundsState
{
    void* owner;
    uint32_t allocationContext;
    BoundingBox box;
};

// Resets the bounds to the unset state: no owner, the current allocation context, both corners at the largest value.
BoundsState* DoorTeleportData_ctor(BoundsState* bounds)
{
    bounds->owner = 0;
    bounds->allocationContext = BSUntypedPointerHandle_21_5_hNull;
    bounds->box.Reset();
    return bounds;
}
}   // namespace ns_DoorTeleportData_ctor

// @f4 0x1400dfee0
namespace ns_DoorTeleportData_dtor {
// Does nothing (an empty override or callback).
void DoorTeleportData_dtor()
{
}
}   // namespace ns_DoorTeleportData_dtor

// @f4 0x1400dfef0
namespace ns_DoorTeleportData_GetLinkedDoorPtr {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;
};

struct ReferencePtr
{
    ObjectReference* reference;

    void CopyFrom(const ReferencePtr& other)
    {
        ObjectReference* previous = reference;
        if (previous != other.reference)
        {
            if (other.reference)
                other.reference->handle.Acquire();
            reference = other.reference;
            if (previous)
                previous->handle.Release();
        }
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRecord
{
    void* vtable;
    ReferenceHandle handle;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, ReferencePtr* reference);

void DoorTeleportData_GetLinkedDoorPtr(const HandleRecord* record, ReferencePtr* result)
{
    ReferenceHandle handle = record->handle;
    ReferencePtr reference = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &reference);
    result->CopyFrom(reference);
    reference.Release();
}
}   // namespace ns_DoorTeleportData_GetLinkedDoorPtr

// @f4 0x1400dff90
namespace ns_DoorTeleportData_GetTeleportPosition {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* DoorTeleportData_GetTeleportPosition(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_DoorTeleportData_GetTeleportPosition

// @f4 0x1400dffa0
namespace ns_DoorTeleportData_GetTeleportRotation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* DoorTeleportData_GetTeleportRotation(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_DoorTeleportData_GetTeleportRotation

// @f4 0x1400dffb0
namespace ns_DoorTeleportData_GetTeleportCell {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* DoorTeleportData_GetTeleportCell(Cls* self)
{
    uint32_t key = self->unk08;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_DoorTeleportData_GetTeleportCell

// @f4 0x1400e00d0
namespace ns_DoorTeleportData_GetTeleportWorldSpace {
// src: PC_PDB_2019 0x1400e00d0

class HandleManager;
class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

class BSHandleRefObject
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(
		const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

class TESObjectCELL
{
public:
	char _pad_00[0x40];
	unsigned char cCellFlags;
	char _pad_41[0xc8 - 0x41];
	TESWorldSpace* pWorldSpace;
};

class TESObjectREFR
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();
	virtual void Virt002();
	virtual void Virt003();
	virtual void Virt004();
	virtual void Virt005();
	virtual void Virt006();
	virtual void Virt007();
	virtual void Virt008();
	virtual void Virt009();
	virtual void Virt00a();
	virtual void Virt00b();
	virtual void Virt00c();
	virtual void Virt00d();
	virtual void Virt00e();
	virtual void Virt00f();
	virtual void Virt010();
	virtual void Virt011();
	virtual void Virt012();
	virtual void Virt013();
	virtual void Virt014();
	virtual void Virt015();
	virtual void Virt016();
	virtual void Virt017();
	virtual void Virt018();
	virtual void Virt019();
	virtual void Virt01a();
	virtual void Virt01b();
	virtual void Virt01c();
	virtual void Virt01d();
	virtual void Virt01e();
	virtual void Virt01f();
	virtual void Virt020();
	virtual void Virt021();
	virtual void Virt022();
	virtual void Virt023();
	virtual void Virt024();
	virtual void Virt025();
	virtual void Virt026();
	virtual void Virt027();
	virtual void Virt028();
	virtual void Virt029();
	virtual void Virt02a();
	virtual void Virt02b();
	virtual void Virt02c();
	virtual void Virt02d();
	virtual void Virt02e();
	virtual void Virt02f();
	virtual void Virt030();
	virtual void Virt031();
	virtual void Virt032();
	virtual void Virt033();
	virtual void Virt034();
	virtual void Virt035();
	virtual void Virt036();
	virtual void Virt037();
	virtual void Virt038();
	virtual void Virt039();
	virtual void Virt03a();
	virtual void Virt03b();
	virtual void Virt03c();
	virtual void Virt03d();
	virtual void Virt03e();
	virtual void Virt03f();
	virtual void Virt040();
	virtual void Virt041();
	virtual void Virt042();
	virtual void Virt043();
	virtual void Virt044();
	virtual void Virt045();
	virtual void Virt046();
	virtual void Virt047();
	virtual void Virt048();
	virtual void Virt049();
	virtual void Virt04a();
	virtual void Virt04b();
	virtual void Virt04c();
	virtual void Virt04d();
	virtual void Virt04e();
	virtual void Virt04f();
	virtual void Virt050();
	virtual void Virt051();
	virtual void Virt052();
	virtual void Virt053();
	virtual void Virt054();
	virtual void Virt055();
	virtual void Virt056();
	virtual void Virt057();
	virtual void Virt058();
	virtual void Virt059();
	virtual void Virt05a();
	virtual void Virt05b();
	virtual void Virt05c();
	virtual void Virt05d();
	virtual void Virt05e();
	virtual void Virt05f();
	virtual void Virt060();
	virtual void Virt061();
	virtual void Virt062();
	virtual void Virt063();
	virtual void Virt064();
	virtual void Virt065();
	virtual void Virt066();
	virtual void Virt067();
	virtual void Virt068();
	virtual void Virt069();
	virtual void Virt06a();
	virtual void Virt06b();
	virtual void Virt06c();
	virtual void Virt06d();
	virtual void Virt06e();
	virtual void Virt06f();
	virtual void Virt070();
	virtual void Virt071();
	virtual void Virt072();
	virtual void Virt073();
	virtual void Virt074();
	virtual void Virt075();
	virtual void Virt076();
	virtual void Virt077();
	virtual void Virt078();
	virtual void Virt079();
	virtual void Virt07a();
	virtual void Virt07b();
	virtual void Virt07c();
	virtual void Virt07d();
	virtual void Virt07e();
	virtual void Virt07f();
	virtual void Virt080();
	virtual void Virt081();
	virtual void Virt082();
	virtual void Virt083();
	virtual void Virt084();
	virtual void Virt085();
	virtual void Virt086();
	virtual void Virt087();
	virtual void Virt088();
	virtual void Virt089();
	virtual void Virt08a();
	virtual void Virt08b();
	virtual void Virt08c();
	virtual void Virt08d();
	virtual void Virt08e();
	virtual void Virt08f();
	virtual void Virt090();
	virtual void Virt091();
	virtual void Virt092();
	virtual void Virt093();
	virtual void Virt094();
	virtual void Virt095();
	virtual void Virt096();
	virtual void Virt097();
	virtual void Virt098();
	virtual void Virt099();
	virtual void Virt09a();
	virtual void Virt09b();
	virtual void Virt09c();
	virtual void Virt09d();
	virtual void Virt09e();
	virtual void Virt09f();
	virtual void Virt0a0();
	virtual void Virt0a1();
	virtual void Virt0a2();
	virtual void Virt0a3();
	virtual void Virt0a4();
	virtual void Virt0a5();
	virtual void Virt0a6();
	virtual void Virt0a7();
	virtual void Virt0a8();
	virtual void Virt0a9();
	virtual void Virt0aa();
	virtual void Virt0ab();
	virtual void Virt0ac();
	virtual void Virt0ad();
	virtual void Virt0ae();
	virtual void Virt0af();
	virtual void Virt0b0();
	virtual void Virt0b1();
	virtual void Virt0b2();
	virtual void Virt0b3();
	virtual void Virt0b4();
	virtual void Virt0b5();
	virtual void Virt0b6();
	virtual void Virt0b7();
	virtual void Virt0b8();
	virtual void Virt0b9();
	virtual void Virt0ba();
	virtual void Virt0bb();
	virtual void Virt0bc();
	virtual void Virt0bd();
	virtual TESObjectCELL* GetParentCell();

	char _pad_08[0x18];
	BSHandleRefObject handleRef;
	char _pad_after_handle[0xb8 - 0x20 - sizeof(BSHandleRefObject)];
	TESObjectCELL* pParentCell;
};

class DoorTeleportData
{
public:
	TESWorldSpace* GetTeleportWorldSpace();

	TESObjectCELL* pTransitionCell;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
	char _pad_0c[0x28 - 0x0c];
	unsigned char cFlags;
};

TESWorldSpace* DoorTeleportData::GetTeleportWorldSpace()
{
	TESWorldSpace* pretworld = 0;
	NiPointer<TESObjectREFR> spdoor;
	spdoor.m_pObject = 0;

	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor = hLinkedDoor;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);

	TESObjectREFR* pDoor = spdoor.m_pObject;
	if (pDoor)
	{
		TESObjectCELL* pCell = pDoor->pParentCell;
		if (!pCell)
		{
			pCell = pDoor->GetParentCell();
		}
		if (pCell)
		{
			if ((pCell->cCellFlags & 1) == 0)
			{
				pretworld = pCell->pWorldSpace;
			}
		}

		BSHandleRefObject* pRef = &pDoor->handleRef;
		unsigned int uiNewRefCount = static_cast<unsigned int>(_InterlockedDecrement(
			reinterpret_cast<long*>(&pRef->m_uiRefCount)));
		if ((uiNewRefCount & 0x3ff) == 0)
		{
			pRef->DeleteThis();
		}
	}

	return pretworld;
}
}   // namespace ns_DoorTeleportData_GetTeleportWorldSpace

// @f4 0x1400e0160
namespace ns_DoorTeleportData_GetTeleportWorldLocation {
uint64_t DoorTeleportData_GetTeleportSpace();

uint64_t DoorTeleportData_GetTeleportWorldLocation(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = DoorTeleportData_GetTeleportSpace();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = callResult1;
    *reinterpret_cast<uint32_t*>(arg2) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value7;
    return callResult1;
}
}   // namespace ns_DoorTeleportData_GetTeleportWorldLocation

// @f4 0x1400e01a0
namespace ns_DoorTeleportData_GetTeleportSpace {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm;

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    TESForm* GetSpace() const throw();

    char pad00[0x20];
    BSHandleRefObject handleRef;  // 20
};

struct SmartPtr
{
    SmartPtr() throw() : pObject(0) {}

    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle(const unsigned int* phHandle, SmartPtr& arspObject) throw();

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (DoorTeleportData)
struct DoorTeleportData
{
    char pad00[8];
    ObjectRefHandle linkedDoor;  // 08

    TESForm* GetTeleportSpace();
};

// src: PC_PDB_2019 0x1400e01a0
TESForm* DoorTeleportData::GetTeleportSpace()
{
    ObjectRefHandle hDoor(linkedDoor);
    SmartPtr spDoor;
    ResolveHandle(hDoor.GetBits(), spDoor);
    NiPointer<TESObjectREFR> spRef(spDoor.pObject, NiPointer<TESObjectREFR>::Adopt());
    if (spRef)
        return spRef->GetSpace();
    return 0;
}
}   // namespace ns_DoorTeleportData_GetTeleportSpace

// @f4 0x1400e0220
namespace ns_DoorTeleportData_SetTeleportPosition {
// DoorTeleportData_SetTeleportPosition: copies the given three floats (a point) into +0x0C.
// src: reasoned (name unknown)
struct Point3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint32_t unk08;  // 08
    Point3 point;  // 0C

    void DoorTeleportData_SetTeleportPosition(const Point3& a_point);
};

void Object::DoorTeleportData_SetTeleportPosition(const Point3& a_point)
{
    point = a_point;
}
}   // namespace ns_DoorTeleportData_SetTeleportPosition

// @f4 0x1400e0240
namespace ns_DoorTeleportData_SetTeleportRotation {
// DoorTeleportData_SetTeleportRotation: copies the given three floats (a point) into +0x18.
// src: reasoned (name unknown)
struct Point3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Point3 point;  // 18

    void DoorTeleportData_SetTeleportRotation(const Point3& a_point);
};

void Object::DoorTeleportData_SetTeleportRotation(const Point3& a_point)
{
    point = a_point;
}
}   // namespace ns_DoorTeleportData_SetTeleportRotation

// @f4 0x1400e0260
namespace ns_DoorTeleportData_SetConnectedCellsPublic {
uint64_t DoorTeleportData_GetTeleportCell();
uint64_t TESObjectCELL_GetOwner(uint64_t);
uint64_t TESObjectCELL_SetTempPublic(uint64_t, uint32_t);
uint64_t TESObjectCELL_SetWarnToLeave(uint64_t, uint32_t);

void DoorTeleportData_SetConnectedCellsPublic(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult311 = DoorTeleportData_GetTeleportCell();
        if (!(callResult311 == 0)) {
            const uint64_t callResult471 = TESObjectCELL_GetOwner(callResult311);
            if (!(callResult471 == 0)) {
                TESObjectCELL_SetTempPublic(callResult311, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
                TESObjectCELL_SetWarnToLeave(callResult311, 0);
            }
        }
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
        if (!(value791 == 0)) {
            const uint64_t callResult941 = TESObjectCELL_GetOwner(value791);
            if (!(callResult941 == 0)) {
                TESObjectCELL_SetTempPublic(value791, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
                TESObjectCELL_SetWarnToLeave(value791, 0);
            }
        }
    }
}
}   // namespace ns_DoorTeleportData_SetConnectedCellsPublic

// @f4 0x1400e0300
namespace ns_DoorTeleportData_Load {
class TESObjectCELL;
class TESObjectREFR;

struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

enum CHUNK_ID
{
    CHUNK_XTEL = 'LETX'
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int aSize);
};

class DoorTeleportData
{
public:
    void Load(TESFile* apFile);

private:
    TESObjectCELL* pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

extern bool bAllowTransitionCells_uValue_str;

// src: PC_PDB_2019 0x1400e0300
void DoorTeleportData::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == CHUNK_XTEL)
    {
        struct TeleportChunk
        {
            unsigned int linkedDoor;
            NiPoint3 position;
            NiPoint3 rotation;
            unsigned char flags;
            unsigned int transitionCell;
        };

        TeleportChunk data = {};
        apFile->GetChunkData(&data, sizeof(data));

        hLinkedDoor.handle.value = data.linkedDoor;
        if (bAllowTransitionCells_uValue_str)
            pTransitionCell = reinterpret_cast<TESObjectCELL*>(static_cast<size_t>(data.transitionCell));
        position = data.position;
        rotation = data.rotation;
        cFlags = data.flags;
    }
}
}   // namespace ns_DoorTeleportData_Load

// @f4 0x1400e03d0
namespace ns_DoorTeleportData_InitItem {
class TESObjectCELL;

// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class Object, class Storage>
class BSPointerHandle
{
public:
    Storage handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 vtables
class BSHandleRefObject : public NiRefObject {};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: RTTI and the base form type check
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    ObjectRefHandle GetHandle();

    // The intervening reference state is unresolved.
    uint64_t unmapped60;
    uint64_t unmapped68;
    uint64_t unmapped70;
    uint64_t unmapped78;
    uint64_t unmapped80;
    uint64_t unmapped88;
    uint64_t unmapped90;
    uint64_t unmapped98;
    uint64_t unmappedA0;
    uint64_t unmappedA8;
    uint64_t unmappedB0;
    uint64_t unmappedB8;
    uint64_t unmappedC0;
    uint64_t unmappedC8;
    uint64_t unmappedD0;
    uint64_t unmappedD8;
    TESForm* baseObject;
};

// src: PC_PDB_2019 0x140043ea0
class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char type);
};

// src: PC_PDB_2019 vtables and localized full name
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

// src: RTTI and the transition cell's extra-data access
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    uint64_t unmapped30;
    uint64_t unmapped38;
    uint64_t unmapped40;
    ExtraDataList* extraList;
};

// src: reasoned names for the form types, flags, and extra-data type used here
enum
{
    kDoorFormType = 0x20,
    kPublicCellFlag = 0x10,
    kLockListExtra = 0xc5
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull; // src: invalid handle assigned before lookup
// src: fallback transform components
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

TESFile* TESForm_GetFile(TESForm* form, int index); // src: TESForm::GetFile
void TESForm_AddCompileIndex(unsigned int& formID, TESFile* file); // src: TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(unsigned int formID); // src: TESForm::GetFormByNumericID

// src: PC_PDB_2019 0x1400e03d0
class DoorTeleportData
{
public:
    bool InitItem(TESForm* apOwner);

    TESObjectCELL* pTransitionCell;
    ObjectRefHandle hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

// src: PC_PDB_2019 0x1400e03d0
bool DoorTeleportData::InitItem(TESForm* apOwner)
{
    unsigned int uitempint = hLinkedDoor.handle.value;
    hLinkedDoor.handle.value = BSUntypedPointerHandle_21_5_hNull;

    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(apOwner, -1));
    TESObjectREFR* linkedDoor = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));
    if (!linkedDoor || !linkedDoor->baseObject)
        return false;

    switch (linkedDoor->baseObject->cFormType)
    {
    case kDoorFormType:
    {
        // Before initialization, the transition cell slot holds the saved form ID.
        const unsigned int savedCellID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pTransitionCell));
        unsigned int tempID = savedCellID;
        if (savedCellID && apOwner)
        {
            TESForm_AddCompileIndex(tempID, TESForm_GetFile(apOwner, -1));
            TESObjectCELL* resolvedCell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(tempID));
            pTransitionCell = resolvedCell;
            // Q14: Check the cast result before testing the cell member.
            if (!resolvedCell)
                goto validateTransform;
        }

        if (TESObjectCELL* transitionCell = pTransitionCell)
        {
            transitionCell->iFormFlags |= kPublicCellFlag;
            pTransitionCell->extraList->RemoveExtra(kLockListExtra);
        }

    validateTransform:
        if (!_finite(position.x) || !_finite(position.y) || !_finite(position.z) ||
            _isnan(position.x) || _isnan(position.y) || _isnan(position.z))
        {
            position.x = NiPoint3_ZERO;
            position.y = NiPoint3_ZERO_y;
            position.z = NiPoint3_ZERO_z;
        }

        if (!_finite(rotation.x) || !_finite(rotation.y) || !_finite(rotation.z) ||
            _isnan(rotation.x) || _isnan(rotation.y) || _isnan(rotation.z))
        {
            rotation.x = NiPoint3_ZERO;
            rotation.y = NiPoint3_ZERO_y;
            rotation.z = NiPoint3_ZERO_z;
        }

        hLinkedDoor = linkedDoor->GetHandle();
        return true;
    }
    default:
        return false;
    }
}
}   // namespace ns_DoorTeleportData_InitItem

// @f4 0x1400e0620
namespace ns_DoorTeleportData_Copy {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
};

void DoorTeleportData_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->u0 = apArg1->u0;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	unsigned char v0 = apArg1->u24;
	apThis->u24 = (unsigned char)v0;
}
}   // namespace ns_DoorTeleportData_Copy

// @f4 0x1400e06d0
namespace ns_DoorTeleportData_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

class TESObjectCELL;

// src: PC_PDB_2019
class DoorTeleportData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    TESObjectCELL* pTransitionCell;     // 00
    ObjectRefHandle hLinkedDoor;        // 08
    NiPoint3 position;                  // 0c
    NiPoint3 rotation;                  // 18
    uint8_t cFlags;                     // 24
};

// src: PC_PDB_2019 0x1400e06d0
void DoorTeleportData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(position);
    apSaveGameBuffer->Write(rotation);
    apSaveGameBuffer->Write(cFlags);
    HandlePointer<TESObjectREFR> splinkedDoor = LookupHandle(hLinkedDoor);
    apSaveGameBuffer->SaveFormID(splinkedDoor.m_pointer, 0);
    if (splinkedDoor.m_pointer)
        splinkedDoor.m_pointer->DecRefHandle();
}
}   // namespace ns_DoorTeleportData_SaveGame

// @f4 0x1400e0840
namespace ns_DoorTeleportData_LoadGame {
extern void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, unsigned int size, unsigned int alignment);
extern void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, void* reference);
// src: reasoned name; streams two three-component vectors, a flag, and a reference.
void SerializeVectorPairRecord(void* record, void* stream)
{
    char* state = static_cast<char*>(record);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0xc, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x18, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x24, 1, 1);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, state + 8);
}
}   // namespace ns_DoorTeleportData_LoadGame

// @f4 0x1400e08c0
namespace ns_TeleportData_lambda_a911ac0a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TeleportData_lambda_a911ac0a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TeleportData_lambda_a911ac0a_operator_call

// @f4 0x1400e0940
namespace ns_TeleportData_lambda_6736db25_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TeleportData_lambda_6736db25_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TeleportData_lambda_6736db25_operator_call

// @f4 0x1400e09d0
namespace ns_TeleportData_lambda_a96b4eef_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportData_lambda_a96b4eef_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TeleportData_lambda_a96b4eef_operator_call

// @f4 0x1400e0a20
namespace ns_TeleportData_lambda_a96b4eef_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportData_lambda_a96b4eef_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TeleportData_lambda_a96b4eef_helper_func_cdecl

// @f4 0x1400e0aa0
namespace ns_TeleportData_lambda_71303cf9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TeleportData_lambda_71303cf9_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TeleportData_lambda_71303cf9_operator_call

// @f4 0x1400e0ac0
namespace ns_TeleportData_lambda_71303cf9_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TeleportData_lambda_71303cf9_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TeleportData_lambda_71303cf9_helper_func_cdecl

// @f4 0x1400e0b60
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectCELL {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectCELL_DEFINED
#define F4_FORM_REFERENCE_TESObjectCELL_DEFINED
class TESObjectCELL : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectCELL(FormReference<TESObjectCELL>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectCELL*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectCELL
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")

// @f4 0x1400e0bf0
namespace ns_TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call {
class TESObjectCELL : public TESForm {
public:
    virtual ~TESObjectCELL() {}
};

struct FormRequest {
    int formID;
};

TESForm* TESForm_GetFormByNumericID(int formID);

// TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call: resolve a form by id and cast it to a cell.
TESObjectCELL* TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call(void* unused, FormRequest* request) {
    TESForm* form = TESForm_GetFormByNumericID(request->formID);
    return dynamic_cast<TESObjectCELL*>(form);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call

// @f4 0x1429a7770
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData

// @f4 0x1429a77a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TeleportData {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TeleportData(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TeleportData

// @f4 0x1429a77b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData

// @f4 0x1429a77c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData

// @f4 0x1429a77d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData

// @f4 0x1429a77e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData

// @f4 0x1429a77f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData

// @f4 0x1429a7800
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TeleportData {
extern unsigned char EmptyIdentifierSC_TeleportData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TeleportData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TeleportData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TeleportData

// @f4 0x142b55230
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData

// @f4 0x142b55290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData

// @f4 0x142b552a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData

// @f4 0x142b552b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData

// @f4 0x142b552c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData

// @f4 0x142b552d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData
