// Functions of gamebryo/corelibs/nimain/NiObjectNET in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#include <windows.h>
#include "BSSpinLock.h"
#include "shared/Member10_Object.h"
#include "NiObject.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "NiExtraData.h"
#include "layout/NiPointer_NiTimeController.h"

// @f4 0x141b974b0  gamebryo/corelibs/nimain/NiObjectNET.cpp:347
namespace ns_NiObjectNET_LoadBinary {
struct NiObjectNET;

struct NiObjectNET
{
	char pad00[0x10];
	Member10_Object m_kName;
};

void NiObject_LoadBinary();
void NiStream_LoadFixedString(unsigned __int64, void*);
void NiStream_ReadMultipleLinkIDs(unsigned __int64);
void NiStream_ReadLinkID(unsigned __int64);

void NiObjectNET_LoadBinary(NiObjectNET* apThis, unsigned __int64 kStream)
{
	NiObject_LoadBinary();
	NiStream_LoadFixedString(kStream, &apThis->m_kName);
	NiStream_ReadMultipleLinkIDs(kStream);
	NiStream_ReadLinkID(kStream);
}
}   // namespace ns_NiObjectNET_LoadBinary

// @f4 0x141b97500  gamebryo/corelibs/nimain/NiObjectNET.cpp:360
namespace ns_NiObjectNET_LinkObject {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct NiTimeController
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};


struct Stream_141b97500;
struct NiObjectNET
{
    char pad00[0x18];
    NiTimeController* m_spControllers;    // 0x18
    NiExtraDataContainer* pExtra;     // 0x20
};

void NiObject_LinkObject(NiObjectNET* self, Stream_141b97500* stream) throw();
uint32_t NiStream_GetNumberOfLinkIDs(Stream_141b97500* stream) throw();
NiExtraDataContainer* NiExtraDataContainer_ctor(void* memory, uint32_t count) throw();
void NiExtraDataContainer_LinkObject(NiExtraDataContainer* extra, Stream_141b97500* stream, uint32_t count) throw();
NiTimeController* NiStream_GetObjectFromLinkID(Stream_141b97500* stream) throw();

void NiObjectNET_LinkObject(NiObjectNET* self, Stream_141b97500* kStream)
{
    NiObject_LinkObject(self, kStream);
    uint32_t uiSize = NiStream_GetNumberOfLinkIDs(kStream);
    if (uiSize)
    {
        if (!self->pExtra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            self->pExtra = memory ? NiExtraDataContainer_ctor(memory, uiSize) : 0;
        }
        NiExtraDataContainer_LinkObject(self->pExtra, kStream, uiSize);
    }
    NiTimeController* newObj = NiStream_GetObjectFromLinkID(kStream);
    NiTimeController* old = self->m_spControllers;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->m_uiRefCount);
        self->m_spControllers = newObj;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiObjectNET_LinkObject

// @f4 0x141b975d0  gamebryo/corelibs/nimain/NiObjectNET.cpp:379
namespace ns_NiObjectNET_RegisterStreamables {
class NiStream;

// src: Gamebryo (NiObject: RegisterStreamables is vtable slot 29)
class NiTimeController {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: Gamebryo (NiStream: slot 7 registers a fixed string)
class NiStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual bool RegisterFixedString(const void* name);
};

// src: RTTI (.?AVNiObjectNET@@); the fields this function registers
struct NiObjectNET {
    uint8_t unk00[0x10];
    uint8_t m_kName[8];               // 10 (a BSFixedString)
    NiTimeController* m_spControllers;  // 18
    void* pExtra;               // 20
};

bool NiObject_RegisterStreamables(NiObjectNET* object, NiStream& stream);   // NiObject::RegisterStreamables
void NiExtraDataContainer_RegisterStreamables(void* extraData, NiStream& stream);                 // registers the extra data

// src: RTTI (slot 29 of NiObjectNET's vtable) and Gamebryo (NiObjectNET::RegisterStreamables): the base object, the
// name, the extra data and the controller.
bool RegisterStreamables(NiObjectNET* object, NiStream& kStream)
{
    if (!NiObject_RegisterStreamables(object, kStream)) {
        return false;
    }
    if (!kStream.RegisterFixedString(object->m_kName)) {
        return false;
    }
    if (object->pExtra) {
        NiExtraDataContainer_RegisterStreamables(object->pExtra, kStream);
    }
    if (object->m_spControllers) {
        object->m_spControllers->RegisterStreamables(kStream);
    }
    return true;
}
}   // namespace ns_NiObjectNET_RegisterStreamables

