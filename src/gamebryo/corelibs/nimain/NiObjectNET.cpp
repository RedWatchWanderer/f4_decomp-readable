// Functions of gamebryo/corelibs/nimain/NiObjectNET in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x141b974b0
namespace ns_NiObjectNET_LoadBinary {
struct Object;

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void NiObject_LoadBinary();
void NiStream_LoadFixedString(unsigned __int64, void*);
void NiStream_ReadMultipleLinkIDs(unsigned __int64);
void NiStream_ReadLinkID(unsigned __int64);

void NiObjectNET_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiObject_LoadBinary();
	NiStream_LoadFixedString(auiArg1, &apThis->k10);
	NiStream_ReadMultipleLinkIDs(auiArg1);
	NiStream_ReadLinkID(auiArg1);
}
}   // namespace ns_NiObjectNET_LoadBinary

// @f4 0x141b97500
namespace ns_NiObjectNET_LinkObject {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct NiRefObject_141b97500
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
};

struct ExtraData_141b97500 { char pad[0x20]; };

struct Stream_141b97500;
struct Object_141b97500
{
    char pad00[0x18];
    NiRefObject_141b97500* held;    // 0x18
    ExtraData_141b97500* extra;     // 0x20
};

void NiObject_LinkObject(Object_141b97500* self, Stream_141b97500* stream) throw();
uint32_t NiStream_GetNumberOfLinkIDs(Stream_141b97500* stream) throw();
ExtraData_141b97500* NiExtraDataContainer_ctor(void* memory, uint32_t count) throw();
void NiExtraDataContainer_LinkObject(ExtraData_141b97500* extra, Stream_141b97500* stream, uint32_t count) throw();
NiRefObject_141b97500* NiStream_GetObjectFromLinkID(Stream_141b97500* stream) throw();

void NiObjectNET_LinkObject(Object_141b97500* self, Stream_141b97500* stream)
{
    NiObject_LinkObject(self, stream);
    uint32_t count = NiStream_GetNumberOfLinkIDs(stream);
    if (count)
    {
        if (!self->extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            self->extra = memory ? NiExtraDataContainer_ctor(memory, count) : 0;
        }
        NiExtraDataContainer_LinkObject(self->extra, stream, count);
    }
    NiRefObject_141b97500* newObj = NiStream_GetObjectFromLinkID(stream);
    NiRefObject_141b97500* old = self->held;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->held = newObj;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
}
}   // namespace ns_NiObjectNET_LinkObject

// @f4 0x141b975d0
namespace ns_NiObjectNET_RegisterStreamables {
class NiObjectNETStream;

// src: Gamebryo (NiObject: RegisterStreamables is vtable slot 29)
class NiObjectNETExtra {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool v29(NiObjectNETStream& stream);
};

// src: Gamebryo (NiStream: slot 7 registers a fixed string)
class NiObjectNETStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual bool v07(const void* name);
};

// src: RTTI (.?AVNiObjectNET@@); the fields this function registers
struct NiObjectNETStreamView {
    uint8_t unk00[0x10];
    uint8_t name[8];               // 10 (a BSFixedString)
    NiObjectNETExtra* controller;  // 18
    void* extraData;               // 20
};

bool NiObject_RegisterStreamables(NiObjectNETStreamView* object, NiObjectNETStream& stream);   // NiObject::RegisterStreamables
void NiExtraDataContainer_RegisterStreamables(void* extraData, NiObjectNETStream& stream);                 // registers the extra data

// src: RTTI (slot 29 of NiObjectNET's vtable) and Gamebryo (NiObjectNET::RegisterStreamables): the base object, the
// name, the extra data and the controller.
bool RegisterStreamables(NiObjectNETStreamView* object, NiObjectNETStream& stream)
{
    if (!NiObject_RegisterStreamables(object, stream)) {
        return false;
    }
    if (!stream.v07(object->name)) {
        return false;
    }
    if (object->extraData) {
        NiExtraDataContainer_RegisterStreamables(object->extraData, stream);
    }
    if (object->controller) {
        object->controller->v29(stream);
    }
    return true;
}
}   // namespace ns_NiObjectNET_RegisterStreamables

// @f4 0x141b97640
namespace ns_NiObjectNET_SaveBinary {
struct NiStream;
struct NiObjectNET;
struct NiExtraDataList;
struct NiTimeController;

void NiObject_SaveBinary(NiObjectNET* object, NiStream* stream);
void NiStream_SaveFixedString(NiStream* stream, void* name);
void NiExtraDataContainer_SaveBinary(NiExtraDataList* list, NiStream* stream);

// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Animation controller attached to an object; controllers form a chain.
struct NiTimeController
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual bool IsStreamable();  // slot 48

