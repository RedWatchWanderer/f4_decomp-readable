// Functions of gamebryo/corelibs/nimain/NiStringsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <cstring>
#include <intrin.h>

// @f4 0x141bd4bf0
namespace ns_NiStringsExtraData_CopyMembers {
// Reference: FNV nistringsextradata.cpp; target preserves null entries.

void* NiMalloc_u_int64(unsigned __int64 bytes);
struct StringData
{
    virtual void slot0();
    void* field08;
    void* field10;
    unsigned int count;
    char** strings;
    void NiExtraData_CopyMembers(StringData* destination,void* cloning);
    void NiStringsExtraData_CopyMembers(StringData* destination,void* cloning);
};
void StringData::NiStringsExtraData_CopyMembers(StringData* destination,void* cloning)
{
    unsigned int i;
    size_t length;
    NiExtraData_CopyMembers(destination,cloning);
    if(strings && count>0)
    {
        destination->count=count;
        destination->strings=static_cast<char**>(NiMalloc_u_int64(count*sizeof(char*)));
        for(i=0;i<count;++i)
        {
            if(strings[i])
            {
                length=strlen(strings[i])+1;
                destination->strings[i]=static_cast<char*>(NiMalloc_u_int64(length));
                strcpy_s(destination->strings[i],length,strings[i]);
            }
            else destination->strings[i]=0;
        }
    }
    else
    {
        destination->strings=0;
        destination->count=0;
    }
}
}   // namespace ns_NiStringsExtraData_CopyMembers

// @f4 0x141bd4cf0
namespace ns_NiStringsExtraData_LoadBinary {
// Reference: saved FNV nistringsextradata.cpp nullable string-array load; stream ABI helper from task-0930; target uses x64 virtual stream Read and position accounting.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual unsigned __int64 Read(void*,unsigned __int64);unsigned __int64 position;unsigned __int64 BinaryRead(void* p,unsigned __int64 bytes){unsigned __int64 read=Read(p,bytes);position+=read;return read;}};
template<class T>inline void Load(BinaryStream* stream,T* value,unsigned int n){stream->BinaryRead(value,n*sizeof(T));}
struct Stream {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
BinaryStream* underlying;void NiStream_LoadCString(void**);};
extern void* NiMalloc_u_int64(unsigned __int64);
struct Data {void* field0;void* field8;void* field10;unsigned int count;void** objects;void NiExtraData_LoadBinary(Stream&);void NiStringsExtraData_LoadBinary(Stream&);};
void Data::NiStringsExtraData_LoadBinary(Stream& stream){NiExtraData_LoadBinary(stream);Load(stream.underlying,&count,1);if(count>0){objects=(void**)NiMalloc_u_int64(count*sizeof(void*));for(unsigned int i=0;i<count;++i){objects[i]=0;stream.NiStream_LoadCString(&objects[i]);}}else objects=0;}
}   // namespace ns_NiStringsExtraData_LoadBinary

// @f4 0x141bd4db0
namespace ns_NiStringsExtraData_LinkObject {
void NiExtraData_LinkObject();

void NiStringsExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_NiStringsExtraData_LinkObject

// @f4 0x141bd4dc0
namespace ns_NiStringsExtraData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void NiStringsExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_NiStringsExtraData_RegisterStreamables

// @f4 0x141bd4dd0
namespace ns_NiStringsExtraData_SaveBinary {
struct SaveStream {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual int64_t Write(const void* data, uint32_t length);

    int64_t bytesWritten;
};

struct SaveContext {
    char unk00[0x3a0];
    SaveStream* stream;
};

struct ObjectList;
void NiExtraData_SaveBinary(ObjectList* list, SaveContext* context);
void NiStream_SaveCString(SaveContext* context, void* object);

struct ObjectList {
    char unk00[0x18];
    uint32_t count;
    void** objects;

    void Save(SaveContext* context);
};

// src: reasoned name (writes the base data, the object count, then each object)
void ObjectList::Save(SaveContext* context)
{
    NiExtraData_SaveBinary(this, context);
    SaveStream* stream = context->stream;
    stream->bytesWritten += stream->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
        NiStream_SaveCString(context, objects[i]);
}
}   // namespace ns_NiStringsExtraData_SaveBinary

// @f4 0x141bd4e60
namespace ns_NiStringsExtraData_IsEqual {
struct Data { unsigned long long unk00,unk08,unk10;unsigned m_uiSize;unsigned unk1c;char** m_ppcValue;bool NiStringsExtraData_IsEqual(Data*);};
bool Data::NiStringsExtraData_IsEqual(Data* pkObject)

{

    if (!pkObject)

        return false;

    Data* pkExtra = pkObject;

    if (m_uiSize != pkExtra->m_uiSize)

        return false;

    if ((m_ppcValue && !pkExtra->m_ppcValue) || (!m_ppcValue && pkExtra->m_ppcValue))

        return false;

    if (m_ppcValue)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcValue[i] && !pkExtra->m_ppcValue[i]) || (!m_ppcValue[i] && pkExtra->m_ppcValue[i]))

            {

                return false;

            }

            if (m_ppcValue[i] && strcmp(m_ppcValue[i], pkExtra->m_ppcValue[i]) != 0)

                return false;

        }

    }

    return true;

}
}   // namespace ns_NiStringsExtraData_IsEqual

// @f4 0x141bd4f40
namespace ns_NiStringsExtraData_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor_void(ExtraDataBase* base) throw();

// src: RTTI NiStringsExtraData
extern void* NiStringsExtraData_vftable[];