// @f4 0x141b97640  gamebryo/corelibs/nimain/NiObjectNET.cpp:405
namespace ns_NiObjectNET_SaveBinary {
struct NiStream;
struct NiObjectNET;
struct NiExtraDataList;
struct NiTimeController;

void NiObject_SaveBinary(NiObjectNET* object, NiStream* stream);
void NiStream_SaveFixedString(NiStream* stream, void* name);
void NiExtraDataContainer_SaveBinary(NiExtraDataList* list, NiStream* stream);

// Binary output with a running byte position.
struct NiBinaryStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(const void* data, uint32_t size);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 0x08
    uint64_t Write(const void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// Animation controller attached to an object; controllers form a chain.
struct NiTimeController
{
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual bool IsStreamable();  // slot 48

    uint8_t pad08[0x40 - 0x08];
    NiTimeController* m_spNext;  // 0x40
};

// Stream that objects save themselves into.
struct NiStream
{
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
    virtual void SaveLinkID(NiTimeController* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryStream* m_pkOstr;  // 0x3a0
};

// Base of named scene objects.
struct NiObjectNET
{
    virtual void Slot0();

    void NiObjectNET_SaveBinary(NiStream& stream);

    uint8_t pad08[0x10 - 0x08];
    uint8_t m_kName[0x08];               // 0x10
    NiTimeController* m_spControllers;    // 0x18
    NiExtraDataList* pExtra;       // 0x20
};

// Saves the base object, the name and the extra data (or an empty count),
// then links the first controller that is streamable.
void NiObjectNET::NiObjectNET_SaveBinary(NiStream& kStream)
{
    NiObject_SaveBinary(this, &kStream);
    NiStream_SaveFixedString(&kStream, m_kName);
    if (pExtra)
    {
        NiExtraDataContainer_SaveBinary(pExtra, &kStream);
    }
    else
    {
        NiBinaryStream* writer = kStream.m_pkOstr;
        uint32_t count = 0;
        writer->Write(&count, 4);
    }
    NiTimeController* pkController = m_spControllers;
    while (pkController && !pkController->IsStreamable())
        pkController = pkController->m_spNext;
    kStream.SaveLinkID(pkController);
}
}   // namespace ns_NiObjectNET_SaveBinary

// @f4 0x141b976f0  gamebryo/corelibs/nimain/NiObjectNET.cpp:432
extern "C" bool NiObject_IsEqual(void* self, void* other);
extern "C" int NiTimeController_ItemsInList(void* self);

struct Cls_141b976f0 {
    uint8_t unk00[0x10];
    void* m_kName;
    void* m_spControllers;
};

extern "C" bool NiObjectNET_IsEqual(Cls_141b976f0* self, Cls_141b976f0* other)
{
    if (!NiObject_IsEqual(self, other)) {
        return false;
    }
    if (self->m_kName != other->m_kName) {
        return false;
    }
    void* pkControl0 = self->m_spControllers;
    void* pkControl1 = other->m_spControllers;
    int ebp;
    if (pkControl0 != nullptr) {
        ebp = NiTimeController_ItemsInList(pkControl0);
    } else {
        ebp = 0;
    }
    int esi;
    if (pkControl1 != nullptr) {
        esi = NiTimeController_ItemsInList(pkControl1);
    } else {
        esi = 0;
    }
    if (ebp != esi) {
        return false;
    }
    while (pkControl0 != nullptr && pkControl1 != nullptr) {
        bool r = reinterpret_cast<NiTimeController*>(pkControl0)->IsEqual(reinterpret_cast<NiObject*>(pkControl1));
        if (!r) {
            return false;
        }
        pkControl0 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pkControl0) + 0x40);
        pkControl1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pkControl1) + 0x40);
    }
    return true;
}