    uint8_t pad08[0x40 - 0x08];
    NiTimeController* next;  // 0x40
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
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiTimeController* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryWriter* writer;  // 0x3a0
};

// Base of named scene objects.
struct NiObjectNET
{
    virtual void Slot0();

    void NiObjectNET_SaveBinary(NiStream* stream);

    uint8_t pad08[0x10 - 0x08];
    uint8_t name[0x08];               // 0x10
    NiTimeController* controllers;    // 0x18
    NiExtraDataList* extraData;       // 0x20
};

// Saves the base object, the name and the extra data (or an empty count),
// then links the first controller that is streamable.
void NiObjectNET::NiObjectNET_SaveBinary(NiStream* stream)
{
    NiObject_SaveBinary(this, stream);
    NiStream_SaveFixedString(stream, name);
    if (extraData)
    {
        NiExtraDataContainer_SaveBinary(extraData, stream);
    }
    else
    {
        NiBinaryWriter* writer = stream->writer;
        uint32_t count = 0;
        writer->position += writer->Write(&count, 4);
    }
    NiTimeController* controller = controllers;
    while (controller && !controller->IsStreamable())
        controller = controller->next;
    stream->SaveLinkID(controller);
}
}   // namespace ns_NiObjectNET_SaveBinary

// @f4 0x141b976f0
namespace ns_NiObjectNET_IsEqual {
extern "C" bool NiObject_IsEqual(void* self, void* other);
extern "C" int NiTimeController_ItemsInList(void* self);

struct Cls_141b976f0 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
};

extern "C" bool NiObjectNET_IsEqual(Cls_141b976f0* self, Cls_141b976f0* other)
{
    if (!NiObject_IsEqual(self, other)) {
        return false;
    }
    if (self->unk10 != other->unk10) {
        return false;
    }
    void* rbx = self->unk18;
    void* rdi = other->unk18;
    int ebp;
    if (rbx != nullptr) {
        ebp = NiTimeController_ItemsInList(rbx);
    } else {
        ebp = 0;
    }
    int esi;
    if (rdi != nullptr) {
        esi = NiTimeController_ItemsInList(rdi);
    } else {
        esi = 0;
    }
    if (ebp != esi) {
        return false;
    }
    while (rbx != nullptr && rdi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[0x1f])(rbx, rdi);
        if (!r) {
            return false;
        }
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x40);
        rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x40);
    }
    return true;
}
}   // namespace ns_NiObjectNET_IsEqual

// @f4 0x141b977b0
namespace ns_NiObjectNET_dtor {
extern "C" void NiObjectNET_RemoveAllExtraData(void* self);
extern "C" void BSFixedString_dtor(void* string);

extern "C" uint8_t NiObjectNET_vftable[];
extern "C" uint8_t NiRefObject_vftable[];
extern "C" volatile long NiRefObject_ms_uiObjects;

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();

    volatile long m_uRefCount;  // 0x08
};

// The net object being destroyed.  src: reasoned name
struct NiObjectNET
{
    void* m_pVtable;        // 0x00
    uint64_t m_uField08;    // 0x08
    uint8_t m_auString10[8]; // 0x10
    RefObject* m_pField18;  // 0x18
};

// src: reasoned name — destroys the net object.
void NiObjectNET_dtor(NiObjectNET* self)
{
    self->m_pVtable = NiObjectNET_vftable;
    NiObjectNET_RemoveAllExtraData(self);

    RefObject* object = self->m_pField18;
    if (object)
    {
        if (_InterlockedDecrement(&object->m_uRefCount) == 0)
            object->m_vfunc08();
    }

    BSFixedString_dtor(self->m_auString10);

    self->m_pVtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiObjectNET_dtor

// @f4 0x141b97810
namespace ns_NiObjectNET_SetName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSFixedString_operator_assign(void*);

void NiObjectNET_SetName(Object* apArg1)
{
    BSFixedString_operator_assign(&apArg1->m10);
}
}   // namespace ns_NiObjectNET_SetName

// @f4 0x141b97820
namespace ns_NiObjectNET_SetName_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSFixedString_operator_assign_2(void*);

void NiObjectNET_SetName_2(Object* apArg1)
{
    BSFixedString_operator_assign_2(&apArg1->m10);
}
}   // namespace ns_NiObjectNET_SetName_2

