// Functions of gamebryo/corelibs/nianimation/NiExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141c54f00
namespace ns_NiExtraDataController_CopyMembers {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

struct Member50_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	Member50_Arg1 k50;
};

void NiSingleInterpController_CopyMembers();
void BSFixedString_operator_assign_BSFixedString(void*, void*);

void NiExtraDataController_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiSingleInterpController_CopyMembers();
	BSFixedString_operator_assign_BSFixedString(&apArg1->k50, &apThis->k50);
}
}   // namespace ns_NiExtraDataController_CopyMembers

// @f4 0x141c54f40
namespace ns_NiExtraDataController_LoadBinary {
// Links an extra-data controller after loading: its base class's links, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class NiStream
{
public:
    void LoadFixedString(BSFixedString& string);   // the string of the stream being loaded
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    void LoadBinary(NiStream& stream);   // NiSingleInterpController::LinkObject, the base class's own

    unsigned char unknown000[0x50];
};

// src: RTTI (NiExtraDataController); the field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    void LoadBinary(NiStream& stream);

    BSFixedString extraDataName;
};

void NiExtraDataController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    stream.LoadFixedString(extraDataName);
}
}   // namespace ns_NiExtraDataController_LoadBinary

// @f4 0x141c54f80
namespace ns_NiExtraDataController_LinkObject {
void NiSingleInterpController_LinkObject();

void NiExtraDataController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace ns_NiExtraDataController_LinkObject

// @f4 0x141c54f90
namespace ns_NiExtraDataController_RegisterStreamables {
// Registers an extra-data controller with the stream: its base class's objects, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class BSFixedString
{
public:
    void* data;
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController : public NiObject
{
public:
    bool RegisterStreamables(NiStream& stream);   // NiSingleInterpController::RegisterStreamables, the base class's own
};

// src: RTTI (NiExtraDataController); the name field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    bool RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x40];
    BSFixedString extraDataName;
};

bool NiExtraDataController::RegisterStreamables(NiStream& stream)
{
    if (!NiSingleInterpController::RegisterStreamables(stream))
        return false;
    stream.RegisterFixedString(extraDataName);
    return true;
}
}   // namespace ns_NiExtraDataController_RegisterStreamables

// @f4 0x141c54fe0
namespace ns_NiExtraDataController_SaveBinary {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void NiSingleInterpController_SaveBinary();
void NiStream_SaveFixedString(unsigned __int64, void*);

void NiExtraDataController_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiSingleInterpController_SaveBinary();
	NiStream_SaveFixedString(auiArg1, &apThis->k50);
}
}   // namespace ns_NiExtraDataController_SaveBinary

// @f4 0x141c55020
namespace ns_NiExtraDataController_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiExtraData {
public:
    virtual ~NiExtraData();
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
    virtual bool IsEqual(NiExtraData* other);
};

// src: RTTI (.?AVNiExtraDataController@@); fields from this function, names from the modding community (Gamebryo)
class NiExtraDataController {
public:
    virtual ~NiExtraDataController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* extraDataName;  // 50 (BSFixedString)
    NiExtraData* extraData;     // 58
};

bool NiSingleInterpController_IsEqual(NiExtraDataController* controller, NiExtraDataController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiExtraDataController) and RTTI. Equal when the
// base is equal, both or neither hold extra data (and held data is equal), and both name the same extra data.
bool IsEqual(NiExtraDataController* controller, NiExtraDataController* other)
{
    if (!NiSingleInterpController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->extraData && !other->extraData) || (!controller->extraData && other->extraData)) {
        return false;
    }
    if (controller->extraData && other->extraData && !controller->extraData->IsEqual(other->extraData)) {
        return false;
    }
    if (other->extraDataName != controller->extraDataName) {
        return false;
    }
    return true;
}
}   // namespace ns_NiExtraDataController_IsEqual

// @f4 0x141c55110
namespace ns_NiExtraDataController_SetTarget {
uint64_t NiTimeController_SetTarget(uint64_t, uint64_t);
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[56];
    uint64_t field38;
    uint8_t unknown40[24];
    uint64_t field58;
};

