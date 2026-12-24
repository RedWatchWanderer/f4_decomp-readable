// Functions of gamebryo/corelibs/nicollision/NiCollisionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "NiObject.h"

// @f4 0x141bdffb0
namespace ns_NiCollisionData_CopyMembers {
uint64_t NiCollisionObject_CopyMembers();
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t NiCollisionData_SetModelSpaceABV(uint64_t, uint64_t);

uint64_t NiCollisionData_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    NiCollisionObject_CopyMembers();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(arg2 + 0x30) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    *reinterpret_cast<uint32_t*>(arg2 + 0x34) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value6 == 0) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2d*>(value6)->Invoke();
    const uint64_t callResult3 = NiCollisionData_SetModelSpaceABV(arg2, callResult2);
    return callResult3;
}
}   // namespace ns_NiCollisionData_CopyMembers

// @f4 0x141be0000
namespace ns_NiCollisionData_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class CollisionBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct CollisionStream {
    uint8_t unk000[0x398];
    CollisionBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void CollisionLoadBinary(CollisionStream& stream, T& value)
{
    CollisionBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: Gamebryo (NiBoundingVolume: slot 6 gives its type)
class NiCollisionBound {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void* v06();
};

// src: RTTI (.?AVNiCollisionData@@); the fields this function loads
struct NiCollisionDataView {
    uint8_t unk00[0x30];
    uint32_t propagation;     // 30
    uint32_t collisionMode;   // 34
    NiCollisionBound* bound;  // 38
    void* boundType;          // 40
};

void NiCollisionObject_LoadBinary(NiCollisionDataView* data, CollisionStream& stream);   // the base object's LoadBinary
NiCollisionBound* NiBoundingVolume_CreateFromStream(CollisionStream& stream);                 // NiBoundingVolume::CreateFromStream

// src: RTTI (slot 27 of NiCollisionData's vtable) and Gamebryo (NiCollisionData::LoadBinary): the base object, the
// propagation and collision modes, then (when flagged) the bounding volume.
void LoadBinary(NiCollisionDataView* data, CollisionStream& stream)
{
    NiCollisionObject_LoadBinary(data, stream);
    CollisionLoadBinary(stream, data->propagation);
    CollisionLoadBinary(stream, data->collisionMode);
    bool hasBound;
    CollisionLoadBinary(stream, hasBound);
    if (hasBound) {
        data->bound = NiBoundingVolume_CreateFromStream(stream);
        data->boundType = data->bound->v06();
    }
}
}   // namespace ns_NiCollisionData_LoadBinary

// @f4 0x141be00b0
namespace ns_NiCollisionData_LinkObject {
void NiCollisionObject_LinkObject();

void NiCollisionData_LinkObject(void)
{
    NiCollisionObject_LinkObject();
    return;
}
}   // namespace ns_NiCollisionData_LinkObject

// @f4 0x141be00c0
namespace ns_NiCollisionData_RegisterStreamables {
unsigned char NiCollisionObject_RegisterStreamables();

bool NiCollisionData_RegisterStreamables()
{
    unsigned char result = NiCollisionObject_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiCollisionData_RegisterStreamables

// @f4 0x141be00e0
namespace ns_NiCollisionData_SaveBinary {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter* writer;
};

static inline void WriteBytes(Stream* stream, const void* buffer, uint32_t size)
{
    StreamWriter* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

class Child {
public:
    virtual void Unk_00();
    virtual void Save(Stream* stream);
};

class NiCollisionData;
void NiCollisionObject_SaveBinary(NiCollisionData* data, Stream* stream);

class NiCollisionData {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t first;
    uint32_t second;
    Child* child;

    void SaveBinary(Stream* stream);
};

void NiCollisionData::SaveBinary(Stream* stream)
{
    NiCollisionObject_SaveBinary(this, stream);
    WriteBytes(stream, &first, 4);
    WriteBytes(stream, &second, 4);
    if (child) {
        { uint8_t present = 1; WriteBytes(stream, &present, 1); }
        child->Save(stream);
    } else { uint8_t present = 0; WriteBytes(stream, &present, 1); }
}
}   // namespace ns_NiCollisionData_SaveBinary

// @f4 0x141be01b0
namespace ns_NiCollisionData_IsEqual {
extern void* NiCollisionData_ms_RTTI;
struct TypeInfo
{
    void* vft;
    TypeInfo* m_04;
};

struct CollisionData
{
    virtual void unk00();
    virtual void unk04();
    virtual TypeInfo* unk08();
    virtual int unk0c();
    unsigned char baseReserved[8];
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    CollisionData* m_2c;
    bool __thiscall NiCollisionObject_IsEqual(void* p);
    bool __thiscall NiCollisionData_IsEqual(CollisionData* other);
};

static CollisionData* AsCollisionData(CollisionData* other) {
 if(!other)return 0;
 TypeInfo* node=other->unk08();
 while(node){if(node==(TypeInfo*)&NiCollisionData_ms_RTTI)return other;node=node->m_04;}
 return 0;
}
bool CollisionData::NiCollisionData_IsEqual(CollisionData* other) {
 if(!NiCollisionObject_IsEqual(other))return false;
 if(!AsCollisionData(other))return false;
 if(other->m_28!=m_28)return false;
 if(other->m_24!=m_24)return false;
 CollisionData* a=other->m_2c;
 if(a && m_2c){int b=m_2c->unk0c();if(a->unk0c()!=b)return false;}
 else if(a!=m_2c)return false;
 return true;
}
}   // namespace ns_NiCollisionData_IsEqual

// @f4 0x141be0310
namespace ns_NiCollisionData_ctor_NiAVObject {
class NiAVObject;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO_2;
extern const void* NiCollisionData_vftable[];

struct NiCollisionData;

void NiCollisionObject_ctor_NiAVObject(NiCollisionData* self, NiAVObject* sceneObject);

// NiCollisionData: an NiCollisionObject (0x18 bytes) with velocities, modes and bounding data.
struct NiCollisionData
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    NiAVObject* sceneObject;
    NiPoint3 localVelocity;
    NiPoint3 worldVelocity;
    uint32_t propagationMode;
    uint32_t collisionMode;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    uint16_t unk70;
    uint16_t unk72;
    uint16_t unk74;
    uint8_t unk76;

    NiCollisionData* NiCollisionData_ctor_NiAVObject(NiAVObject* object);
};

NiCollisionData* NiCollisionData::NiCollisionData_ctor_NiAVObject(NiAVObject* object)
{
    NiCollisionObject_ctor_NiAVObject(this, object);
    vtable = NiCollisionData_vftable;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    localVelocity = NiPoint3_ZERO_2;
    worldVelocity = NiPoint3_ZERO_2;
    unk38 = 0;
    unk40 = 0;
    unk48 = 0;
    unk72 = 0;
    unk74 = 0;
    unk50 = 0;
    unk58 = 0;
    unk76 = 0;
    propagationMode = 2;
    collisionMode = 3;
    return this;
}
}   // namespace ns_NiCollisionData_ctor_NiAVObject

// @f4 0x141be03c0
namespace ns_NiCollisionData_dtor {
// src: FNV nicollisiondata.cpp teardown; target layout and vtable binding.
extern const unsigned char NiCollisionData_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
inline void FreeBuffer(void* data){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(data,false);}
struct Child{virtual void slot0();virtual void slot1();virtual void Delete(unsigned);};struct Owner{virtual void Delete(unsigned);};
struct CollisionView{const void* vptr;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;Child* first;Child* second;Owner* third;void* field50;void* field58;void* buffer60;void* buffer68;void NiCollisionObject_dtor();void NiCollisionData_dtor();};
void CollisionView::NiCollisionData_dtor(){void* buffer=buffer60;vptr=NiCollisionData_vftable;FreeBuffer(buffer);FreeBuffer(buffer68);if(first)first->Delete(1);if(second)second->Delete(1);if(third)third->Delete(1);third=0;NiCollisionObject_dtor();}
}   // namespace ns_NiCollisionData_dtor

// @f4 0x141be04a0
namespace ns_NiCollisionData_SetSceneGraphObject {
void NiCollisionObject_SetSceneGraphObject();

void NiCollisionData_SetSceneGraphObject(void)
{
    NiCollisionObject_SetSceneGraphObject();
    return;
}
}   // namespace ns_NiCollisionData_SetSceneGraphObject

// @f4 0x141be04b0
namespace ns_NiCollisionData_CreateWorldVertices {
// Does nothing (an empty override or callback).
void NiCollisionData_CreateWorldVertices()
{
}
}   // namespace ns_NiCollisionData_CreateWorldVertices

// @f4 0x141be04c0
namespace ns_NiCollisionData_UpdateWorldVertices {
// Does nothing (an empty override or callback).
void NiCollisionData_UpdateWorldVertices()
{
}
}   // namespace ns_NiCollisionData_UpdateWorldVertices

// @f4 0x141be04d0
namespace ns_NiCollisionData_DestroyWorldVertices {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x60];
    void* ptr60;
    uint8_t unk68[8];
    uint8_t b70;
};

extern "C" void NiCollisionData_DestroyWorldVertices(Cls* self)
{
    void* p = self->ptr60;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    self->ptr60 = nullptr;
    self->b70 = 0;
}
}   // namespace ns_NiCollisionData_DestroyWorldVertices