// A count and an array of values.  src: RTTI NiStringsExtraData
struct NiStringsExtraData : ExtraDataBase {
    NiStringsExtraData()
    {
        NiExtraData_ctor_void(this);
        vtable = NiStringsExtraData_vftable;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    ~ContextScope() { etMemContextS_2 = saved; }
};

// Creates a NiStringsExtraData with the thread context set to 0x3c.
NiStringsExtraData* NiStringsExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiStringsExtraData), 0, false);
    if (memory)
        return new (memory) NiStringsExtraData();
    return nullptr;
}
}   // namespace ns_NiStringsExtraData_CreateObject

// @f4 0x141bd5000
namespace ns_NiStringsExtraData_ctor_u_int_char {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

extern void* NiStringsExtraData_vftable[];
void NiExtraData_ctor_void();
void NiStringsExtraData_SetArray(Object*, unsigned int, unsigned __int64);

Object* NiStringsExtraData_ctor_u_int_char(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	NiExtraData_ctor_void();
	apThis->pVtable = NiStringsExtraData_vftable;
	apThis->u20 = 0;
	apThis->u18 = 0;
	NiStringsExtraData_SetArray(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace ns_NiStringsExtraData_ctor_u_int_char

// @f4 0x141bd5060
namespace ns_NiStringsExtraData_SetArray {
// src: PC_PDB_2019 0x141bd5060

extern void* NiMalloc(size_t stSizeInBytes);
extern void NiFree(void* pvMem);

class NiExtraData {
public:
    virtual ~NiExtraData();
    uint32_t m_uiRefCount;
    uint32_t unk0C;
    const char* m_kName;
};

class NiStringsExtraData : public NiExtraData {
public:
    uint32_t m_uiSize;
    char** m_ppcValue;

    void SetArray(uint32_t uiSize, const char** ppcValue);
};

void NiStringsExtraData::SetArray(uint32_t uiSize, const char** ppcValue) {
    for (uint32_t i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);

    if (ppcValue && uiSize) {
        m_uiSize = uiSize;
        m_ppcValue = (char**)NiMalloc(sizeof(char*) * uiSize);
        for (uint32_t i = 0; i < uiSize; ++i) {
            if (ppcValue[i]) {
                size_t len = strlen(ppcValue[i]) + 1;
                m_ppcValue[i] = (char*)NiMalloc(len);
                strcpy_s(m_ppcValue[i], len, ppcValue[i]);
            } else {
                m_ppcValue[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcValue = 0;
    }
}
}   // namespace ns_NiStringsExtraData_SetArray

// @f4 0x141bd5160
namespace ns_NiStringsExtraData_SetValue {
void NiFree(void* memory);
void* NiMalloc_u_int64(size_t size);

struct NameTable {
    bool NiStringsExtraData_SetValue(uint32_t index, const char* name);

    uint8_t unk00[0x18];
    uint32_t count;
    uint32_t unk1c;
    char** names;
};

// Replaces the name at index with a copy of name.
bool NameTable::NiStringsExtraData_SetValue(uint32_t index, const char* name) {
    if (index < count) {
        if (names[index]) {
            NiFree(names[index]);
            names[index] = 0;
        }
        if (name && strlen(name)) {
            size_t size = strlen(name) + 1;
            names[index] = static_cast<char*>(NiMalloc_u_int64(size));
            strcpy_s(names[index], size, name);
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiStringsExtraData_SetValue

// @f4 0x141bd5250
namespace ns_NiStringsExtraData_ctor_void {
extern void* NiStringsExtraData_vftable[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor_void();Object* NiStringsExtraData_ctor_void();};Object* Object::NiStringsExtraData_ctor_void(){NiExtraData_ctor_void();vtable=NiStringsExtraData_vftable;data=0;count=0;return this;}
}   // namespace ns_NiStringsExtraData_ctor_void

// @f4 0x141bd5280
namespace ns_NiStringsExtraData_dtor {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int NiStringsExtraData_vftable;
void __cdecl NiFree_void(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall NiStringsExtraData_dtor();
    void __thiscall NiExtraData_dtor();
};

void __thiscall NiStringsExtraData::NiStringsExtraData_dtor()
{
    m_vtbl = &NiStringsExtraData_vftable;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        NiFree_void(m_ppData[i]);
    NiFree_void(m_ppData);
    m_ppData = 0;
    NiExtraData_dtor();
}
}   // namespace ns_NiStringsExtraData_dtor

// @f4 0x141bd52e0
namespace ns_NiStringsExtraData_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class NiExtraData;

void NiFree_void(void* memory);
void NiExtraData_dtor(NiExtraData* data);

// Named data attached to a scene-graph object (base of the extra-data types).
class NiExtraData
{
public:
    virtual void Slot00();

    uint8_t unk08[0x10];
};

// Extra data holding a list of strings selected by index.  src: RTTI
class NiStringsExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (NiExtraData_dtor).
    virtual ~NiStringsExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            NiFree_void(strings[i]);
        NiFree_void(strings);
        strings = 0;
        NiExtraData_dtor(this);
    }

    NiStringsExtraData* NiStringsExtraData_scalar_deleting_dtor(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiStringsExtraData* NiStringsExtraData::NiStringsExtraData_scalar_deleting_dtor(uint32_t flags)
{
    this->NiStringsExtraData::~NiStringsExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiStringsExtraData_scalar_deleting_dtor

// @f4 0x141bd5390
namespace ns_NiStringsExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiStringsExtraData_ms_RTTI;

class NiStringsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringsExtraData::GetRTTI() const
{
    return &NiStringsExtraData_ms_RTTI;
}
}   // namespace ns_NiStringsExtraData_GetRTTI

// @f4 0x142af0130
namespace ns_init_NiStringsExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringsExtraData type by name.  src: STRING "NiStringsExtraData"
void init_NiStringsExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiStringsExtraData_ms_RTTI, "NiStringsExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiStringsExtraData_ms_RTTI
