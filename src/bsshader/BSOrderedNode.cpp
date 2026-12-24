// Functions of bsshader/BSOrderedNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428be6d0
namespace ns_BSOrderedNode_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float f14c;
	unsigned char u150;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float f14c;
	unsigned char u150;
};

void BSNiNode_CopyMembers();

void BSOrderedNode_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSNiNode_CopyMembers();
	float v0 = apThis->f14c;
	apArg1->u140 = apThis->u140;
	apArg1->u144 = apThis->u144;
	apArg1->u148 = apThis->u148;
	apArg1->f14c = v0;
	unsigned char v1 = apThis->u150;
	apArg1->u150 = (unsigned char)v1;
}
}   // namespace ns_BSOrderedNode_CopyMembers

// @f4 0x1428be7f0
namespace ns_BSOrderedNode_LinkObject {
void NiNode_LinkObject();

void BSOrderedNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace ns_BSOrderedNode_LinkObject

// @f4 0x1428be800
namespace ns_BSOrderedNode_RegisterStreamables {
unsigned char NiNode_RegisterStreamables();

bool BSOrderedNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSOrderedNode_RegisterStreamables

// @f4 0x1428be820
namespace ns_BSOrderedNode_SaveBinary {
extern "C" void NiNode_SaveBinary(void* self, void* arg);
extern "C" void NiBound_SaveBinary(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x140];
    uint8_t field140[0x10];
    uint8_t field150[0x250];
};

struct Cls_arg {
    uint8_t unk00[0x3a0];
    void* field3a0;
};

extern "C" void BSOrderedNode_SaveBinary(Cls* self, Cls_arg* arg)
{
    NiNode_SaveBinary(self, arg);
    NiBound_SaveBinary(self->field140, arg);
    void* obj = arg->field3a0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint64_t(__fastcall* Fn)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn>(vtable[6])(obj, self->field150, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += result;
}
}   // namespace ns_BSOrderedNode_SaveBinary

// @f4 0x1428beb80
namespace ns_BSOrderedNode_OnVisible {
class NiBound { public: float x, y, z, r; };
class NiCullingProcess;
class NiAVObject
{
public:
    virtual void av00();
    char unk08[0xa8];
    NiBound kWorldBound;
};
class NiNode : public NiAVObject
{
public:
    virtual void OnVisible(NiCullingProcess& arCuller);
};
class BSNiNode : public NiNode
{
public:
    char unk[0x30];
};
class NiCullingProcess
{
public:
    virtual void cv00();
    virtual void cv01();
    virtual void cv02();
    virtual void cv03();
    virtual void cv04();
    virtual void cv05();
    virtual void cv06();
    virtual void cv07();
    virtual void cv08();
    virtual void cv09();
    virtual void cv0a();
    virtual void cv0b();
    virtual void cv0c();
    virtual void cv0d();
    virtual void cv0e();
    virtual void cv0f();
    virtual void cv10();
    virtual void cv11();
    virtual void cv12();
    virtual void cv13();
    virtual void cv14();
    virtual void cv15();
    virtual void cv16();
    virtual void cv17();
    virtual void cv18();
    virtual void cv19();
    virtual void cv1a();
    virtual void cv1b();
    virtual void cv1c();
    virtual void cv1d();
    virtual void cv1e();
    virtual void cv1f();
    virtual void cv20();
    virtual void cv21();
    virtual void cv22();
    virtual void cv23();
    virtual void cv24();
    virtual void cv25();
    virtual void cv26();
    virtual void cv27();
    virtual void cv28();
    virtual void cv29();
    virtual void cv2a();
    virtual void BeginVisit(const NiBound* apBound, unsigned int auiFlags);
    virtual void EndVisit();
    char unk08[0x188];
    NiCullingProcess* pSubProcess;
    char unk198[0x80];
    NiBound* pCurBound;
    int iIndex;
    unsigned char ucFlagA;
    unsigned char ucFlagB;
};
class BSOrderedNode : public BSNiNode
{
public:
    char unk[0x38];
    virtual void OnVisible(NiCullingProcess& arCuller);
};
// src: PC_PDB_2019 0x1428beb80
void BSOrderedNode::OnVisible(NiCullingProcess& arCuller)
{
    NiCullingProcess* pSub = arCuller.pSubProcess;
    if (pSub)
    {
        pSub->BeginVisit(&kWorldBound, 0);
    }
    else
    {
        arCuller.iIndex = -1;
        arCuller.ucFlagA = 0;
        arCuller.ucFlagB = 1;
        arCuller.pCurBound = &kWorldBound;
    }
    NiNode::OnVisible(arCuller);
    if (pSub)
        pSub->EndVisit();
    else
        arCuller.ucFlagB = 0;
}
}   // namespace ns_BSOrderedNode_OnVisible

// @f4 0x1428bec30
namespace ns_BSOrderedNode_UpdateDownwardPass {
void NiNode_UpdateDownwardPass(void*);
void BSOrderedNode_UpdateOrderedBound(void*);

void BSOrderedNode_UpdateDownwardPass(void* apArg1)
{
    NiNode_UpdateDownwardPass(apArg1);
    BSOrderedNode_UpdateOrderedBound(apArg1);
}
}   // namespace ns_BSOrderedNode_UpdateDownwardPass

// @f4 0x1428bec60
namespace ns_BSOrderedNode_UpdateSelectedDownwardPass {
void NiNode_UpdateSelectedDownwardPass(void*);
void BSOrderedNode_UpdateOrderedBound(void*);

void BSOrderedNode_UpdateSelectedDownwardPass(void* apArg1)
{
    NiNode_UpdateSelectedDownwardPass(apArg1);
    BSOrderedNode_UpdateOrderedBound(apArg1);
}
}   // namespace ns_BSOrderedNode_UpdateSelectedDownwardPass

// @f4 0x1428bede0
namespace ns_CreateNS_BSOrderedNode_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSOrderedNode_CreateObject();

void CreateNS_BSOrderedNode_Create(void)
{
    BSOrderedNode_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSOrderedNode_Create

// @f4 0x1428bedf0
namespace ns_BSOrderedNode_scalar_deleting_dtor {
extern const void* const BSOrderedNode_vftable[];
void BSNiNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSOrderedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSOrderedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSOrderedNode_vftable;
    BSNiNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSOrderedNode_scalar_deleting_dtor

// @f4 0x1428bee50
namespace ns_BSOrderedNode_GetRTTI {
class NiRTTI;
class BSOrderedNode;
extern const NiRTTI BSOrderedNode_ms_RTTI;

// src: RTTI identifies the receiver of BSOrderedNode_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSOrderedNode_GetRTTI(const BSOrderedNode*)
{
    return &BSOrderedNode_ms_RTTI;
}
}   // namespace ns_BSOrderedNode_GetRTTI

// @f4 0x1428bee60
namespace ns_BSGeometryListCullingProcess_StartGroupingAlphas {
struct Object;

struct Object
{
	char pad00[0x218];
	unsigned __int64 u218;
	unsigned int u220;
	unsigned char u224;
	unsigned char u225;
};

void BSGeometryListCullingProcess_StartGroupingAlphas(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	apThis->u220 = 0xffffffff;
	apThis->u225 = 1;
	apThis->u218 = auiArg1;
	apThis->u224 = (unsigned char)auiArg2;
}
}   // namespace ns_BSGeometryListCullingProcess_StartGroupingAlphas

// @f4 0x142b4fa60
namespace ns_init_BSOrderedNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOrderedNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOrderedNode type by name.  src: STRING "BSOrderedNode"
void init_BSOrderedNode_ms_RTTI()
{
    NiRTTI_ctor(&BSOrderedNode_ms_RTTI, "BSOrderedNode", &BSNiNode_ms_RTTI);
}
}   // namespace ns_init_BSOrderedNode_ms_RTTI