// @f4 0x141be0530
namespace ns_NiCollisionData_CreateWorldNormals {
// Does nothing (an empty override or callback).
void NiCollisionData_CreateWorldNormals()
{
}
}   // namespace ns_NiCollisionData_CreateWorldNormals

// @f4 0x141be0540
namespace ns_NiCollisionData_UpdateWorldNormals {
// Does nothing (an empty override or callback).
void NiCollisionData_UpdateWorldNormals()
{
}
}   // namespace ns_NiCollisionData_UpdateWorldNormals

// @f4 0x141be0550
namespace ns_NiCollisionData_DestroyWorldNormals {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

// NiCollisionData  // src: PDB 1.10.155
struct NiCollisionData
{
    char base[0x18];
    float m_kLocalVelocity[3];
    float m_kWorldVelocity[3];
    int m_ePropagationMode;
    int m_eCollisionMode;
    void* m_pkModelABV;
    void* m_pkWorldABV;
    void* m_pkOBBRoot;
    void* m_pfnCollideCallback;
    void* m_pvCollideCallbackData;
    void* m_pkWorldVertex;
    void* m_pkWorldNormal;
    bool m_bWorldVerticesNeedUpdate;
    bool m_bWorldNormalsNeedUpdate;
    unsigned short m_usNumVertices;
    unsigned short m_usNumTriangles;
    bool m_bAuxCallbacks;
};

// NiCollisionData::DestroyWorldNormals  // src: PDB 1.10.155
void NiCollisionData_DestroyWorldNormals(NiCollisionData* self)
{
    void* worldNormal = self->m_pkWorldNormal;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)worldNormal, 0);
    self->m_pkWorldNormal = nullptr;
    self->m_bWorldNormalsNeedUpdate = false;
}
}   // namespace ns_NiCollisionData_DestroyWorldNormals