// @f4 0x141b97830
namespace ns_NiObjectNET_AddExtraData_BSFixedString {
struct NamedEntry;

extern int BSFixedString_QLength(const char* const* name);
extern const char** NiExtraData_GetName(NamedEntry* entry);
extern void NiExtraData_SetName(NamedEntry* entry, const char* const* name);
extern bool NiObjectNET_InsertExtraData(void* registry, NamedEntry* entry);

// src: reasoned name (names an unnamed entry, or checks its name agrees, before adding it)
bool AddNamedEntry(void* registry, const char* const* name, NamedEntry* entry)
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
}   // namespace ns_NiObjectNET_AddExtraData_BSFixedString

// @f4 0x141b978c0
namespace ns_NiObjectNET_AddExtraData {
extern const unsigned char str_empty[];
extern const char str_ED_03u[];  // "ED%03u"
extern const char str_ExtraData[];  // "ExtraData"

// src: PDB 1.10.155
const struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: F4SE
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PDB 1.10.155
class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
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

    char m_acBuffer[SIZE];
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
    void* m_spControllers;
    void* pExtra;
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
        const char* pcName = pkExtra->GetRTTI()->m_pcName;
        if (pcName != nullptr && strlen(pcName) != 0)
        {
            unsigned __int16 usExtraDataSize = NiObjectNET_GetExtraDataSize(this);
            BSStaticStringT<256> tstring;
            char pcSuffix[6];
            BSsprintf_char_uint64(pcSuffix, sizeof(pcSuffix), str_ED_03u, usExtraDataSize);

            const char* pcFound = strstr(pcName, str_ExtraData);
            unsigned int uiLength = (pcFound > pcName) ? (unsigned int)(pcFound - pcName) : 0;
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(&tstring, pcName, uiLength);
            BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(&tstring, pcSuffix);

            const char* pcText = (tstring.pString != nullptr) ? tstring.pString : (const char*)str_empty;
            BSFixedString kName;
            void* pkName = BSFixedString_ctor_char(&kName, pcText);
            NiExtraData_SetName(pkExtra, pkName);
            BSFixedString_dtor(&kName);
        }
    }

    return NiObjectNET_InsertExtraData(this, pkExtra);
}
}   // namespace ns_NiObjectNET_AddExtraData

// @f4 0x141b97a10
namespace ns_NiObjectNET_GetExtraData {
int BSFixedString_QLength(const char* s);
#ifdef __clang__
// BSXFlags::Find consumes the entire pointer, including the high 32 bits.
void* NiExtraDataContainer_FindExtra(void* target, const char* s)
    __asm__("?NiExtraDataContainer_FindExtra@ns_NiObjectNET_GetExtraData@@YAHPEAXPEBD@Z");
#else
int NiExtraDataContainer_FindExtra(void* target, const char* s);
#endif

struct Owner_NiObjectNET_GetExtraData
{
    char pad0[0x20];
    void* target;   // 0x20

#ifdef __clang__
    void* NiObjectNET_GetExtraData(const char* name)
        __asm__("?NiObjectNET_GetExtraData@Owner_NiObjectNET_GetExtraData@ns_NiObjectNET_GetExtraData@@QEAAHPEBD@Z");
#else
    int NiObjectNET_GetExtraData(const char* name);
#endif
};

#ifdef __clang__
void*
#else
int
#endif
Owner_NiObjectNET_GetExtraData::NiObjectNET_GetExtraData(const char* name)
{
    if (BSFixedString_QLength(name) && target)
        return NiExtraDataContainer_FindExtra(target, name);
    return 0;
}
}   // namespace ns_NiObjectNET_GetExtraData

// @f4 0x141b97a60
namespace ns_NiObjectNET_RemoveExtraData {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;

    bool RemoveExtraData(const BSFixedString& key);
};

class NiExtraDataContainer {
    friend class NiObjectNET;
protected:
    bool RemoveExtra(const BSFixedString& key);
};

// src: PC_PDB_2019 0x141b97a60
bool NiObjectNET::RemoveExtraData(const BSFixedString& key)
{
    if (!key.QLength())
        return false;
    return extraData ? extraData->RemoveExtra(key) : false;
}
}   // namespace ns_NiObjectNET_RemoveExtraData

// @f4 0x141b97ae0
namespace ns_NiObjectNET_RemoveAllExtraData {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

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

struct Sub_141b97ae0 {
    uint8_t unk00[0x18];
    BSReadWriteLock lock18;
};

struct Obj_141b97ae0 {
    uint8_t unk00[0x20];
    Sub_141b97ae0* ptr20;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(Sub_141b97ae0* s);
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* p);
}