uint64_t NiExtraDataController_SetTarget(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t value181 = typed1->field58;
    if (!(value181 == 0)) {
        typed1->field58 = 0;
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<DispatchInterface_2f*>(value181)->Invoke();
        }
    }
    const uint64_t callResult561 = NiTimeController_SetTarget(reinterpret_cast<uintptr_t>(typed1), arg2);
    const uint64_t value611 = typed1->field38;
    if (value611 == 0) {
        return callResult561;
    } else {
        const uint64_t callResult741 = NiObjectNET_GetExtraData(value611, reinterpret_cast<uintptr_t>(typed1) + 0x50);
        const uint64_t value791 = typed1->field58;
        if (value791 == callResult741) {
            return callResult741;
        } else {
            if (!(callResult741 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult741)->value);
            }
            typed1->field58 = callResult741;
            if (value791 == 0) {
                return callResult741;
            } else {
                const uint32_t atomicValue1061 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value791)->value));
                if (atomicValue1061 != 0) {
                    return callResult741;
                } else {
                    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(value791);
                    const uint64_t callResult1151 = reinterpret_cast<DispatchInterface_73*>(value791)->Invoke();
                    return callResult1151;
                }
            }
        }
    }
}
}   // namespace ns_NiExtraDataController_SetTarget

// @f4 0x141c551a0
namespace ns_NiExtraDataController_ProcessClone {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_refCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_refCount;
};

class NiExtraData : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_object; }

    NiPointer& operator=(T* object)
    {
        T* previous = m_object;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_object = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_object;
};

class NiCloneMap
{
public:
    bool GetAt(NiObject* const& key, NiObject*& object) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = FindEntry(hash, key);
        if (!entry)
            return false;
        object = entry->value;
        return true;
    }

private:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    const Entry* FindEntry(unsigned int hash, NiObject* const& key) const
    {
        const Entry* found = nullptr;
        if (m_entries) {
            const Entry* entry = &m_entries[(m_capacity - 1) & static_cast<size_t>(hash)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return found;
    }

    unsigned char m_policyState[12];
    unsigned int m_capacity;
    unsigned int m_freeCount;
    unsigned int m_lastFree;
    const Entry* m_sentinel;
    void* m_allocatorState;
    Entry* m_entries;
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiObjectNET;
class NiTimeController : public NiObject
{
protected:
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiTimeController* m_next;
};

class NiInterpController : public NiTimeController
{
};

class NiInterpolator;
class NiSingleInterpController : public NiInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

protected:
    NiInterpolator* m_interpolator;
};

struct BSStringPoolEntry;
class NiExtraDataController : public NiSingleInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

private:
    BSStringPoolEntry* m_extraDataName;
    NiPointer<NiExtraData> m_extraData;
};

// src: PC_PDB_2019 0x141c551a0
void NiExtraDataController::ProcessClone(NiCloningProcess& cloning)
{
    NiSingleInterpController::ProcessClone(cloning);

    NiObject* clonedObject;
    cloning.m_kCloneMap.GetAt(this, clonedObject);
    NiExtraDataController* clone = static_cast<NiExtraDataController*>(clonedObject);

    if (m_target && clone->m_target) {
        NiObject* clonedExtraData;
        cloning.m_kCloneMap.GetAt(m_extraData, clonedExtraData);
        clone->m_extraData = static_cast<NiExtraData*>(clonedExtraData);
    }
}
}   // namespace ns_NiExtraDataController_ProcessClone

// @f4 0x141c552e0
namespace ns_NiExtraDataController_PostLinkObject {
struct NiExtraData
{
    virtual ~NiExtraData();
    virtual void DeleteThis();

