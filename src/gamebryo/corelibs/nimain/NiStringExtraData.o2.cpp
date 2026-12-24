// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141baa0d0
namespace ns_NiStringExtraData_ctor_BSFixedString {
// src: PDB 1.10.155
struct NiExtraData {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0C;
    BSFixedString m_kName;
};

extern const unsigned char NiStringExtraData_vftable[];

void* NiExtraData_ctor_void(void*);
void* BSFixedString_ctor_void(void*);
void* BSFixedString_operator_assign_BSFixedString(void*, const void*);

// src: PDB 1.10.155
struct NiStringExtraData : NiExtraData {
    BSFixedString m_kString;

    NiStringExtraData(const BSFixedString* kString);
};

// src: PDB 1.10.155
NiStringExtraData::NiStringExtraData(const BSFixedString* kString)
{
    NiExtraData_ctor_void(this);
    *(const void**)this = NiStringExtraData_vftable;
    BSFixedString_ctor_void(&this->m_kString);
    BSFixedString_operator_assign_BSFixedString(&this->m_kString, kString);
}
}   // namespace ns_NiStringExtraData_ctor_BSFixedString

// @f4 0x141baa150
namespace ns_NiStringExtraData_ctor_void {
// The vtable installed by the string-extra-data constructor.  src: RTTI
extern "C" char NiStringExtraData_vftable[];   // ??_7NiStringExtraData@@6B@

// The base constructor and the string member constructor.  src: reasoned name
extern "C" void NiExtraData_ctor_void(void* self);
extern "C" void BSFixedString_ctor_void(void* member);

// A string-valued extra data block.  src: RTTI (class key)
struct NiStringExtraData {
    void* m_vptr;            // 0x00
    uint8_t m_pad08[0x10];   // 0x08
    void* m_pString;         // 0x18
};

// Builds the extra-data block and its string member.  src: reasoned name
NiStringExtraData* NiStringExtraData_ctor(NiStringExtraData* self)
{
    NiExtraData_ctor_void(self);
    self->m_vptr = NiStringExtraData_vftable;
    BSFixedString_ctor_void(&self->m_pString);
    return self;
}
}   // namespace ns_NiStringExtraData_ctor_void

// @f4 0x141baa180
namespace ns_NiStringExtraData_dtor {
void BSFixedString_dtor(void* string) throw();
void NiExtraData_dtor(void* extraData) throw();

// BSFixedString as a member destructor sees it.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    const char* data;
};

// NiExtraData; its destructor is out of line.  src: RTTI (class), modding community (layout)
class __declspec(novtable) NiExtraData {
public:
    virtual ~NiExtraData() throw() { NiExtraData_dtor(this); }

    uint32_t refCount;  // 08
    const char* name;   // 10
};

// src: RTTI
class NiStringExtraData : public NiExtraData {
public:
    virtual ~NiStringExtraData() throw();

    BSFixedString value;  // 18
};

// src: RTTI (class); releases the string, then the NiExtraData base
NiStringExtraData::~NiStringExtraData() throw()
{
}
}   // namespace ns_NiStringExtraData_dtor

// @f4 0x141baa1b0
namespace ns_NiStringExtraData_scalar_deleting_dtor {
struct MemoryManager141baa1b0;
extern MemoryManager141baa1b0 MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager141baa1b0* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager141baa1b0* pool, void* block, int flags);
void BSFixedString_dtor(void** str);       // BSFixedString destructor
void NiExtraData_dtor(void* extraData); // NiExtraData destructor

extern const void* const NiStringExtraData_vftable[]; // NiStringExtraData::`vftable'

// src: RTTI NiStringExtraData
struct NiStringExtraData {
    const void* const* vtable;
    uint32_t refCount;
    void* name;
    void* value;
};

// src: RTTI NiStringExtraData (scalar deleting destructor)
NiStringExtraData* NiStringExtraData_ScalarDelete(NiStringExtraData* data, unsigned int flags)
{
    data->vtable = NiStringExtraData_vftable;
    BSFixedString_dtor(&data->value);
    NiExtraData_dtor(data);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
    }
    return data;
}
}   // namespace ns_NiStringExtraData_scalar_deleting_dtor

// @f4 0x141baa220
namespace ns_NiStringExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiStringExtraData_ms_RTTI;

class NiStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringExtraData::GetRTTI() const
{
    return &NiStringExtraData_ms_RTTI;
}
}   // namespace ns_NiStringExtraData_GetRTTI
