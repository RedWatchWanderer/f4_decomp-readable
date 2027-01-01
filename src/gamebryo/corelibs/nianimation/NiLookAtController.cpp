// Functions of gamebryo/corelibs/nianimation/NiLookAtController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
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
#include "NiObjectNET.h"
#include "types/NiTimeController.h"

// @f4 0x141c3d2f0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:129
namespace ns_NiLookAtController_CopyMembers {


// Animation controller base (0x48 bytes).  src: PC_PDB_2019 (NiTimeController)
class NiTimeController
{
public:
    char m_pad000[0x48];

    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
};

// A typed flag word.  src: PC_PDB_2019 (NiTFlags<unsigned short, T>)
template <class FLAG_TYPE, class T>
class NiTFlags
{
public:
    FLAG_TYPE m_uFlags;

    bool GetBit(unsigned int auiIndex) const
    {
        return (m_uFlags & (FLAG_TYPE)(1u << auiIndex)) != 0;
    }

    void SetBit(unsigned int auiIndex, bool abValue)
    {
        if (abValue)
            m_uFlags = (FLAG_TYPE)(m_uFlags | (1u << auiIndex));
        else
            m_uFlags = (FLAG_TYPE)(m_uFlags & ~(1u << auiIndex));
    }

    void SetFlags(FLAG_TYPE uiFlags, FLAG_TYPE uiMask)
    {
        m_uFlags = (FLAG_TYPE)((m_uFlags & ~uiMask) | (uiFlags & uiMask));
    }

    FLAG_TYPE GetFlags(FLAG_TYPE uiMask) const
    {
        return (FLAG_TYPE)(m_uFlags & uiMask);
    }

};

// A look-at controller.  src: PC_PDB_2019 (NiLookAtController, 88 bytes)
class NiLookAtController : public NiTimeController
{
public:
    NiTFlags<unsigned short, NiLookAtController> m_uFlags;   // 0x48
    char m_pad04a[6];
    NiAVObject* m_pkLookAt;                                   // 0x50

    void CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141c3d2f0
void NiLookAtController::CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_uFlags.SetBit(0, m_uFlags.GetBit(0));
    pkDest->m_uFlags.SetFlags(m_uFlags.GetFlags(6), 6);
    pkDest->m_pkLookAt = m_pkLookAt;
}
}   // namespace ns_NiLookAtController_CopyMembers

// @f4 0x141c3d350  gamebryo/corelibs/nianimation/NiLookAtController.cpp:170
namespace ns_NiLookAtController_LoadBinary {

struct NiStream;

// Returns the binary stream a NiStream reads from.
inline NiBinaryStream* GetInput(NiStream* stream) {
    return *reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x398);
}

class NiLookAtController;
void NiTimeController_LoadBinary(NiLookAtController* controller, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

// A controller that turns its target toward another object.  src: RTTI
class NiLookAtController {
public:
    void LoadBinary(NiStream& stream);
};

// Loads the time controller part, the 16-bit flags, then the link to the look-at target.  src: modding community (NiObject::LoadBinary)
void NiLookAtController::LoadBinary(NiStream& kStream) {
    NiTimeController_LoadBinary(this, &kStream);
    GetInput(&kStream)->Read(this + 0x48, 2);
    NiStream_ReadLinkID(&kStream);
}
}   // namespace ns_NiLookAtController_LoadBinary

// @f4 0x141c3d3b0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:179
namespace ns_NiLookAtController_LinkObject {
// Links a look-at controller after loading: its base class's links, then the object it looks at.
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

    NiObject* NiStream_GetObjectFromLinkID();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* m_pkOstr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_LinkObject(NiStream& stream);   // NiTimeController::LinkObject, the base class's own
};


// src: RTTI (NiLookAtController); the look-at field as the NIF format names it (NifTools nif.xml).
class NiLookAtController : public NiTimeController
{
public:
    void NiLookAtController_LinkObject(NiStream& stream);

    unsigned char unknown010[0x40];
    NiAVObject* m_pkLookAt;
};

void NiLookAtController::NiLookAtController_LinkObject(NiStream& kStream)
{
    NiTimeController::NiTimeController_LinkObject(kStream);
    m_pkLookAt = static_cast<NiAVObject*>(kStream.NiStream_GetObjectFromLinkID());
}
}   // namespace ns_NiLookAtController_LinkObject

