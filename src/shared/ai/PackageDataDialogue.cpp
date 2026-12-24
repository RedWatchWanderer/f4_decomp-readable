// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x140722760
namespace ns_TESDialoguePackageData_ctor_PackageDataDialogue {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x2];
	unsigned int u24;
	unsigned char u28;
	char pad29[0x3];
	unsigned int u2c;
};
extern void* TESDialoguePackageData_vftable[];

Object* TESDialoguePackageData_ctor_PackageDataDialogue(Object* apThis)
{
	apThis->u8 = 0x42c80000;
	apThis->pVtable = TESDialoguePackageData_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace ns_TESDialoguePackageData_ctor_PackageDataDialogue

// @f4 0x1407227a0
namespace ns_TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA {
extern void* const TESDialoguePackageData_vftable[];

struct TESDialoguePackageDataSrc
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
};

// src: RTTI
struct TESDialoguePackageData
{
    void* vfptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint32_t unk24;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t unk2c;
};

TESDialoguePackageData* TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA(TESDialoguePackageData* self, TESDialoguePackageDataSrc* src)
{
    self->vfptr = (void*)TESDialoguePackageData_vftable;
    self->unk08 = src->unk00;
    self->unk20 = src->unk08;
    self->unk10 = src->unk04;
    self->unk24 = src->unk0c;
    self->unk18 = 0;
    self->unk21 = src->unk09;
    self->unk28 = src->unk10;
    self->unk2c = src->unk14;
    return self;
}
}   // namespace ns_TESDialoguePackageData_ctor_PACK_DIALOGUE_DATA

// @f4 0x1407227f0
namespace ns_TESDialoguePackageData_dtor {
extern "C" void* TESDialoguePackageData_vftable;
extern "C" void* TESPackageData_vftable;

struct TESDialoguePackageData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void TESDialoguePackageData_dtor(TESDialoguePackageData* self)
{
    self->vtable = &TESDialoguePackageData_vftable;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
    }
    self->vtable = &TESPackageData_vftable;
}
}   // namespace ns_TESDialoguePackageData_dtor

// @f4 0x140722830
namespace ns_TESDialoguePackageData_Copy {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    Object3* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object3
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESDialoguePackageData_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void TESDialoguePackageData_Copy(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(RTDynamicCast(apArg2, 0, TESPackageData_RTTI_Type_Descriptor, TESDialoguePackageData_RTTI_Type_Descriptor, 0));
    void* value10 = 0;
    if (result != 0)
    {
        apArg1->m8 = result->m8;
        apArg1->m24 = result->m24;
        apArg1->m20 = result->m20;
        if (apArg1->m18 != 0)
        {
            apArg1->m18->vf0(0 + 1);
            apArg1->m18 = 0;
        }
        void* value9 = 0;
        if (result->m18 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value7 = result5;
            }
            apArg1->m18 = (Object3*)value7;
            PackageLocation_Copy(value7, result->m18, 0);
            value9 = value7;
        }
        apArg1->m10 = result->m10;
        apArg1->m21 = result->m21;
        apArg1->m28 = result->m28;
        apArg1->m2c = result->m2c;
        value10 = value9;
    }
}
}   // namespace ns_TESDialoguePackageData_Copy

// @f4 0x140722a00
namespace ns_TESDialoguePackageData_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESTopic_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESDialoguePackageData_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    outputValue1 = value61;
    const uint64_t callResult251 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult251);
    const uint32_t value431 = outputValue1;
    const uint64_t callResult471 = TESForm_GetFormByNumericID(value431);
    const uint64_t callResult791 = RTDynamicCast(callResult471, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESTopic_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult791;
    return callResult791;
}
}   // namespace ns_TESDialoguePackageData_InitItem

// @f4 0x140722a70
namespace ns_TESDialoguePackageData_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESTopic : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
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
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 4
};

// src: PC_PDB_2019 (PDIAL_TRIGGER_TYPE)
enum PDIAL_TRIGGER_TYPE
{
};

// src: PC_PDB_2019 (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    float fFov;                         // 08
    TESTopic* ptopic;                   // 10
    PackageLocation* pTargetLocation;   // 18
    bool bNOHeadtracking;               // 20
    bool bDoNotControlTarget;           // 21
    bool bSpeakerMoveTalk;              // 22
    float fDistanceStartTalking;        // 24
    bool bSayTo;                        // 28
    PDIAL_TRIGGER_TYPE eTriggerType;    // 2c
};

// src: PC_PDB_2019 0x140722a70
void TESDialoguePackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fFov);
    apSaveGameBuffer->Write(bNOHeadtracking);
    apSaveGameBuffer->Write(bDoNotControlTarget);
    apSaveGameBuffer->Write(bSpeakerMoveTalk);
    apSaveGameBuffer->Write(fDistanceStartTalking);
    apSaveGameBuffer->Write(bSayTo);
    apSaveGameBuffer->SaveDataEndian(&eTriggerType, 4, 4, 0);
    apSaveGameBuffer->SaveFormID(ptopic, 0);
    bool bhasLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation)
        pTargetLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESDialoguePackageData_SaveGame

// @f4 0x140722d70
namespace ns_TESDialoguePackageData_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct DialogueCondition
{
    virtual ~DialogueCondition() throw();
};

class TESPackageData
{
public:
    virtual ~TESPackageData() throw() {}
    void* package;
    void* location;
};

class TESDialoguePackageData : public TESPackageData
{
public:
    virtual __forceinline ~TESDialoguePackageData() throw()
    {
        delete condition;
    }

    TESDialoguePackageData* TESDialoguePackageData_scalar_deleting_dtor(uint32_t flags);
    DialogueCondition* condition;
};

TESDialoguePackageData* TESDialoguePackageData::TESDialoguePackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->TESDialoguePackageData::~TESDialoguePackageData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_TESDialoguePackageData_scalar_deleting_dtor
