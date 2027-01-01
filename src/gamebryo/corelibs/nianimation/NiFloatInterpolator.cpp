// Functions of gamebryo/corelibs/nianimation/NiFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiFloatData.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiStream.h"
#include "types/NiFloatKey.h"
#include "layout/NiBinaryStream.h"
#include "layout/NiPointer_NiFloatData.h"

// @f4 0x141c1dbf0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:230
namespace ns_NiFloatInterpolator_CopyMembers {



class NiFloatInterpolator;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiFloatInterpolator*, NiCloningProcess&);

    uint32_t m_fFloatValue;
    uint8_t unknown01c[0x4];
    NiPointer<NiFloatData> m_spFloatData;
    uint32_t m_uiLastIdx;
};


// src: PC_PDB_2019 0x141c1dbf0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiFloatInterpolator::CopyMembers(NiFloatInterpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    pkDest->m_fFloatValue = this->m_fFloatValue;
    pkDest->m_spFloatData = this->m_spFloatData;
    pkDest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiFloatInterpolator_CopyMembers

// @f4 0x141c1dc50  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:245
namespace ns_NiFloatInterpolator_LoadBinary {
struct NiFloatInterpolator { char pad00[0x20]; layout::NiPointer_NiFloatData m_spFloatData; };   // the members used here

uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface141c1dc50_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ResolveLinkID(NiStream*);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1dc50_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiFloatInterpolator_LoadBinary(NiFloatInterpolator* self, NiStream* kStream)
{
    NiKeyBasedInterpolator_LoadBinary();
    layout::NiBinaryStream* value261 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface141c1dc50_31*>(value261)->Invoke(reinterpret_cast<uint64_t>(self) + 0x18, 4);
    value261->m_uiAbsoluteCurrentPos = (value261->m_uiAbsoluteCurrentPos + callResult491);
    const uint64_t callResult591 = NiStream_ResolveLinkID(kStream);
    NiFloatData* value641 = self->m_spFloatData.m_pObject;
    if (reinterpret_cast<uint64_t>(value641) == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        self->m_spFloatData.m_pObject = reinterpret_cast<NiFloatData*>(callResult591);
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface141c1dc50_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}
}   // namespace ns_NiFloatInterpolator_LoadBinary

// @f4 0x141c1dcd0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:253
void NiKeyBasedInterpolator_LinkObject();

void NiFloatInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c1dce0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:258
namespace ns_NiFloatInterpolator_RegisterStreamables {
// Registers a float interpolator with the stream: its base class's objects, then its float data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};


// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiFloatInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

bool NiFloatInterpolator::NiFloatInterpolator_RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(kStream))
        return false;
    if (m_spFloatData)
        m_spFloatData->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiFloatInterpolator_RegisterStreamables

// @f4 0x141c1dd30  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:271
namespace ns_NiFloatInterpolator_SaveBinary {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(const void* data);

    char unknown[0x398];
    NiBinaryStream* m_pkOstr;
};

class NiFloatData;
struct NiFloatInterpolator {
    char unknown0[0x18];
    float m_fFloatValue;
    char unknown1[4];
    const NiFloatData* m_spFloatData;

    void NiFloatInterpolator_SaveBinary(NiStream& stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiFloatInterpolator* interpolator, NiStream* stream);

void NiFloatInterpolator::NiFloatInterpolator_SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator_SaveBinary(this, &kStream);
    NiBinaryStream* output = kStream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&m_fFloatValue, sizeof(m_fFloatValue));
    kStream.SaveLinkID(m_spFloatData);
}
}   // namespace ns_NiFloatInterpolator_SaveBinary

// @f4 0x141c1de10  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:242
namespace ns_NiFloatInterpolator_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;
extern float NiInterpolator_INVALID_FLOAT;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiInterpolator_NiKeyBasedInterpolator_ctor {
public:
    NiInterpolator_NiKeyBasedInterpolator_ctor() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
};