// @f4 0x141b977b0  gamebryo/corelibs/nimain/NiObjectNET.cpp:38
namespace ns_NiObjectNET_dtor {
extern "C" void NiObjectNET_RemoveAllExtraData(void* self);
extern "C" void BSFixedString_dtor(void* string);

extern "C" uint8_t NiObjectNET_vftable[];
extern "C" uint8_t NiRefObject_vftable[];
extern "C" volatile long NiRefObject_ms_uiObjects;

// A reference-counted object.  src: reasoned name
struct NiRefObject
{
    virtual void m_vfunc00();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 0x08
};

// The net object being destroyed.  src: reasoned name
struct NiObjectNET
{
    void* m_pVtable;        // 0x00
    uint64_t m_uField08;    // 0x08
    uint8_t m_kName[8]; // 0x10
    NiRefObject* m_spControllers;  // 0x18
};

// src: reasoned name — destroys the net object.
void NiObjectNET_dtor(NiObjectNET* self)
{
    self->m_pVtable = NiObjectNET_vftable;
    NiObjectNET_RemoveAllExtraData(self);

    NiRefObject* object = self->m_spControllers;
    if (object)
    {
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    BSFixedString_dtor(self->m_kName);

    self->m_pVtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiObjectNET_dtor

// @f4 0x141b97810  gamebryo/corelibs/nimain/NiObjectNET.cpp:105
namespace ns_NiObjectNET_SetName {
struct NiObjectNET;

struct NiObjectNET
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void SetName();
};

void BSFixedString_operator_assign(void*);

void NiObjectNET::SetName()
{
    BSFixedString_operator_assign(&m10);
}
}   // namespace ns_NiObjectNET_SetName

// @f4 0x141b97820  gamebryo/corelibs/nimain/NiObjectNET.cpp:109
namespace ns_NiObjectNET_SetName_2 {
struct NiObjectNET;

struct NiObjectNET
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void SetName();
};

void BSFixedString_operator_assign_2(void*);

void NiObjectNET::SetName()
{
    BSFixedString_operator_assign_2(&m10);
}
}   // namespace ns_NiObjectNET_SetName_2

// @f4 0x141b97830  gamebryo/corelibs/nimain/NiObjectNET.cpp:150
// src: PDB 1.10.155 name NiObjectNET::AddExtraData.
struct NamedEntry;

extern int BSFixedString_QLength(const char* const* name);
extern const char** NiExtraData_GetName(NamedEntry* entry);
extern void NiExtraData_SetName(NamedEntry* entry, const char* const* name);
extern bool NiObjectNET_InsertExtraData(void* registry, NamedEntry* entry);

// description (ours): (names an unnamed entry, or checks its name agrees, before adding it)
bool NiObjectNET_AddExtraData(void* registry, const char* const* name, NamedEntry* entry)
{
    if (!BSFixedString_QLength(name))
        return false;
    if (!entry)
        return false;
    if (!BSFixedString_QLength(NiExtraData_GetName(entry)))
        NiExtraData_SetName(entry, name);
    else if (*name != *NiExtraData_GetName(entry))
        return false;
    return NiObjectNET_InsertExtraData(registry, entry);
}

// @f4 0x141b978c0  gamebryo/corelibs/nimain/NiObjectNET.cpp:177
namespace ns_NiObjectNET_AddExtraData {

// src: PDB 1.10.155
const struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};



// src: PDB 1.10.155
template <unsigned int SIZE>
class BSStaticStringT
{
public:
    BSStaticStringT()
        : pString(nullptr)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    char pMemberString[SIZE];
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    bool AddExtraData(NiExtraData* pkExtra);

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

void BSsprintf_char_uint64(char* pcBuffer, size_t uiSize, const char* pcFormat, ...);  // BSsprintf
bool BSStringT_char_256_FixedLengthMemoryManagementPol_Set(void* pString, const char* pcText, size_t uiLength);       // BSStringT<char,256,FixedLengthMemoryManagementPol>::Set
unsigned short NiObjectNET_GetExtraDataSize(const NiObjectNET* pObject);                     // NiObjectNET::GetExtraDataSize
void* BSFixedString_ctor_char(void* pString, const char* pcText);                       // BSFixedString::BSFixedString
void BSFixedString_dtor(void* pString);                                            // BSFixedString::~BSFixedString
unsigned int BSFixedString_QLength(const void* pString);                              // BSFixedString::QLength
const BSFixedString* NiExtraData_GetName(NiExtraData* pkExtra);                     // NiExtraData::GetName
void NiExtraData_SetName(NiExtraData* pkExtra, const void* pkName);                 // NiExtraData::SetName
bool NiObjectNET_InsertExtraData(NiObjectNET* pObject, NiExtraData* pkExtra);               // NiObjectNET::InsertExtraData
void* BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(void* pString, const char* pcText);                       // BSStringT<char,256,FixedLengthMemoryManagementPol>::operator+=

bool NiObjectNET::AddExtraData(NiExtraData* pkExtra)
{
    if (pkExtra == nullptr)
        return false;

    if (BSFixedString_QLength(NiExtraData_GetName(pkExtra)) == 0)
    {
        const char* pcRTTI = pkExtra->GetRTTI()->m_pcName;
        if (pcRTTI != nullptr && strlen(pcRTTI) != 0)
        {
            unsigned __int16 usExtraDataSize = NiObjectNET_GetExtraDataSize(this);
            BSStaticStringT<256> tstring;
            char pcSuffix[6];
            BSsprintf_char_uint64(pcSuffix, sizeof(pcSuffix), "ED%03u", usExtraDataSize);

            const char* pcFound = strstr(pcRTTI, "ExtraData");
            unsigned int uiLength = (pcFound > pcRTTI) ? (unsigned int)(pcFound - pcRTTI) : 0;
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(&tstring, pcRTTI, uiLength);
            BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(&tstring, pcSuffix);

            const char* pcText = (tstring.pString != nullptr) ? tstring.pString : "";
            BSFixedString kName;
            void* pkName = BSFixedString_ctor_char(&kName, pcText);
            NiExtraData_SetName(pkExtra, pkName);
            BSFixedString_dtor(&kName);
        }
    }

    return NiObjectNET_InsertExtraData(this, pkExtra);
}
}   // namespace ns_NiObjectNET_AddExtraData

// @f4 0x141b97a10  gamebryo/corelibs/nimain/NiObjectNET.cpp:223
namespace ns_NiObjectNET_GetExtraData {
int BSFixedString_QLength(const char* s);
#ifdef __clang__
// BSXFlags::Find consumes the entire pointer, including the high 32 bits.
void* NiExtraDataContainer_FindExtra(void* target, const char* s)
    __asm__("?NiExtraDataContainer_FindExtra@ns_NiObjectNET_GetExtraData@@YAHPEAXPEBD@Z");
#else
int NiExtraDataContainer_FindExtra(void* target, const char* s);
#endif

struct NiObjectNET
{
    char pad0[0x20];
    void* target;   // 0x20

#ifdef __clang__
    void* NiObjectNET_GetExtraData(const char* name)
        __asm__("?NiObjectNET_GetExtraData@NiObjectNET@ns_NiObjectNET_GetExtraData@@QEAAHPEBD@Z");
#else
    int NiObjectNET_GetExtraData(const char* name);
#endif
};

#ifdef __clang__
void*
#else
int
#endif
NiObjectNET::NiObjectNET_GetExtraData(const char* kKey)
{
    if (BSFixedString_QLength(kKey) && target)
        return NiExtraDataContainer_FindExtra(target, kKey);
    return 0;
}
}   // namespace ns_NiObjectNET_GetExtraData

// @f4 0x141b97a60  gamebryo/corelibs/nimain/NiObjectNET.cpp:235


class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;