    long references;
};

struct NiObjectNET;
struct NiInterpolator;
struct NiFixedString
{
    const char* text;
};

struct NiTimeController
{
    void* vtable;
    long references;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    bool updateScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct NiFloatExtraDataController : NiTimeController
{
    NiInterpolator* interpolator;
    NiFixedString extraDataName;
    NiExtraData* extraData;

    void NiExtraDataController_PostLinkObject(NiObjectNET* object);
};

void NiObject_PostLinkObject(NiTimeController* controller, NiObjectNET* object);
NiExtraData* NiObjectNET_GetExtraData(NiObjectNET* object, const NiFixedString* name);

void NiFloatExtraDataController::NiExtraDataController_PostLinkObject(NiObjectNET* object)
{
    NiObject_PostLinkObject(this, object);
    if (target)
    {
        NiExtraData* replacement = NiObjectNET_GetExtraData(target, &extraDataName);
        NiExtraData* previous = extraData;
        if (previous != replacement)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            extraData = replacement;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
            {
                previous->DeleteThis();
            }
        }
    }
}
}   // namespace ns_NiExtraDataController_PostLinkObject

// @f4 0x141c55340
namespace ns_NiExtraDataController_GetCtlrID {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* BSFixedString_QString(void*);

void NiExtraDataController_GetCtlrID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m50);
}
}   // namespace ns_NiExtraDataController_GetCtlrID

// @f4 0x141c55350
namespace ns_NiExtraDataController_ctor_BSFixedString {
extern const unsigned char NiExtraDataController_vftable[];

struct BSStringPoolEntry;
struct BSFixedString
{
    BSStringPoolEntry* pData;
};

void NiSingleInterpController_ctor(void* p);
void BSFixedString_ctor_void(BSFixedString* p);
void BSFixedString_operator_assign_BSFixedString(BSFixedString* p, const BSFixedString* src);

// NiExtraDataController  // src: PDB 1.10.155
struct NiExtraDataController
{
    const unsigned char* vftable;    // 0x00
    char pad08[0x48];                // 0x08..0x50
    BSFixedString m_kExtraDataName;  // 0x50
    void* m_spExtraData;             // 0x58
};

// NiExtraDataController::NiExtraDataController  // src: PDB 1.10.155
NiExtraDataController* NiExtraDataController_ctor_BSFixedString(NiExtraDataController* self, const BSFixedString* name)
{
    NiSingleInterpController_ctor(self);
    self->vftable = NiExtraDataController_vftable;
    BSFixedString_ctor_void(&self->m_kExtraDataName);
    self->m_spExtraData = nullptr;
    BSFixedString_operator_assign_BSFixedString(&self->m_kExtraDataName, name);
    return self;
}
}   // namespace ns_NiExtraDataController_ctor_BSFixedString

// @f4 0x141c553b0
namespace ns_NiExtraDataController_ctor_void {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u58;
};
void NiSingleInterpController_ctor(Object* apThis);
extern void* NiExtraDataController_vftable[];
void BSFixedString_ctor_void(void* apThis);

Object* NiExtraDataController_ctor_void(Object* apThis)
{
	NiSingleInterpController_ctor(apThis);
	apThis->pVtable = NiExtraDataController_vftable;
	BSFixedString_ctor_void(&apThis->k50);
	apThis->u58 = 0;
	return apThis;
}
}   // namespace ns_NiExtraDataController_ctor_void

// @f4 0x141c553f0
namespace ns_NiExtraDataController_InterpTargetIsCorrectType {
namespace BSStringPool { struct Entry; }

// src: PC_PDB_2019 (layout)
class BSFixedString {
public:
    // src: BSFixedString::operator!
    bool BSFixedString_operator_not() const;
    bool operator!() const { return BSFixedString_operator_not(); }
    bool operator==(const BSFixedString& right) const { return pData == right.pData; }

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForRead
    void LockForRead();
    // src: BSReadWriteLock::UnlockRead
    void UnlockRead();

    uint32_t uiWriterThread;
    int32_t uiLock;
};

// Holds a read-write lock for reading while in scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

// Run-time type info: a class name and its base class's info.
class NiRTTI {
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiObjectNET::ms_RTTI
extern const NiRTTI NiObjectNET_ms_RTTI;

class NiExtraData {
public:
    // src: NiExtraData::GetName
    const BSFixedString& GetName() const;
};

// The extra data of an object: an array and its size, guarded by a read-write lock.
class NiExtraDataContainer {
public:
    NiExtraData** ppData;
    uint8_t unk08[8];
    unsigned int uiSize;           // 10
    uint8_t pad14[4];
    BSReadWriteLock kLock;         // 18
};

// src: PC_PDB_2019 (layout, 0x28 bytes)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void Unk01();
    virtual const NiRTTI* GetRTTI() const;