struct Tail {
    void* data;
    uint32_t index;
    Tail() : data(0), index(0) {}
};

class NiFloatInterpolator : public NiInterpolator_NiKeyBasedInterpolator_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiFloatInterpolator() : m_fFloatValue(NiInterpolator_INVALID_FLOAT) {}
    virtual ~NiFloatInterpolator() {}
    float m_fFloatValue;   // +0x18
    uint32_t pad1c;
    Tail tail;     // +0x20
};

NiFloatInterpolator* NiFloatInterpolator_CreateObject()
{
    ContextSave context(0x74);
    NiFloatInterpolator* pkObject = new NiFloatInterpolator();
    context.Restore();
    return pkObject;
}
}   // namespace ns_NiFloatInterpolator_CreateObject

// @f4 0x141c1ded0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:25
namespace ns_NiFloatInterpolator_ctor_NiFloatData {
// Interpolator's "no value yet" marker (-FLT_MAX).
extern float NiInterpolator_INVALID_FLOAT;

// src: RTTI vtable ??_7NiFloatInterpolator@@6B@
extern const void* NiFloatInterpolator_vftable[];

class NiFloatData
{
public:
    virtual ~NiFloatData();

    long m_uiRefCount;  // 08
};

struct NiPointer_NiFloatData
{
    NiFloatData* m_pObject;
    void Set(NiFloatData* p)
    {
        m_pObject = p;
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
};

class NiFloatInterpolator
{
public:
    NiFloatInterpolator* NiFloatInterpolator_ctor_NiFloatData(NiFloatData* data);

    // Base NiKeyBasedInterpolator constructor.
    void NiKeyBasedInterpolator_ctor();

    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    float m_fFloatValue;                // 18
    NiPointer_NiFloatData m_spFloatData;   // 20
    uint32_t m_uiLastIdx;         // 28
};

// Constructs the interpolator over a float key set, holding a reference to it.
NiFloatInterpolator* NiFloatInterpolator::NiFloatInterpolator_ctor_NiFloatData(NiFloatData* pkFloatData)
{
    NiKeyBasedInterpolator_ctor();
    vtable = NiFloatInterpolator_vftable;
    m_fFloatValue = NiInterpolator_INVALID_FLOAT;
    m_spFloatData.Set(pkFloatData);
    m_uiLastIdx = 0;
    return this;
}
}   // namespace ns_NiFloatInterpolator_ctor_NiFloatData

// @f4 0x141c1df30  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:30
namespace ns_NiFloatInterpolator_ctor_float {
struct NiFloatInterpolator;

struct NiFloatInterpolator
{
	void** pVtable;
	char pad08[0x10];
	float m_fFloatValue;
	char pad1c[0x4];
	unsigned __int64 m_spFloatData;
	unsigned int m_uiLastIdx;
};

extern void* NiFloatInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

NiFloatInterpolator* NiFloatInterpolator_ctor_float(NiFloatInterpolator* apThis, float fPoseValue)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiFloatInterpolator_vftable;
	apThis->m_fFloatValue = fPoseValue;
	apThis->m_spFloatData = 0;
	apThis->m_uiLastIdx = 0;
	return apThis;
}
}   // namespace ns_NiFloatInterpolator_ctor_float

// @f4 0x141c1e030  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:34
// Always true (a trivial override).
bool NiFloatInterpolator_IsFloatValueSupported()
{
    return true;
}

// @f4 0x141c1e040  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:157
class RefCountedObject
{
public:
    virtual void unk00();
    virtual void DeleteThis();

    int32_t m_uiRefCount;
};

class FloatHolder_141c1e040
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t unk10;
    float m_fFloatValue;
    RefCountedObject* m_spFloatData;
};