    bool RemoveExtraData(const BSFixedString& key);
};


// src: PC_PDB_2019 0x141b97a60
bool NiObjectNET::RemoveExtraData(const BSFixedString& key)
{
    if (!key.QLength())
        return false;
    return pExtra ? pExtra->RemoveExtra(key) : false;
}

// @f4 0x141b97ae0  gamebryo/corelibs/nimain/NiObjectNET.cpp:253
namespace ns_NiObjectNET_RemoveAllExtraData {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct NiExtraDataContainer {
    uint8_t unk00[0x18];
    BSReadWriteLock lock18;
};

struct NiObjectNET {
    uint8_t unk00[0x20];
    NiExtraDataContainer* pExtra;
    void RemoveAllExtraData();
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(NiExtraDataContainer* s);
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* p);
}

void NiObjectNET::RemoveAllExtraData() {
    NiExtraDataContainer* s = pExtra;
    if (s) {
        {
            AutoWriteLock guard(&s->lock18);
        }
        BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(s);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(s, false);
        pExtra = 0;
    }
}
}   // namespace ns_NiObjectNET_RemoveAllExtraData

// @f4 0x141b97b70  gamebryo/corelibs/nimain/NiObjectNET.cpp:265
namespace ns_NiObjectNET_PrependController {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();      // 0x08
    volatile long m_uiRefCount;
};