// @f4 0x141c3d3f0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:186
namespace ns_NiLookAtController_RegisterStreamables {
// Registers a look-at controller with the stream: its base class's objects, then the object it looks at.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;





// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool NiTimeController_RegisterStreamables(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};


// src: RTTI (NiLookAtController); the look-at field as the NIF format names it (NifTools nif.xml).
class NiLookAtController : public NiTimeController
{
public:
    bool NiLookAtController_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x40];
    NiAVObject* m_pkLookAt;
};

bool NiLookAtController::NiLookAtController_RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::NiTimeController_RegisterStreamables(kStream))
        return false;
    if (m_pkLookAt)
        m_pkLookAt->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiLookAtController_RegisterStreamables

// @f4 0x141c3d440  gamebryo/corelibs/nianimation/NiLookAtController.cpp:197
extern "C" void NiTimeController_SaveBinary(void* self);

struct Cls_141c3d440 {
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t m_pkLookAt;
};

struct Cls_141c3d440_arg2 {
    uint8_t unk00[0x3a0];
    void* m_pkOstr;
};

extern "C" void NiLookAtController_SaveBinary(Cls_141c3d440* self, Cls_141c3d440_arg2* arg)
{
    NiTimeController_SaveBinary(self);
    void* rbx = arg->m_pkOstr;
    void** vtable = *reinterpret_cast<void***>(rbx);
    typedef uint64_t (*Fn30)(void*, uint64_t*, uint32_t);
    uint64_t result = reinterpret_cast<Fn30>(vtable[6])(rbx, &self->unk48, 2);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += result;
    reinterpret_cast<NiStream*>(arg)->SaveLinkID(reinterpret_cast<const NiObject*>(self->m_pkLookAt));
}

// @f4 0x141c3d4a0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:205
namespace ns_NiLookAtController_IsEqual {

// src: RTTI (.?AVNiLookAtController@@); fields from this function, names from the modding community (Gamebryo)
class NiLookAtController {
public:
    virtual ~NiLookAtController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    void* unk48;
    NiAVObject* lookAtTarget;  // 50
};

bool NiTimeController_IsEqual(NiLookAtController* controller, NiLookAtController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiLookAtController) and RTTI. Equal when the base is equal and
// both hold an equal look-at target, or neither holds one.
bool IsEqual(NiLookAtController* controller, NiLookAtController* pkObject)
{
    if (!NiTimeController_IsEqual(controller, pkObject)) {
        return false;
    }
    if ((controller->lookAtTarget && !pkObject->lookAtTarget) || (!controller->lookAtTarget && pkObject->lookAtTarget)) {
        return false;
    }
    if (controller->lookAtTarget && !controller->lookAtTarget->IsEqual(pkObject->lookAtTarget)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiLookAtController_IsEqual

// @f4 0x141c3d510  gamebryo/corelibs/nianimation/NiLookAtController.cpp:167
namespace ns_NiLookAtController_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLookAtController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiTimeController : public NiObject
{
public:
    __declspec(nothrow) NiTimeController();

    unsigned short m_controllerFlags;
    unsigned char m_pad[54];
};


template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}
    void ClearBits(T mask) { flags &= ~mask; }

private:
    T flags;
};

class NiLookAtController : public NiTimeController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLookAtController();

private:
    NiLookAtController()
        : m_uFlags(), m_pkLookAt(nullptr)
    {
        m_uFlags.ClearBits(7);
        m_controllerFlags &= ~0x40;
    }

    NiTFlags<unsigned short, NiLookAtController> m_uFlags;
    unsigned char m_pad[6];
    NiAVObject* m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d510
NiObject* NiLookAtController::CreateObject()
{
    AutoMemContext context(kLookAtController);
    return new NiLookAtController;
}
}   // namespace ns_NiLookAtController_CreateObject

// @f4 0x141c3dc20  gamebryo/corelibs/nianimation/NiLookAtController.cpp:140
namespace ns_NiLookAtController_ProcessClone {
// NiLookAtController::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiTimeController_ProcessClone(NiObject* self, void* cloning);

struct NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr {
    struct Entry {
        NiObject* Key;
        NiObject* Value;
        Entry* pNext;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (pTable) {
            Entry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == k) {
                        result = e;
                        break;
                    }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->Value;
        return ok;
    }