void NiFloatInterpolator_SetPoseValue(FloatHolder_141c1e040* self, float fPoseValue)
{
    RefCountedObject* object = self->m_spFloatData;
    if (object)
    {
        self->m_spFloatData = 0;
        if (_InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    self->m_fFloatValue = fPoseValue;
}

// @f4 0x141c1e090  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:39
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int NiFloatInterpolator_GetKeyChannelCount()
{
    return 1;
}

// @f4 0x141c1e0a0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:44
namespace ns_NiFloatInterpolator_GetKeyCount {
// Returns the number of keys of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t NiFloatInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

uint32_t NiFloatInterpolator::NiFloatInterpolator_GetKeyCount(uint16_t usChannel) const
{
    if (m_spFloatData == NULL)
        return 0;
    return m_spFloatData->m_uiNumKeys;
}
}   // namespace ns_NiFloatInterpolator_GetKeyCount

// @f4 0x141c1e0c0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:54
namespace ns_NiFloatInterpolator_GetKeyType {
// Returns the key type of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t NiFloatInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

uint32_t NiFloatInterpolator::NiFloatInterpolator_GetKeyType(uint16_t usChannel) const
{
    if (m_spFloatData == NULL)
        return NiAnimationKey::NOINTERP;
    return m_spFloatData->m_eType;
}
}   // namespace ns_NiFloatInterpolator_GetKeyType

// @f4 0x141c1e0e0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:68
// Virtual function slot 63 of the NiFloatInterpolator vtable (RTTI): returns zero.
int NiFloatInterpolator_GetKeyContent()
{
    return NiAnimationKey::FLOATKEY;
}

// @f4 0x141c1e0f0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:75
namespace ns_NiFloatInterpolator_GetKeyArray {
// Returns the key array of the float interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    void* NiFloatInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

void* NiFloatInterpolator::NiFloatInterpolator_GetKeyArray(uint16_t usChannel) const
{
    if (m_spFloatData == NULL)
        return NULL;
    return m_spFloatData->m_pkKeys;
}
}   // namespace ns_NiFloatInterpolator_GetKeyArray

// @f4 0x141c1e110  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:90
namespace ns_NiFloatInterpolator_GetKeyStride {
// Returns the size of one key of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint8_t NiFloatInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

uint8_t NiFloatInterpolator::NiFloatInterpolator_GetKeyStride(uint16_t usChannel) const
{
    if (m_spFloatData == NULL)
        return 0;
    return m_spFloatData->m_ucKeySize;
}
}   // namespace ns_NiFloatInterpolator_GetKeyStride

// @f4 0x141c1e240  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:164
namespace ns_NiFloatInterpolator_GuaranteeTimeRange {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiFloatData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).

// Makes a float data's keys cover a time range.
void NiFloatData_GuaranteeKeysAtStartAndEnd(NiFloatData* data, float start, float end);

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiFloatInterpolator : public NiObject
{
public:
    void NiFloatInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x10];
    NiFloatData* m_spFloatData;
};

void NiFloatInterpolator::NiFloatInterpolator_GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spFloatData)
        NiFloatData_GuaranteeKeysAtStartAndEnd(m_spFloatData, fStartTime, fEndTime);
}
}   // namespace ns_NiFloatInterpolator_GuaranteeTimeRange

// @f4 0x141c1e260  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:177
namespace ns_NiFloatInterpolator_GetSequenceInterpolator {

template <class T> class NiPointer_141c1e260 {
public:
    NiPointer_141c1e260() : m_pObject(0) {}
    ~NiPointer_141c1e260()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer_141c1e260& operator=(const NiPointer_141c1e260& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiFloatData_c1e260 : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>& spnewFloatData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiFloatInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fFloatValue;
    NiPointer_141c1e260<NiFloatData_c1e260> m_spFloatData;
    unsigned int m_uiLastIdx;
};

void NiFloatData_GetSequenceData(NiFloatData_c1e260* data, float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>* spnewFloatData) throw();

// src: PC_PDB_2019 0x141c1e260
NiInterpolator* NiFloatInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiFloatInterpolator* pseqInterp = static_cast<NiFloatInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spFloatData && pseqInterp) {
        NiPointer_141c1e260<NiFloatData_c1e260> spnewFloatData;
        NiFloatData_GetSequenceData(m_spFloatData.operator->(), aStartTime, aEndTime, &spnewFloatData);
        pseqInterp->m_spFloatData = spnewFloatData;
        pseqInterp->m_uiLastIdx = 0;
    }
    return pseqInterp;
}
}   // namespace ns_NiFloatInterpolator_GetSequenceInterpolator