void NiObjectNET_RemoveAllExtraData(Obj_141b97ae0* self) {
    Sub_141b97ae0* s = self->ptr20;
    if (s) {
        {
            AutoWriteLock guard(&s->lock18);
        }
        BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(s);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(s, false);
        self->ptr20 = 0;
    }
}
}   // namespace ns_NiObjectNET_RemoveAllExtraData

// @f4 0x141b97b70
namespace ns_NiObjectNET_PrependController {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_141b97b70
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;
};

struct RefPtr_141b97b70
{
    RefPtr_141b97b70& operator=(RefObject_141b97b70* other)
    {
        RefObject_141b97b70* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject_141b97b70* object;
};

struct Child_141b97b70 : public RefObject_141b97b70
{
    char pad0C[0x40 - 0x10];
    RefPtr_141b97b70 owner;         // 0x40
};

struct Parent_141b97b70
{
    char pad00[0x18];
    RefPtr_141b97b70 child;         // 0x18
    void NiObjectNET_PrependController(Child_141b97b70* newChild, void* unused);
};

void Parent_141b97b70::NiObjectNET_PrependController(Child_141b97b70* newChild, void* unused)
{
    if (newChild)
    {
        newChild->owner = child.object;
        child = newChild;
    }
}
}   // namespace ns_NiObjectNET_PrependController

// @f4 0x141b97bf0
namespace ns_NiObjectNET_SetControllers {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void NiObjectNET_SetControllers(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::NiObjectNET_SetControllers(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiObjectNET_SetControllers

// @f4 0x141b97d20
namespace ns_NiObjectNET_RemoveAllControllers {
class DispatchInterface141b97d20_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void NiObjectNET_RemoveAllControllers(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141b97d20_1d*>(value1)->Invoke();
    return;
}
}   // namespace ns_NiObjectNET_RemoveAllControllers

// @f4 0x141b97d50
namespace ns_NiObjectNET_InsertExtraData {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiExtraDataContainer_ctor(unsigned __int64, unsigned int);
void NiExtraDataContainer_Add(unsigned __int64, unsigned __int64);

unsigned char NiObjectNET_InsertExtraData(Object* apThis, unsigned __int64 auiArg1)
{
	if (!auiArg1)
	{
	return 0;
	}
	if (!apThis->u20)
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
	apThis->u20 = v0;
	}
	NiExtraDataContainer_Add(apThis->u20, auiArg1);
	return 1;
}
}   // namespace ns_NiObjectNET_InsertExtraData

// @f4 0x141b97e00
namespace ns_NiObjectNET_GetController {
// Walks the chain of objects starting at +0x18 (linked through +0x40) and returns the first one whose RTTI chain
// contains a_type, or null.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

class NiObject141b97e00
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();  // 10

	uint64_t unk08;       // 08
	uint64_t unk10;       // 10
	uint64_t unk18;       // 18
	uint64_t unk20;       // 20
	uint64_t unk28;       // 28
	uint64_t unk30;       // 30
	uint64_t unk38;       // 38
	NiObject141b97e00* next;  // 40
};

struct Chain141b97e00
{
	NiObject141b97e00* NiObjectNET_GetController(const NiRTTI* a_type);

	uint64_t unk00;       // 00
	uint64_t unk08;       // 08
	uint64_t unk10;       // 10
	NiObject141b97e00* first;  // 18
};

NiObject141b97e00* Chain141b97e00::NiObjectNET_GetController(const NiRTTI* a_type)
{
	for (NiObject141b97e00* object = first; object; object = object->next) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == a_type)
				return object;
		}
	}
	return 0;
}
}   // namespace ns_NiObjectNET_GetController

// @f4 0x141b97e60
namespace ns_NiObjectNET_PostLinkObject {
void NiObject_PostLinkObject();

void NiObjectNET_PostLinkObject(void)
{
    NiObject_PostLinkObject();
    return;
}
}   // namespace ns_NiObjectNET_PostLinkObject

// @f4 0x141b97e70
namespace ns_NiObjectNET_ProcessClone {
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
    virtual void Clone(Cloning_141b97e70* cloning);   // 0x100
};

class Cloning_141b97e70;
struct Other_141b97e70;

// src: RTTI (NiProperty, virtual slot 32: ProcessClone)
class NiProperty
{
public:
    char pad00[0x18];
    Child_141b97e70* child;       // 0x18
    Other_141b97e70* other;       // 0x20