// @f4 0x141be05b0
namespace ns_NiCollisionData_Initialize {
extern "C" void* NiBoundingVolume_CreateFromStream(void* self);
extern "C" void NiCollisionData_SetModelSpaceABV(void* self, void* ptr);

struct Cls {
    void* vtable;
    uint8_t unk08[0x28];
    uint32_t unk30;
};

struct Param {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void NiCollisionData_Initialize(Cls* self, Param* param)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* arg = param->unk00;
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x140 / 8]);
    fn(self, arg);
    self->unk30 = param->unk08;
    if (param->unk10 > 0) {
        void* p = NiBoundingVolume_CreateFromStream(param->unk18);
        NiCollisionData_SetModelSpaceABV(self, p);
    }
}
}   // namespace ns_NiCollisionData_Initialize

// @f4 0x141be0600
namespace ns_NiCollisionData_Convert {
struct BoundingVolume;

struct NiCollisionData
{
    uint8_t collisionObjectState[0x30];
    uint32_t propagationMode;
    uint32_t collisionMode;
    BoundingVolume* volume;

    void Convert(uint32_t version);

    void ConvertMode(uint32_t mode)
    {
        BoundingVolume* bounds = volume;
        propagationMode = mode;
        collisionMode = bounds ? 2 : 0;
    }
};

void NiCollisionData::Convert(uint32_t version)
{
    if (version < 0x0a000106)
    {
        switch (propagationMode)
        {
        case 0:
            ConvertMode(3);
            return;
        case 1:
            propagationMode = 3;
            return;
        case 2:
            ConvertMode(0);
            return;
        case 3:
            ConvertMode(2);
            return;
        case 4:
            propagationMode = 2;
            return;
        }
    }
}
}   // namespace ns_NiCollisionData_Convert