    uint32_t pad00;
    uint32_t uiSize;  // +0x04
    uint64_t pad08;
    Entry* pTerminator;    // +0x10
    uint64_t pad18;
    Entry* pTable;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr cloneMap;  // +0x08
};

struct NiLookAtController {
    char pad00[0x50];
    NiObject* m_pkLookAt;   // +0x50
};

void NiLookAtController_ProcessClone(NiLookAtController* self, NiCloningProcess& kCloning)
{
    NiTimeController_ProcessClone((NiObject*)self, &kCloning);
    NiObject* pkClone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, pkClone);
    NiLookAtController* dest = (NiLookAtController*)pkClone;
    if (self->m_pkLookAt) {
        NiObject* pkClonedLookAt;
        bool cloned = kCloning.cloneMap.Lookup(self->m_pkLookAt, pkClonedLookAt);
        dest->m_pkLookAt = cloned ? pkClonedLookAt : self->m_pkLookAt;
    }
}
}   // namespace ns_NiLookAtController_ProcessClone

// @f4 0x141c3dd30  gamebryo/corelibs/nianimation/NiLookAtController.cpp:167
// Same code as 0x14019c020 (matched). Original name unknown.
void NiLookAtController_CreateObject();

void CreateNS_NiLookAtController_Create(void)
{
    NiLookAtController_CreateObject();
    return;
}

// @f4 0x141c3dd40  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtController {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiTFlags<unsigned short,NiLookAtController> // src: PDB 1.10.155
struct NiTFlags_NiLookAtController;

// NiBinaryStreamLoad<NiTFlags<unsigned short,NiLookAtController> > // src: PDB 1.10.155
void __fastcall NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtController(NiBinaryStream *is, NiTFlags_NiLookAtController *apValue, uint32_t auiNumEls)
{
    is->m_uiAbsoluteCurrentPos += ((::NiBinaryStream *)is)->DoRead(apValue, (uint64_t)auiNumEls * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtController

// @f4 0x141c3dd60  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
class Stream_141c3dd60
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(const void* buffer, uint64_t size);

    void NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtController(const void* pValue, uint32_t uiNumEls);

    uint64_t m_uiAbsoluteCurrentPos;     // 0x08
};

void Stream_141c3dd60::NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtController(const void* pValue, uint32_t uiNumEls)
{
    m_uiAbsoluteCurrentPos += Write(pValue, uiNumEls * 2);
}

// @f4 0x141c3dd80  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtController {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtController(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtController

// @f4 0x141c3ddb0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtController {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Write(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtController(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->Write(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtController

// @f4 0x141c3ddf0  gamebryo/corelibs/nianimation/NiLookAtController.inl:17
extern uint8_t NiLookAtController_vftable[];
void NiTimeController_ctor();

uint64_t * NiLookAtController_ctor(uint64_t *self)

{
  NiTimeController_ctor();
  *self = (uint64_t)NiLookAtController_vftable;
  *(uint16_t *)(self + 9) = 0;
  self[10] = 0;
  *(uint16_t *)(self + 9) = *(uint16_t *)(self + 9) & 0xfff8;
  *(uint16_t *)(self + 2) = *(uint16_t *)(self + 2) & 0xffbf;
  return self;
}

// @f4 0x141c3de50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiLookAtController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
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

// @f4 0x141c3deb0  gamebryo/corelibs/nianimation/NiLookAtController.h:36
namespace ns_NiLookAtController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLookAtController_ms_RTTI;

class NiLookAtController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLookAtController::GetRTTI() const
{
    return &NiLookAtController_ms_RTTI;
}
}   // namespace ns_NiLookAtController_GetRTTI

// @f4 0x141c3dec0  gamebryo/corelibs/nianimation/NiLookAtController.inl:61
class NiLookAtController;

bool NiLookAtController_IsTransformController(const NiLookAtController*)
{
    return true;
}