    void NiObjectNET_ProcessClone(Cloning_141b97e70* cloning);
};

void NiObject_ProcessClone(NiProperty* self, Cloning_141b97e70* cloning);
void NiExtraDataContainer_ProcessClone(Other_141b97e70* other, Cloning_141b97e70* cloning);

void NiProperty::NiObjectNET_ProcessClone(Cloning_141b97e70* cloning)
{
    NiObject_ProcessClone(this, cloning);
    if (other)
        NiExtraDataContainer_ProcessClone(other, cloning);
    if (child)
        child->Clone(cloning);
}
}   // namespace ns_NiObjectNET_ProcessClone

// @f4 0x141b97ec0
namespace ns_NiObjectNET_MoveExtraDataFrom {
extern "C" void NiExtraDataContainer_MoveExtras(void* dst, void* src);
extern "C" void NiObjectNET_RemoveAllExtraData(void* self);

struct Node_141b97ec0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void NiObjectNET_MoveExtraDataFrom(Node_141b97ec0* self, Node_141b97ec0* other)
{
    void* otherPtr = other->unk20;
    if (otherPtr != nullptr) {
        void* selfPtr = self->unk20;
        if (selfPtr != nullptr) {
            NiExtraDataContainer_MoveExtras(selfPtr, otherPtr);
            NiObjectNET_RemoveAllExtraData(other);
            return;
        }
        other->unk20 = nullptr;
        self->unk20 = otherPtr;
    }
}
}   // namespace ns_NiObjectNET_MoveExtraDataFrom

// @f4 0x141b97f10
namespace ns_NiObjectNET_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
void NiObject_ctor(Object* apThis);
extern void* NiObjectNET_vftable[];
void BSFixedString_ctor(void* apThis);

Object* NiObjectNET_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiObjectNET_vftable;
	BSFixedString_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_NiObjectNET_ctor

// @f4 0x141b97fe0
namespace ns_BSStaticStringT_256_operator_add_assign {
void BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_256_operator_add_assign(void* apThis)
{
	BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}
}   // namespace ns_BSStaticStringT_256_operator_add_assign

// @f4 0x141b98000
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign {
extern "C" {
bool __fastcall BSStringT_char_256_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct BSStringT_141b98000 {
    uint8_t kBuf[0x100];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_141b98000& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141b98000
BSStringT_141b98000& BSStringT_141b98000::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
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
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_256_FixedLengthMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign

// @f4 0x141b98190
namespace ns_NiObjectNET_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member deleting teardown; target adds pre-cleanup, fixed string lifetime and global object-count decrement.
struct Ref {virtual void slot0();virtual void DeleteThis();long count;};inline void Release(Ref* p){if(p && !_InterlockedDecrement(&p->count))p->DeleteThis();}
struct BSFixedString {void* data;~BSFixedString();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern long NiRefObject_ms_uiObjects;extern const unsigned char NiObjectNET_vftable[],NiRefObject_vftable[];
// src: original RTTI NiObjectNET and NiRefObject vtable transitions. Explicit ABI storage prefix.
struct NiObjectNET {const void* vtable;long references;unsigned fieldc;BSFixedString name;Ref* controller;void NiObjectNET_RemoveAllExtraData();NiObjectNET* NiObjectNET_scalar_deleting_dtor(unsigned);};
NiObjectNET* NiObjectNET::NiObjectNET_scalar_deleting_dtor(unsigned flags){vtable=NiObjectNET_vftable;NiObjectNET_RemoveAllExtraData();Release(controller);name.~BSFixedString();vtable=NiRefObject_vftable;_InterlockedDecrement(&NiRefObject_ms_uiObjects);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_NiObjectNET_scalar_deleting_dtor

// @f4 0x141b98380
namespace ns_NiObjectNET_GetRTTI {
struct NiRTTI;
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

// @f4 0x141b98390
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_QLength {
struct NameHolder
{
    char pad[0x100];
    const char* name;
    uint16_t length;

    uint64_t BSStringT_char_256_FixedLengthMemoryManagementPol_QLength() const;
};

uint64_t NameHolder::BSStringT_char_256_FixedLengthMemoryManagementPol_QLength() const
{
    if (length == 0xffff)
        return (uint32_t)strlen(name);
    return length;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_QLength

// @f4 0x142aee9f0
namespace ns_init_NiObjectNET_ms_RTTI {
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
}   // namespace ns_init_NiObjectNET_ms_RTTI