// @f4 0x141be0690
namespace ns_NiCollisionData_SetModelSpaceABV {
struct NiBoundingVolume
{
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
    virtual void v3();
    virtual void v4();
    virtual void v5(NiBoundingVolume*, void*);
    virtual NiBoundingVolume* v6();
};

struct CollisionTarget
{
    uintptr_t unk00, unk08, unk10, unk18;
    uintptr_t unk20, unk28, unk30, unk38;
    uintptr_t unk40, unk48, unk50, unk58;
    uintptr_t unk60, unk68, unk70;
};

struct NiCollisionData
{
    uintptr_t unk00, unk08;
    CollisionTarget* target;
    uintptr_t unk18, unk20, unk28, unk30;
    NiBoundingVolume* modelVolume;
    NiBoundingVolume* worldVolume;
    void SetBoundingVolume(NiBoundingVolume* volume);
};

// src: Fallout New Vegas NiCollisionData::SetBoundingVolume twin.
void NiCollisionData::SetBoundingVolume(NiBoundingVolume* volume)
{
    if (modelVolume)
        modelVolume->v2(1);
    if (worldVolume)
        worldVolume->v2(1);
    modelVolume = volume;
    if (volume)
    {
        worldVolume = volume->v6();
        if (target)
            worldVolume->v5(modelVolume, &target->unk70);
    }
    else
    {
        worldVolume = 0;
    }
}
}   // namespace ns_NiCollisionData_SetModelSpaceABV

// @f4 0x141be0720
namespace ns_NiCollisionData_FindCollisionProcessing {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Pair;

typedef int (*CallbackFn)(Pair*);

struct SubObj {
    uint8_t pad00[0x50];
    CallbackFn fn;
};

struct Node {
    uint8_t pad00[0x100];
    SubObj* sub;
};

struct Pair {
    Node* objA;
    Node* objB;
    Node* colA;
    Node* colB;
    uint8_t pad20[0x10];
    Vec3 vecA;
    Vec3 vecB;
    void* ptrA;
    void* ptrB;
};

class Handler {
public:
    int NiCollisionData_FindCollisionProcessing(Pair* pair, uint32_t a, uint32_t b);

    uint8_t pad00[0x76];
    uint8_t flag76;
};

int Handler::NiCollisionData_FindCollisionProcessing(Pair* pair, uint32_t a, uint32_t b)
{
    int res1 = 0;
    int res2 = 0;
    bool run = true;

    if (!flag76 && (a <= 1 || b <= 1)) {
        run = false;
    } else {
        if (pair->colA) {
            SubObj* sub = pair->colA->sub;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res1 = fn(pair);
                } else if (pair->objA) {
                    SubObj* objSub = pair->objA->sub;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res1 = objFn(pair);
                        }
                    }
                }
            }
        }
    }

    Node* oldObjA = pair->objA;
    Node* oldObjB = pair->objB;
    Node* oldColA = pair->colA;
    Node* oldColB = pair->colB;
    Vec3 oldVecA = pair->vecA;
    Vec3 oldVecB = pair->vecB;
    void* oldPtrA = pair->ptrA;
    void* oldPtrB = pair->ptrB;

    pair->ptrA = oldPtrB;
    pair->ptrB = oldPtrA;
    pair->vecA = oldVecB;
    pair->vecB = oldVecA;
    pair->colA = oldColB;
    pair->colB = oldColA;
    pair->objA = oldObjB;
    pair->objB = oldObjA;

    if (run) {
        if (pair->colA) {
            SubObj* sub = pair->colA->sub;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res2 = fn(pair);
                } else if (pair->objA) {
                    SubObj* objSub = pair->objA->sub;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res2 = objFn(pair);
                        }
                    }
                }
            }
        }
    }

    pair->ptrA = oldPtrA;
    pair->ptrB = oldPtrB;
    pair->vecA = oldVecA;
    pair->vecB = oldVecB;
    pair->colA = oldColA;
    pair->colB = oldColB;
    pair->objA = oldObjA;
    pair->objB = oldObjB;

    if (res1 == 0 && res2 == 0) {
        return 0;
    }
    if (res1 == 1 || res2 == 1) {
        return 1;
    }
    return 2;
}
}   // namespace ns_NiCollisionData_FindCollisionProcessing

// @f4 0x141be0930
namespace ns_NiCollisionData_TestCollisionProcessing {
struct Object {
    char unk00[0x76];
    bool forced;  // 76
};

// src: reasoned; 1 when forced or when both counts exceed 1. Name unknown.
int NiCollisionData_TestCollisionProcessing(const Object* object, unsigned int width, unsigned int height)
{
    return object->forced || (width > 1 && height > 1);
}
}   // namespace ns_NiCollisionData_TestCollisionProcessing