// @f4 0x141c1e320  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:242
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatInterpolator_CreateObject();

void CreateNS_NiFloatInterpolator_Create(void)
{
    NiFloatInterpolator_CreateObject();
    return;
}

// @f4 0x141c1e330
namespace ns_NiFloatInterpolator_dtor {
struct NiFloatInterpolator { char pad00[0x20]; layout::NiPointer_NiFloatData m_spFloatData; };   // the members used here

struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiKeyBasedInterpolator_dtor(void* apThis);

void NiFloatInterpolator_dtor(NiFloatInterpolator* apThis)
{
	NiRefObject* pObject = reinterpret_cast<NiRefObject*>(apThis->m_spFloatData.m_pObject);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiFloatInterpolator_dtor

// @f4 0x141c1e360  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiFloatData_operator_assign_NiFloatInterpolator(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x141c1e3b0
namespace ns_NiFloatInterpolator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpolator@@); the reference it holds at +0x20
struct NiFloatInterpolator {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* m_spFloatData;  // 20
};

// src: RTTI (slot 0 of NiFloatInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x20 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpolator* object, unsigned int flags)
{
    NiRefObject* member = object->m_spFloatData;
    if (member && _InterlockedDecrement(&member->m_uiRefCount) == 0) {
        member->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiFloatInterpolator_scalar_deleting_dtor

// @f4 0x141c1e480  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:27
namespace ns_NiFloatInterpolator_GetRTTI {
extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpolator::GetRTTI() const
{
    return &NiFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiFloatInterpolator_GetRTTI

// @f4 0x141c1e490  gamebryo/corelibs/nianimation/NiInterpolator.h:98
// NiFloatInterpolator virtual slot 58: returns zero.
int NiInterpolator_IsNiBoolInterpolator()
{
    return 0;
}

// @f4 0x141c1e4a0  gamebryo/corelibs/nianimation/NiFloatInterpolator.inl:22
namespace ns_NiFloatInterpolator_SetFloatData {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct NiFloatData
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct NiFloatInterpolator
{
    uint8_t unknown000[0x20];
    NiFloatData* m_spFloatData;
    void SetFloatData(NiFloatData* object);
};

void NiFloatInterpolator::SetFloatData(NiFloatData* pkFloatData)
{
    NiFloatData* oldObject = m_spFloatData;
    if (oldObject != pkFloatData)
    {
        if (pkFloatData != NULL)
            _InterlockedIncrement(&pkFloatData->m_uiRefCount);
        m_spFloatData = pkFloatData;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->m_uiRefCount) == 0)
                oldObject->DeleteThis();
        }
    }
}
}   // namespace ns_NiFloatInterpolator_SetFloatData

// @f4 0x141c1e4e0  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:85
void NiInterpolator_Update_NiColorA();

void NiFloatInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c1e4f0  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:84
void NiInterpolator_Update_NiPoint3();

void NiFloatInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c1e500  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:86
void NiInterpolator_Update_NiQuatTransform();

void NiFloatInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c1e510  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:83
void NiInterpolator_Update_NiQuaternion();

void NiFloatInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c1e520  gamebryo/corelibs/nianimation/NiFloatInterpolator.h:82
void NiInterpolator_Update_bool();

void NiFloatInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0a40  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpolator type by name.  src: STRING "NiFloatInterpolator"
void init_NiFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpolator_ms_RTTI, "NiFloatInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