    unsigned int GetExtraDataSize() const
    {
        NiExtraDataContainer* container = pExtra;
        if (!container)
            return 0;
        BSAutoReadLock lock(&container->kLock);
        return container->uiSize;
    }
    NiExtraData* GetExtraDataAt(unsigned short index) const
    {
        NiExtraDataContainer* container = pExtra;
        if (container) {
            BSAutoReadLock lock(&container->kLock);
            return container->ppData[index];
        }
        return 0;
    }

    uint8_t unk08[8];
    BSFixedString m_kName;           // 10
    void* m_spControllers;           // 18
    NiExtraDataContainer* pExtra;    // 20
};

inline bool IsKindOfNiObjectNET(const NiObjectNET* object)
{
    if (!object)
        return false;
    for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->m_pkBaseRTTI) {
        if (rtti == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 (layout, 0x60 bytes)
class NiExtraDataController {
public:
    bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

    uint8_t unk00[0x50];
    BSFixedString m_kExtraDataName;   // 50
    void* m_spExtraData;              // 58
};

// The target fits when it is an NiObjectNET that carries extra data with this controller's name.
// src: PC_PDB_2019 0x141c553f0
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!IsKindOfNiObjectNET(pkTarget) || !m_kExtraDataName)
        return false;
    for (unsigned short i = 0; i < (unsigned short)pkTarget->GetExtraDataSize(); ++i) {
        if (pkTarget->GetExtraDataAt(i)->GetName() == m_kExtraDataName)
            return true;
    }
    return false;
}
}   // namespace ns_NiExtraDataController_InterpTargetIsCorrectType

// @f4 0x141c55510
namespace ns_NiPointer_NiExtraData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiExtraData_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiExtraData_operator_assign

// @f4 0x141c55550
namespace ns_NiExtraDataController_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object3* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiExtraDataController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* NiTimeController_dtor(void*);

void* NiExtraDataController_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiExtraDataController_vftable;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->m50);
    if (apArg1->m48 != 0)
    {
        Object3* value4 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value4->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace ns_NiExtraDataController_scalar_deleting_dtor

// @f4 0x141c555f0
namespace ns_NiExtraDataController_GetExtraDataPointerFromName {
struct RefCountedObject;

void* NiObjectNET_GetExtraData(void* owner, void* key);

struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Holder {
    uint8_t unk00[0x38];
    void* owner;
    uint8_t unk40[0x10];
    void* key;
    RefCountedObject* object;
};

void NiExtraDataController_GetExtraDataPointerFromName(Holder* holder)
{
    RefCountedObject* found = (RefCountedObject*)NiObjectNET_GetExtraData(holder->owner, &holder->key);
    RefCountedObject* previous = holder->object;

    if (previous != found)
    {
        if (found != 0)
            _InterlockedIncrement(&found->refCount);

        holder->object = found;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace ns_NiExtraDataController_GetExtraDataPointerFromName

// @f4 0x141c55640
namespace ns_NiExtraDataController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiExtraDataController_ms_RTTI;

class NiExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiExtraDataController::GetRTTI() const
{
    return &NiExtraDataController_ms_RTTI;
}
}   // namespace ns_NiExtraDataController_GetRTTI

// @f4 0x141c55650
namespace ns_NiExtraDataController_SetExtraDataName {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void BSFixedString_operator_assign_BSFixedString(void*);

void NiExtraDataController_SetExtraDataName(Object* apArg1)
{
    BSFixedString_operator_assign_BSFixedString(&apArg1->m50);
}
}   // namespace ns_NiExtraDataController_SetExtraDataName

// @f4 0x142af22d0
namespace ns_init_NiExtraDataController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiExtraDataController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraDataController type by name.  src: STRING "NiExtraDataController"
void init_NiExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiExtraDataController_ms_RTTI, "NiExtraDataController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiExtraDataController_ms_RTTI