// @f4 0x141be0950
namespace ns_NiCollisionData_UpdateWorldData {
extern bool NiCollisionData_ms_bComputeWorldVelocity;
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} Point& operator+=(const Point& p){x+=p.x;y+=p.y;z+=p.z;return *this;}};
struct Matrix{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct Collision;
struct Object{void* vtable;void* field08;void* field10;void* field18;void* field20;Object* parent;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Matrix world;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Collision* collision;};
struct Target{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void Update(void*,const Matrix&);};
struct Collision{void* vtable;void* field08;Object* scene;Point localVelocity;Point worldVelocity;void* field30;void* collision;Target* target;void* field48;void* field50;void* field58;void* field60;void* field68;bool flag70,flag71;Object* NiCollisionData_FindAncestorWithCollisionData(Object*);void NiCollisionData_UpdateWorldData(Object*);};
void Collision::NiCollisionData_UpdateWorldData(Object*){
 if(collision)target->Update(collision,scene->world);
 if(NiCollisionData_ms_bComputeWorldVelocity){Object* parent=scene->parent;if(parent){Collision* data=0;
 if(scene){Object* node=scene->parent;if(node){if(!node->collision)node=NiCollisionData_FindAncestorWithCollisionData(node);if(node)data=node->collision;}}
 if(data){worldVelocity=parent->world*localVelocity;worldVelocity+=data->worldVelocity;}else worldVelocity=parent->world*localVelocity;
 }else worldVelocity=localVelocity;}
 flag71=flag70=true;
}
}   // namespace ns_NiCollisionData_UpdateWorldData

// @f4 0x141be0b50
namespace ns_NiCollisionData_CreateOBB {
// Does nothing (an empty override or callback).
void NiCollisionData_CreateOBB()
{
}
}   // namespace ns_NiCollisionData_CreateOBB

// @f4 0x141be0b60
namespace ns_NiCollisionData_DestroyOBB {
class Object {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

struct Owner {
    char unk00[0x48];
    Object* object;  // 48
};

// src: reasoned; deletes the owned object and clears the pointer. Name unknown.
void NiCollisionData_DestroyOBB(Owner* owner)
{
    if (owner->object) {
        owner->object->DeletingDestructor(1);
    }
    owner->object = 0;
}
}   // namespace ns_NiCollisionData_DestroyOBB

// @f4 0x141be0b90
namespace ns_NiCollisionData_TestOBBCollisions {
struct Vec3i
{
    uint32_t x, y, z;
};

struct Shape
{
    virtual void v00();
    virtual void Process(Shape* other, void* p3, void* xform, uint32_t a, uint32_t b);
    float scale;                      // 0x08
    char pad0c[0x10];
    Vec3i dir;              // 0x1c
};

struct Body
{
    char pad00[0x10];
    char* xform;                      // 0x10
    char pad18[0xc];
    Vec3i dir;              // 0x24
    char pad30[0x18];
    Shape* shape;           // 0x48