struct NiPointer_NiTimeController
{
    NiPointer_NiTimeController& operator=(NiRefObject* other)
    {
        NiRefObject* old = m_pObject;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->m_uiRefCount);
            m_pObject = other;
            if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    NiRefObject* m_pObject;
};

struct NiTimeController : public NiRefObject
{
    char pad0C[0x40 - 0x10];
    NiPointer_NiTimeController m_spNext;         // 0x40
};

struct NiObjectNET
{
    char pad00[0x18];
    NiPointer_NiTimeController m_spControllers;         // 0x18
    void NiObjectNET_PrependController(NiTimeController* newChild, void* unused);
};

void NiObjectNET::NiObjectNET_PrependController(NiTimeController* pkControl, void* unused)
{
    if (pkControl)
    {
        pkControl->m_spNext = m_spControllers.m_pObject;
        m_spControllers = pkControl;
    }
}
}   // namespace ns_NiObjectNET_PrependController

// @f4 0x141b97bf0  gamebryo/corelibs/nimain/NiObjectNET.cpp:277
namespace ns_NiObjectNET_SetControllers {
// A reference-counted object that frees itself.  src: reasoned name
struct NiTimeController {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long m_uiRefCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct NiObjectNET {
    char unknown000[0x18];
    NiTimeController* m_spControllers;