// @f4 0x141c3ded0  gamebryo/corelibs/nianimation/NiLookAtController.inl:36
namespace ns_NiLookAtController_SetAxis {
// NiLookAtController::SetAxis  // src: PDB 1.10.155
struct NiLookAtController
{
    char reserved[0x48];
    unsigned short m_uFlags;
    void SetAxis(unsigned short axis);
};

void NiLookAtController::SetAxis(unsigned short eAxis)
{
    m_uFlags &= 0xfff9u;
    m_uFlags |= (unsigned short)(eAxis * 2u);
}
}   // namespace ns_NiLookAtController_SetAxis

// @f4 0x141c3def0  gamebryo/corelibs/nimain/niflags.h:43
// src: PDB 1.10.155 name NiTFlags::SetBit; description (ours): sets or clears the bits selected by the caller.
void NiTFlags_unsigned_short_NiLookAtController_SetBit(uint16_t* fields, bool abTF, uint16_t aMask) {
    if (abTF) {
        fields[0] |= aMask;
    } else {
        fields[0] &= ~aMask;
    }
}

// @f4 0x141c3df10  gamebryo/corelibs/nianimation/NiLookAtController.h:40
// src: PDB 1.10.155 name NiLookAtController::SetBit; description (ours): sets or clears the bits selected by the caller.
void NiLookAtController_SetBit(uint16_t* fields, bool bVal, uint16_t uMask) {
    if (bVal) {
        fields[36] |= uMask;
    } else {
        fields[36] &= ~uMask;
    }
}

// @f4 0x141c3df30  gamebryo/corelibs/nimain/niflags.h:33
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: PDB 1.10.155 name NiTFlags::SetField.

class BitFieldMerge_141c3df30
{
public:
    BitFieldMerge_141c3df30* SetField(unsigned short aVal, unsigned short aMask, unsigned char aPos);

    unsigned short Flags;   // +0x00
};

BitFieldMerge_141c3df30* BitFieldMerge_141c3df30::SetField(unsigned short aVal, unsigned short aMask, unsigned char aPos)
{
    Flags = (unsigned short)((Flags & ~aMask) | (aVal << aPos));
    return this;
}

// @f4 0x141c3df50  gamebryo/corelibs/nianimation/NiLookAtController.h:40
struct Object_141c3df50 {
    char unk00[0x48];
    unsigned short m_uFlags;  // 48
};

// src: reasoned; replaces the masked bits of the +0x48 flags with value << shift, returning the object. Name unknown.
Object_141c3df50* NiLookAtController_SetField(Object_141c3df50* object, unsigned short uVal, unsigned short uMask, unsigned char uPos)
{
    object->m_uFlags = (uVal << uPos) | (object->m_uFlags & ~uMask);
    return object;
}

// @f4 0x141c3df70  gamebryo/corelibs/nianimation/NiLookAtController.inl:46
namespace ns_NiLookAtController_SetFlip {
// NiTFlags<unsigned short,NiLookAtController>  // src: PDB 1.10.155
struct NiTFlags
{
    unsigned short Flags;
};

// NiLookAtController  // src: PDB 1.10.155
struct NiLookAtController
{
    char _pad0[0x48];
    NiTFlags m_uFlags;
    void SetFlip(bool bFlip);
};

// NiLookAtController::SetFlip  // src: PDB 1.10.155
void NiLookAtController::SetFlip(bool bFlip)
{
    if (bFlip)
        m_uFlags.Flags |= 1u;
    else
        m_uFlags.Flags &= ~1u;
}
}   // namespace ns_NiLookAtController_SetFlip

// @f4 0x141c3df90  gamebryo/corelibs/nianimation/NiLookAtController.inl:26
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, m_pkTarget, m_spNext, unk48;
    long long m_pkLookAt;
};

// src: reasoned - trivial 8-byte field setter at offset 0x50
void NiLookAtController_SetLookAt(C* self, long long pkLookAt)
{
    self->m_pkLookAt = pkLookAt;
}

// @f4 0x141c3dfa0  gamebryo/corelibs/nianimation/NiLookAtController.inl:56
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* GetRTTI();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiLookAtController_TargetIsRequiredType(Object* object)
{
    Child* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}

// @f4 0x142af19d0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtController type by name.  src: STRING "NiLookAtController"
void init_NiLookAtController_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtController_ms_RTTI, "NiLookAtController", &NiTimeController_ms_RTTI);
}