    void NiCollisionData_TestOBBCollisions(float scale, Body* other, void* p3, char* xform2, uint32_t a, uint32_t b);
};

void NiOBBRoot_Transform(Shape* shape, void* xform);

void Body::NiCollisionData_TestOBBCollisions(float s, Body* other, void* p3, char* xform2, uint32_t a, uint32_t b)
{
    Shape* shapeA = shape;
    char* worldA = xform + 0x70;
    shapeA->scale = s;
    shapeA->dir = dir;
    NiOBBRoot_Transform(shapeA, worldA);
    Shape* shapeB = other->shape;
    char* worldB = xform2 + 0x70;
    shapeB->scale = s;
    shapeB->dir = other->dir;
    NiOBBRoot_Transform(shapeB, worldB);
    shape->Process(other->shape, p3, xform2, a, b);
}
}   // namespace ns_NiCollisionData_TestOBBCollisions

// @f4 0x141be0c50
namespace ns_NiCollisionData_FindOBBCollisions {
struct Shape {
    uint8_t unk00[8];
    float radius;
    uint8_t unk0c[0x10];
    float x;
    float y;
    float z;
};

struct Body {
    uint8_t unk00[0x70];
    uint8_t transform[0x10];
};

void NiOBBRoot_Transform(Shape* shape, void* transform);

class Collector {
public:
    virtual void v00();
    virtual void v01();
    virtual void Collide(Shape* other, void* c, void* d, void* e, Body* f, uint32_t g, uint32_t h, void* i);
};

struct Collidable {
    uint8_t unk00[0x10];
    Body* body;
    uint8_t unk18[0xc];
    float x;
    float y;
    float z;
    uint8_t unk30[0x18];
    Shape* shape;
};

// Prepares both shapes and runs the collector.
void NiCollisionData_FindOBBCollisions(Collidable* first, float radius, Collidable* second, void* c, void* d, void* e, Body* body, uint32_t g, uint32_t h, void* i) {
    Shape* shape = first->shape;
    void* transform = first->body->transform;
    shape->radius = radius;
    shape->x = first->x;
    shape->y = first->y;
    shape->z = first->z;
    NiOBBRoot_Transform(shape, transform);
    shape = second->shape;
    shape->radius = radius;
    shape->x = second->x;
    shape->y = second->y;
    shape->z = second->z;
    NiOBBRoot_Transform(shape, body->transform);
    reinterpret_cast<Collector*>(first->shape)->Collide(second->shape, c, d, e, body, g, h, i);
}
}   // namespace ns_NiCollisionData_FindOBBCollisions

// @f4 0x141be0d40
namespace ns_NiCollisionData_GetWorldTriangle {
// Always false (a trivial override).
bool NiCollisionData_GetWorldTriangle()
{
    return false;
}
}   // namespace ns_NiCollisionData_GetWorldTriangle

// @f4 0x141be0d50
namespace ns_NiCollisionData_GetCollisionTestType {
// src: PC_PDB_2019 0x141be0d50

class NiCollisionData;

class NiAVObject
{
public:
    uint8_t unk000[0x100];
    NiCollisionData* m_spCollisionObject;   // +0x100
};

class NiCollisionData
{
public:
    enum CollisionMode
    {
        USE_OBB = 0,
        USE_TRI = 1,
        USE_ABV = 2,
        NOTEST = 3,
        USE_NIBOUND = 4
    };

    enum CollisionTest
    {
        OBB_OBB = 0,
        OBB_TRI = 1,
        OBB_ABV = 2,
        OBB_NIBOUND = 3,
        TRI_TRI = 4,
        TRI_ABV = 5,
        TRI_NIBOUND = 6,
        ABV_ABV = 7,
        ABV_NIBOUND = 8,
        NIBOUND_NIBOUND = 9,
        NOTEST_NOTEST = 10
    };

    uint8_t unk00[0x34];
    CollisionMode m_eCollisionMode;     // +0x34

    static CollisionTest GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2);
};

NiCollisionData::CollisionTest NiCollisionData::GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2)
{
    int iMode1 = pkObj1->m_spCollisionObject->m_eCollisionMode;
    int iMode2 = pkObj2->m_spCollisionObject->m_eCollisionMode;

    if (iMode1 == NOTEST || iMode2 == NOTEST)
        return NOTEST_NOTEST;

    if (iMode2 < iMode1)
    {
        int iTemp = iMode1;
        iMode1 = iMode2;
        iMode2 = iTemp;
    }

    switch (static_cast<unsigned int>(iMode1 * 5 + iMode2))
    {
    case USE_OBB * 5 + USE_TRI:         return OBB_TRI;
    case USE_OBB * 5 + USE_ABV:         return OBB_ABV;
    case USE_OBB * 5 + USE_NIBOUND:     return OBB_NIBOUND;
    case USE_TRI * 5 + USE_TRI:         return TRI_TRI;
    case USE_TRI * 5 + USE_ABV:         return TRI_ABV;
    case USE_TRI * 5 + USE_NIBOUND:     return TRI_NIBOUND;
    case USE_ABV * 5 + USE_ABV:         return ABV_ABV;
    case USE_ABV * 5 + USE_NIBOUND:     return ABV_NIBOUND;
    case USE_NIBOUND * 5 + USE_NIBOUND: return NIBOUND_NIBOUND;
    case USE_OBB * 5 + USE_OBB:         return OBB_OBB;
    }
    return OBB_OBB;
}
}   // namespace ns_NiCollisionData_GetCollisionTestType