    void NiObjectNET_SetControllers(NiTimeController* other);
};

// Takes a reference to the new object and releases the old one.
void NiObjectNET::NiObjectNET_SetControllers(NiTimeController* pkControl)
{
    NiTimeController* old = m_spControllers;
    if (old != pkControl) {
        if (pkControl)
            _InterlockedIncrement(&pkControl->m_uiRefCount);
        m_spControllers = pkControl;
        if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiObjectNET_SetControllers

// @f4 0x141b97d20  gamebryo/corelibs/nimain/NiObjectNET.cpp:324
namespace ns_NiObjectNET_RemoveAllControllers {
struct NiObjectNET { char pad00[0x18]; layout::NiPointer_NiTimeController m_spControllers; };   // the members used here

class DispatchInterface141b97d20_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void DeleteThis() = 0;
};

void NiObjectNET_RemoveAllControllers(NiObjectNET* self)
{
    NiTimeController* value1 = self->m_spControllers.m_pObject;
    if (value1 == 0) {
        return;
    }
    self->m_spControllers.m_pObject = nullptr;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(&value1->m_uiRefCount)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141b97d20_1d*>(value1)->DeleteThis();
    return;
}
}   // namespace ns_NiObjectNET_RemoveAllControllers

// @f4 0x141b97d50  gamebryo/corelibs/nimain/NiObjectNET.cpp:128
namespace ns_NiObjectNET_InsertExtraData {
struct NiObjectNET;

struct NiObjectNET
{
	char pad00[0x20];
	unsigned __int64 pExtra;
    unsigned char InsertExtraData(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiExtraDataContainer_ctor(unsigned __int64, unsigned int);
void NiExtraDataContainer_Add(unsigned __int64, unsigned __int64);

unsigned char NiObjectNET::InsertExtraData(unsigned __int64 pkExtra)
{
	if (!pkExtra)
	{
	return 0;
	}
	if (!pExtra)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = NiExtraDataContainer_ctor(r1, 1);
	v0 = r2;
	}
	pExtra = v0;
	}
	NiExtraDataContainer_Add(pExtra, pkExtra);
	return 1;
}
}   // namespace ns_NiObjectNET_InsertExtraData

// @f4 0x141b97e00  gamebryo/corelibs/nimain/NiObjectNET.cpp:329
namespace ns_NiObjectNET_GetController {
// Walks the chain of objects starting at +0x18 (linked through +0x40) and returns the first one whose RTTI chain
// contains a_type, or null.

struct NiRTTI
{
	const char* m_pcName;      // 00
	const NiRTTI* m_pkBaseRTTI;    // 08
};

class NiTimeController
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI();  // 10

	uint64_t unk08;       // 08
	uint64_t unk10;       // 10
	uint64_t unk18;       // 18
	uint64_t unk20;       // 20
	uint64_t unk28;       // 28
	uint64_t unk30;       // 30
	uint64_t m_pkTarget;       // 38
	NiTimeController* m_spNext;  // 40
};

struct NiObjectNET
{
	NiTimeController* NiObjectNET_GetController(const NiRTTI* a_type);

	uint64_t unk00;       // 00
	uint64_t unk08;       // 08
	uint64_t m_kName;       // 10
	NiTimeController* m_spControllers;  // 18
};

NiTimeController* NiObjectNET::NiObjectNET_GetController(const NiRTTI* pkRTTI)
{
	for (NiTimeController* pkCtrl = m_spControllers; pkCtrl; pkCtrl = pkCtrl->m_spNext) {
		for (const NiRTTI* rtti = pkCtrl->GetRTTI(); rtti; rtti = rtti->m_pkBaseRTTI) {
			if (rtti == pkRTTI)
				return pkCtrl;
		}
	}
	return 0;
}
}   // namespace ns_NiObjectNET_GetController

// @f4 0x141b97e60  gamebryo/corelibs/nimain/NiObjectNET.cpp:427
void NiObject_PostLinkObject();

void NiObjectNET_PostLinkObject(void)
{
    NiObject_PostLinkObject();
    return;
}

// @f4 0x141b97e70  gamebryo/corelibs/nimain/NiObjectNET.cpp:85
class Cloning_141b97e70;

class Child_141b97e70
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void ProcessClone(Cloning_141b97e70* cloning);   // 0x100
};

class Cloning_141b97e70;
struct Other_141b97e70;

// src: RTTI (NiProperty, virtual slot 32: ProcessClone)
class NiProperty
{
public:
    char pad00[0x18];
    Child_141b97e70* m_spControllers;       // 0x18
    Other_141b97e70* pExtra;       // 0x20

    void NiObjectNET_ProcessClone(Cloning_141b97e70* cloning);
};

void NiObject_ProcessClone(NiProperty* self, Cloning_141b97e70* cloning);
void NiExtraDataContainer_ProcessClone(Other_141b97e70* other, Cloning_141b97e70* cloning);

void NiProperty::NiObjectNET_ProcessClone(Cloning_141b97e70* cloning)
{
    NiObject_ProcessClone(this, cloning);
    if (pExtra)
        NiExtraDataContainer_ProcessClone(pExtra, cloning);
    if (m_spControllers)
        m_spControllers->ProcessClone(cloning);
}

// @f4 0x141b97ec0  gamebryo/corelibs/nimain/NiObjectNET.cpp:485
namespace ns_NiObjectNET_MoveExtraDataFrom {
extern "C" void NiExtraDataContainer_MoveExtras(void* dst, void* src);
extern "C" void NiObjectNET_RemoveAllExtraData(void* self);

class NiExtraDataContainer;
struct NiObjectNET {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    void* pExtra;
};

extern "C" void NiObjectNET_MoveExtraDataFrom(NiObjectNET* self, NiObjectNET& arFrom)
{
    void* otherPtr = arFrom.pExtra;
    if (otherPtr != nullptr) {
        void* selfPtr = self->pExtra;
        if (selfPtr != nullptr) {
            NiExtraDataContainer_MoveExtras(selfPtr, otherPtr);
            NiObjectNET_RemoveAllExtraData(&arFrom);
            return;
        }
        arFrom.pExtra = nullptr;
        self->pExtra = otherPtr;
    }
}
}   // namespace ns_NiObjectNET_MoveExtraDataFrom

// @f4 0x141b97f10  gamebryo/corelibs/nimain/NiObjectNET.cpp:34
namespace ns_NiObjectNET_ctor {

struct NiObjectNET
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString m_kName;
	unsigned __int64 m_spControllers;
	unsigned __int64 pExtra;
};
void NiObject_ctor(NiObjectNET* apThis);
extern void* NiObjectNET_vftable[];
void BSFixedString_ctor(void* apThis);

NiObjectNET* NiObjectNET_ctor(NiObjectNET* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiObjectNET_vftable;
	BSFixedString_ctor(&apThis->m_kName);
	apThis->m_spControllers = 0;
	apThis->pExtra = 0;
	return apThis;
}
}   // namespace ns_NiObjectNET_ctor

// @f4 0x141b97fe0  bscore/bsstring.h:978
void BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_256_operator_add_assign(void* apThis)
{
	BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}

// @f4 0x141b98000  bscore/bsstring.h:869
extern "C" {
bool __fastcall BSStringT_char_256_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct BSStringT_141b98000 {
    uint8_t pMemberString[0x100];
    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;

    uint32_t Length() const {
        if (sLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return sLen;
    }

    BSStringT_141b98000& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141b98000
BSStringT_141b98000& BSStringT_141b98000::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t uitotalLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = sMaxLen;
        if (uitotalLen >= maxLen) {
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(this, pData, uitotalLen);
            maxLen = sMaxLen;
            size_t cap = maxLen - 1;
            uitotalLen = (uitotalLen < cap) ? uitotalLen : cap;
            addLen = uitotalLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[uitotalLen] = 0;
            sLen = static_cast<uint16_t>(uitotalLen <= 0xffff ? uitotalLen : 0xffff);
        } else {
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}

// @f4 0x141b98190
namespace ns_NiObjectNET_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member deleting teardown; target adds pre-cleanup, fixed string lifetime and global object-count decrement.
struct NiRefObject {virtual void slot0();virtual void DeleteThis();long m_uiRefCount;};inline void Release(NiRefObject* p){if(p && !_InterlockedDecrement(&p->m_uiRefCount))p->DeleteThis();}
struct BSFixedString {void* pData;~BSFixedString();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern long NiRefObject_ms_uiObjects;extern const unsigned char NiObjectNET_vftable[],NiRefObject_vftable[];
// src: original RTTI NiObjectNET and NiRefObject vtable transitions. Explicit ABI storage prefix.
struct NiObjectNET {const void* vtable;long m_uiRefCount;unsigned fieldc;BSFixedString m_kName;NiRefObject* m_spControllers;void NiObjectNET_RemoveAllExtraData();NiObjectNET* NiObjectNET_scalar_deleting_dtor(unsigned);};
NiObjectNET* NiObjectNET::NiObjectNET_scalar_deleting_dtor(unsigned flags){vtable=NiObjectNET_vftable;NiObjectNET_RemoveAllExtraData();Release(m_spControllers);m_kName.~BSFixedString();vtable=NiRefObject_vftable;_InterlockedDecrement(&NiRefObject_ms_uiObjects);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_NiObjectNET_scalar_deleting_dtor

// @f4 0x141b98380  gamebryo/corelibs/nimain/NiObjectNET.h:63
namespace ns_NiObjectNET_GetRTTI {
extern const NiRTTI NiObjectNET_ms_RTTI;

class NiObjectNET {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiObjectNET::GetRTTI() const
{
    return &NiObjectNET_ms_RTTI;
}
}   // namespace ns_NiObjectNET_GetRTTI

// @f4 0x141b98390  bscore/bsstring.h:514
struct NameHolder
{
    char pad[0x100];
    const char* name;
    uint16_t sLen;

    uint64_t BSStringT_char_256_FixedLengthMemoryManagementPol_QLength() const;
};

uint64_t NameHolder::BSStringT_char_256_FixedLengthMemoryManagementPol_QLength() const
{
    if (sLen == 0xffff)
        return (uint32_t)strlen(name);
    return sLen;
}

// @f4 0x142aee9f0  gamebryo/corelibs/nimain/NiObjectNET.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiObjectNET_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiObjectNET type by name.  src: STRING "NiObjectNET"
void init_NiObjectNET_ms_RTTI()
{
    NiRTTI_ctor(&NiObjectNET_ms_RTTI, "NiObjectNET", &NiObject_ms_RTTI);
}