// @f4 0x141be0e50
namespace ns_NiCollisionData_ctor_void {
// NiCollisionObject::NiCollisionObject  // src: PDB 1.10.155
extern void NiCollisionObject_ctor_NiAVObject(void* pThis, void* pArg);

extern const unsigned char NiCollisionData_vftable[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// NiCollisionData  // src: PDB 1.10.155
struct NiCollisionData
{
    const unsigned char* vftable;            // 0x00
    unsigned char m_pad08[0x10];             // 0x08
    NiPoint3 m_kLocalVelocity;               // 0x18
    NiPoint3 m_kWorldVelocity;               // 0x24
    int m_ePropagationMode;                  // 0x30
    int m_eCollisionMode;                    // 0x34
    void* m_pkModelABV;                      // 0x38
    void* m_pkWorldABV;                      // 0x40
    void* m_pkOBBRoot;                       // 0x48
    void* m_pfnCollideCallback;              // 0x50
    void* m_pvCollideCallbackData;           // 0x58
    NiPoint3* m_pkWorldVertex;               // 0x60
    NiPoint3* m_pkWorldNormal;               // 0x68
    bool m_bWorldVerticesNeedUpdate;         // 0x70
    bool m_bWorldNormalsNeedUpdate;          // 0x71
    unsigned short m_usNumVertices;          // 0x72
    unsigned short m_usNumTriangles;         // 0x74
    bool m_bAuxCallbacks;                    // 0x76
};

// NiCollisionData::NiCollisionData  // src: PDB 1.10.155
NiCollisionData* NiCollisionData_ctor_void(NiCollisionData* pThis)
{
    NiCollisionObject_ctor_NiAVObject(pThis, nullptr);
    pThis->vftable = NiCollisionData_vftable;
    pThis->m_pkWorldVertex = nullptr;
    pThis->m_pkWorldNormal = nullptr;
    pThis->m_bWorldVerticesNeedUpdate = false;
    pThis->m_bWorldNormalsNeedUpdate = false;
    NiPoint3* localVelocity = &pThis->m_kLocalVelocity;
    localVelocity->x = NiPoint3_ZERO_2;
    localVelocity->y = NiPoint3_ZERO_y;
    localVelocity->z = NiPoint3_ZERO_z;
    NiPoint3* worldVelocity = &pThis->m_kWorldVelocity;
    worldVelocity->x = NiPoint3_ZERO_2;
    worldVelocity->y = NiPoint3_ZERO_y;
    worldVelocity->z = NiPoint3_ZERO_z;
    pThis->m_pkModelABV = nullptr;
    pThis->m_pkWorldABV = nullptr;
    pThis->m_pkOBBRoot = nullptr;
    pThis->m_usNumVertices = 0;
    pThis->m_usNumTriangles = 0;
    pThis->m_pfnCollideCallback = nullptr;
    pThis->m_pvCollideCallbackData = nullptr;
    pThis->m_bAuxCallbacks = false;
    pThis->m_ePropagationMode = 2;
    pThis->m_eCollisionMode = 3;
    return pThis;
}
}   // namespace ns_NiCollisionData_ctor_void

// @f4 0x141be0f00
namespace ns_NiCollisionData_FindAncestorWithCollisionData {
struct Node
{
    uint8_t unknown000[0x28];
    Node* unknown028;
    uint8_t unknown030[0xd0];
    void* unknown100;
};

Node* NiCollisionData_FindAncestorWithCollisionData(void* context, Node* object)
{
    if (object == nullptr)
        return nullptr;
    do
    {
        object = object->unknown028;
        if (object == nullptr)
            return nullptr;
    } while (object->unknown100 == nullptr);
    return object;
}
}   // namespace ns_NiCollisionData_FindAncestorWithCollisionData

// @f4 0x141be0f30
namespace ns_NiCollisionData_SetPrecacheAttributes {
// Does nothing (an empty override or callback).
void NiCollisionData_SetPrecacheAttributes()
{
}
}   // namespace ns_NiCollisionData_SetPrecacheAttributes

// @f4 0x141be0f40
namespace ns_CreateNS_NiCollisionData_Create {
void NiCollisionData_CreateObject();

void CreateNS_NiCollisionData_Create(void)
{
    NiCollisionData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiCollisionData_Create

// @f4 0x141be0f50
namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode

// @f4 0x141be0f70
namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode

// @f4 0x141be0f90
namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_CollisionMode {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_CollisionMode

// @f4 0x141be0fb0
namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_PropagationMode {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_PropagationMode

// @f4 0x141be0fd0
namespace ns_NiStreamLoadEnum_NiCollisionData_CollisionMode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadEnum_NiCollisionData_CollisionMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_NiCollisionData_CollisionMode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiCollisionData_CollisionMode

// @f4 0x141be1000
namespace ns_NiStreamLoadEnum_NiCollisionData_PropagationMode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadEnum_NiCollisionData_PropagationMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_NiCollisionData_PropagationMode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiCollisionData_PropagationMode

// @f4 0x141be1030
namespace ns_NiStreamSaveEnum_NiCollisionData_CollisionMode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveEnum_NiCollisionData_CollisionMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveEnum_NiCollisionData_CollisionMode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamSaveEnum_NiCollisionData_CollisionMode

// @f4 0x141be1060
namespace ns_NiStreamSaveEnum_NiCollisionData_PropagationMode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveEnum_NiCollisionData_PropagationMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveEnum_NiCollisionData_PropagationMode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamSaveEnum_NiCollisionData_PropagationMode

// @f4 0x141be1100
namespace ns_NiCollisionData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCollisionData;

void NiCollisionData_dtor(NiCollisionData* object);  // NiCollisionData's destructor

// src: RTTI (slot 0 of NiCollisionData's vtable, .?AVNiCollisionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCollisionData* object, unsigned int flags)
{
    NiCollisionData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiCollisionData_scalar_deleting_dtor

// @f4 0x141be1180
namespace ns_NiCollisionData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiCollisionData_ms_RTTI;

class NiCollisionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCollisionData::GetRTTI() const
{
    return &NiCollisionData_ms_RTTI;
}
}   // namespace ns_NiCollisionData_GetRTTI

// @f4 0x141be1190
namespace ns_NiCollisionData_GetVelocity {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Float3
{
    float x;
    float y;
    float z;
};

struct Object
{
    Float3 NiCollisionData_GetVelocity();
};

Float3 Object::NiCollisionData_GetVelocity()
{
    Float3 result;
    result.x = NiPoint3_ZERO_2;
    result.y = NiPoint3_ZERO_y;
    result.z = NiPoint3_ZERO_z;
    return result;
}
}   // namespace ns_NiCollisionData_GetVelocity

// @f4 0x141be11c0
namespace ns_NiCollisionData_GetWorldVelocity {
// lea rax, [rcx + 0x24]. // src: reasoned name

void* NiCollisionData_GetWorldVelocity(void* self)
{
    return (char*)self + 0x24;
}
}   // namespace ns_NiCollisionData_GetWorldVelocity

// @f4 0x141be11d0
namespace ns_NiCollisionData_MarkNormalsAsChanged {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
    uint8_t unk71;
};

void NiCollisionData_MarkNormalsAsChanged(UnkObject* self) {
    self->unk71 = 1;
}
}   // namespace ns_NiCollisionData_MarkNormalsAsChanged

// @f4 0x141be11e0
namespace ns_NiCollisionData_MarkVerticesAsChanged {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void NiCollisionData_MarkVerticesAsChanged(UnkObject* self) {
    self->unk70 = 1;
}
}   // namespace ns_NiCollisionData_MarkVerticesAsChanged

// @f4 0x141be11f0
namespace ns_NiCollisionData_SetCollisionMode {
struct Object
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

// Sets the 32-bit field at offset 0x34.
void NiCollisionData_SetCollisionMode(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_NiCollisionData_SetCollisionMode

// @f4 0x141be1200
namespace ns_NiOBBRoot_SetDeltaTime {
struct Self {
    void* f000;
    float value;
};

// src: reasoned - float accessor at offset 0x8
void NiOBBRoot_SetDeltaTime(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiOBBRoot_SetDeltaTime

// @f4 0x141be1210
namespace ns_NiCollisionData_SetPropagationMode {
struct Object
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Sets the 32-bit field at offset 0x30.
void NiCollisionData_SetPropagationMode(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_NiCollisionData_SetPropagationMode

// @f4 0x141be1220
namespace ns_NiOBBRoot_SetVelocity {
// src: REASONED copies the observed fields in order.
void CopyDword0To1CAnd4To20And8To24(uint32_t* dest, const uint32_t* src) {
    dest[7] = src[0];
    dest[8] = src[1];
    dest[9] = src[2];
}
}   // namespace ns_NiOBBRoot_SetVelocity

// @f4 0x142af0720
namespace ns_init_NiCollisionData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiCollisionData_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiCollisionData type by name.  src: STRING "NiCollisionData"
void init_NiCollisionData_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionData_ms_RTTI, "NiCollisionData", &NiCollisionObject_ms_RTTI);
}
}   // namespace ns_init_NiCollisionData_ms_RTTI
