// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include "BSScrapArray.h"
#include <atomic>

// @f4 0x14161d2d0
namespace ns_BShkbAnimationGraph_KillNonTransControllers {
class BShkNonTransformController
{
public:
    virtual ~BShkNonTransformController();
};

template <class T>
class BSTArray_14161d2d0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t QSize() const { return size; }
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

class BShkbAnimationGraph
{
public:
    void KillNonTransControllers();

    char pad000[0x2b8];
    BSTArray_14161d2d0<BShkNonTransformController*> NonTransControllerA;  // 0x2b8
};

// src: PC_PDB_2019 0x14161d2d0
void BShkbAnimationGraph::KillNonTransControllers()
{
    for (uint32_t i = 0; i < NonTransControllerA.QSize(); ++i)
    {
        BShkNonTransformController* controller = NonTransControllerA[i];
        if (controller)
            delete controller;
    }
    NonTransControllerA.Clear();
}
}   // namespace ns_BShkbAnimationGraph_KillNonTransControllers

// @f4 0x14161d350
namespace ns_BShkbAnimationGraph_OutputToGamebryo {
extern void BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint64_t, uint64_t);

short BShkbAnimationGraph_OutputToGamebryo(int64_t argument1, uint16_t argument2)
{
  if (argument2 != 0) {
    BShkbUtils_SyncSceneGraphs((uint64_t)((int64_t)*(short *)(**(int64_t **)(argument1 + 0x1f8) + 0x34) +
                  **(int64_t **)(argument1 + 0x1f8)), (uint64_t)(argument1 + 0x2a0), (uint64_t)(argument2), (uint64_t)(argument1 + 0x360));
  }
  return argument2;
}
}   // namespace ns_BShkbAnimationGraph_OutputToGamebryo

// @f4 0x14161d3a0
namespace ns_BShkbAnimationGraph_SyncNonTransControllers {
struct hkbGeneratorOutput {
    void* m_tracks;
    bool m_deleteTracks;
};

struct NonTransformControllerVTable {
    void* pad00[2];
    void (*Sync)(void* controller, hkbGeneratorOutput& arOutput);
};

struct NonTransformController {
    NonTransformControllerVTable* vtable;
};

struct BShkbAnimationGraph {
    uint8_t pad00[0x2b8];
    BSTArrayHeapAllocator NonTransControllerA_allocator;
    BSTArrayBase NonTransControllerA_base;
    uint8_t pad2c8[0xf6];
    bool bDirtyNonTransTargets;
    uint8_t pad3c3[0x1ad];

    void SyncNonTransControllers(hkbGeneratorOutput& arOutput);
};

void BShkbAnimationGraph_RescanNonTransTargets(BShkbAnimationGraph* graph);

// src: PC_PDB_2019 0x14161d3a0
void BShkbAnimationGraph::SyncNonTransControllers(hkbGeneratorOutput& arOutput)
{
    if (bDirtyNonTransTargets)
        BShkbAnimationGraph_RescanNonTransTargets(this);

    NonTransformController** begin = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data);
    NonTransformController** end = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data) + NonTransControllerA_base.size;
    for (NonTransformController** it = begin; it != end; ++it) {
        NonTransformController* controller = *it;
        if (controller)
            controller->vtable->Sync(controller, arOutput);
    }
}
}   // namespace ns_BShkbAnimationGraph_SyncNonTransControllers

// @f4 0x14161d430
namespace ns_BShkbAnimationGraph_RescanNonTransTargets {
uint64_t BSTArray_ForEach_NonTransControllerTargetFinder(int64_t *a1, int64_t *a2);
int64_t * NonTransControllerTargetFinder_ctor(int64_t *a1, int64_t *a2, int64_t a3);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BShkbAnimationGraph_RescanNonTransTargets(int64_t a1)
{
    int64_t l2 = *(int64_t *)(a1 + 0x240);
    int64_t l3 = *(int64_t *)(l2 + 0x20);
    if (l3 != 0) {
        HkAddReference((void *)l3);
    }
    int64_t *pl4 = *(int64_t **)(l2 + 0x20);
    if (pl4 != (int64_t *)0x0) {
        uint64_t u5 = *(uint64_t *)(a1 + 0x388);
        HkAddReference((void *)pl4);
        int64_t *h8 = pl4;
        int64_t *s28[4];
        NonTransControllerTargetFinder_ctor((int64_t *)s28, (int64_t *)&h8, u5);
        BSTArray_ForEach_NonTransControllerTargetFinder((int64_t *)(a1 + 0x2b8), (int64_t *)s28);
        *(uint8_t *)(a1 + 0x3c2) = 0;
        if (s28[0] != (int64_t *)0x0) {
            HkReferencedObject* o = (HkReferencedObject*)s28[0];
            if (((o->m8 >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&o->m8;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
                if ((newVal & 0xffff) == 0)
                {
                    ((HkReferencedObject*)s28[0])->vf3();
                }
            }
        }
        HkRemoveReference((void *)pl4);
    }
}
}   // namespace ns_BShkbAnimationGraph_RescanNonTransTargets

// @f4 0x141620eb0
namespace ns_BShkbAnimationGraph_GetProjectNameImpl {
struct Obj { char m_pad[1]; };
Obj* BShkbAnimationGraph_GetProjectNameImpl(Obj* self) { return (Obj*)((char*)self + 0x360); }
}   // namespace ns_BShkbAnimationGraph_GetProjectNameImpl

// @f4 0x141628000
namespace ns_SetRagdollInterfaceOnCharacter {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;       // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct World
{
    char pad00[0x18];
    void* lock;                 // 0x18
};

struct Cell
{
    char pad00[0x18];
    World* world;     // 0x18
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock
{
    void* target;
    int mode;

    explicit WorldLock(Cell* cell) throw()
    {
        target = 0;
        mode = 2;
        if (cell)
        {
            World* world = cell->world;
            if (world)
            {
                void* lock = world->lock;
                if (!bhkAutoWorldMark_UseEmptyMarks && lock)
                {
                    hknpBSWorld_markForWrite(lock);
                    target = lock;
                    mode = 1;
                }
            }
        }
    }

    ~WorldLock() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

Cell* BSRagdollUtils_GetNPRagdollInterface(void* object) throw();

struct Owner
{
    char pad00[0x48];
    void* object;               // 0x48

    void hkbCharacter_setRagdollInterface(void* arg) throw();
    void SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(void* arg);
};

void Owner::SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(void* arg)
{
    Cell* cell = BSRagdollUtils_GetNPRagdollInterface(object);
    WorldLock lock(cell);
    ScopedMemoryContext context(0x73);
    hkbCharacter_setRagdollInterface(arg);
}
}   // namespace ns_SetRagdollInterfaceOnCharacter

// @f4 0x1416280e0
namespace ns_WriteSavedHavokVectorData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 4. Name unknown.
void* WriteSavedHavokVectorData(Object* object, const void* value)
{
    Block block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot04(&block);
}
}   // namespace ns_WriteSavedHavokVectorData

// @f4 0x141628120
namespace ns_ReadSavedHavokVectorData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 5 into a local block and copies it out. Name unknown.
int ReadSavedHavokVectorData(Object* object, void* result)
{
    Block block;
    object->Slot05(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace ns_ReadSavedHavokVectorData

// @f4 0x141628160
namespace ns_WriteSavedHavokQuaternionData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 3. Name unknown.
void* WriteSavedHavokQuaternionData(Object* object, const void* value)
{
    Block block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot03(&block);
}
}   // namespace ns_WriteSavedHavokQuaternionData

// @f4 0x1416281a0
namespace ns_ReadSavedHavokQuaternionData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 4 into a local block and copies it out. Name unknown.
int ReadSavedHavokQuaternionData(Object* object, void* result)
{
    Block block;
    object->Slot04(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace ns_ReadSavedHavokQuaternionData

// @f4 0x1416281e0
namespace ns_WriteSavedHavokQsTransformData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 2. Name unknown.
void* WriteSavedHavokQsTransformData(Object* object, const void* value)
{
    Block block;
    memcpy_s(&block, 48, value, 48);
    return object->Slot02(&block);
}
}   // namespace ns_WriteSavedHavokQsTransformData

// @f4 0x141628220
namespace ns_ReadSavedHavokQsTransformData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 3 into a local block and copies it out. Name unknown.
int ReadSavedHavokQsTransformData(Object* object, void* result)
{
    Block block;
    object->Slot03(&block);
    return memcpy_s(result, 48, &block, 48);
}
}   // namespace ns_ReadSavedHavokQsTransformData

// @f4 0x141628260
namespace ns_WriteSavedLookAtModifierBoneData {
struct hkVector4
{
    float x;
    float y;
    float z;
    float w;
};

typedef hkVector4 hkQuaternion;

struct hkMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct SavedLookAtModifierBoneData
{
    hkVector4 translation;       // 0x00
    hkQuaternion rotation;       // 0x10
    float f20;                   // 0x20
    float f24;                   // 0x24
    float f28;                   // 0x28
    hkMatrix3 matrix0;           // 0x2c
    hkMatrix3 matrix1;           // 0x5c
    float f8c;                   // 0x8c
    float f90;                   // 0x90
    hkMatrix3 matrix2;           // 0x94
    hkMatrix3 matrix3;           // 0xc4
    float fF4;                   // 0xf4
    float fF8;                   // 0xf8
};

struct IAnimationStreamWrite
{
    virtual void WriteBool(bool value) = 0;                                // 0x00
    virtual void WriteInt32(int32_t value) = 0;                            // 0x08
    virtual void WriteMatrix3(const hkMatrix3& value) = 0;                 // 0x10
    virtual void WriteQuaternion(const hkQuaternion& value) = 0;           // 0x18
    virtual void WriteVector4(const hkVector4& value) = 0;                 // 0x20
    virtual void WriteUnknown(const void* value) = 0;                      // 0x28
    virtual void WriteFloat(const float& value) = 0;                       // 0x30
};

// src: PC_PDB_2019 0x141628260
void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const SavedLookAtModifierBoneData& arBoneDataC)
{
    {
        hkVector4 vec;
        hkMatrix3 mat;

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.translation, sizeof(vec));
        arWriteTo.WriteVector4(vec);

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.rotation, sizeof(vec));
        arWriteTo.WriteQuaternion(vec);

        arWriteTo.WriteFloat(arBoneDataC.f20);
        arWriteTo.WriteFloat(arBoneDataC.f24);
        arWriteTo.WriteFloat(arBoneDataC.f28);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix0, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix1, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        arWriteTo.WriteFloat(arBoneDataC.f8c);
        arWriteTo.WriteFloat(arBoneDataC.f90);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix2, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix3, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);
    }

    arWriteTo.WriteFloat(arBoneDataC.fF4);
    arWriteTo.WriteFloat(arBoneDataC.fF8);
}
}   // namespace ns_WriteSavedLookAtModifierBoneData

// @f4 0x1416283d0
namespace ns_ReadSavedLookAtModifierBoneData {
class Stream_ReadSavedLookAtModifierBoneData
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void ReadMatrix(void *out);
    virtual void ReadVector4(void *out);
    virtual void ReadQuaternion(void *out);
    virtual void Unk_06();
    virtual void ReadFloat(void *out);
};

struct Quad_ReadSavedLookAtModifierBoneData { uint8_t bytes[16]; };
struct Mat_ReadSavedLookAtModifierBoneData { uint8_t bytes[48]; };

inline void ReadQuat(Stream_ReadSavedLookAtModifierBoneData *s, uint8_t *dst)
{
    Quad_ReadSavedLookAtModifierBoneData tmp;
    s->ReadQuaternion(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadVec(Stream_ReadSavedLookAtModifierBoneData *s, uint8_t *dst)
{
    Quad_ReadSavedLookAtModifierBoneData tmp;
    s->ReadVector4(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadMat(Stream_ReadSavedLookAtModifierBoneData *s, uint8_t *dst)
{
    Mat_ReadSavedLookAtModifierBoneData tmp;
    s->ReadMatrix(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

void ReadSavedLookAtModifierBoneData(Stream_ReadSavedLookAtModifierBoneData *a1, uint8_t *a2)
{
    ReadQuat(a1, a2);
    ReadVec(a1, a2 + 0x10);
    a1->ReadFloat(a2 + 0x20);
    a1->ReadFloat(a2 + 0x24);
    a1->ReadFloat(a2 + 0x28);
    ReadMat(a1, a2 + 0x2c);
    ReadMat(a1, a2 + 0x5c);
    a1->ReadFloat(a2 + 0x8c);
    a1->ReadFloat(a2 + 0x90);
    ReadMat(a1, a2 + 0x94);
    ReadMat(a1, a2 + 0xc4);
    a1->ReadFloat(a2 + 0xf4);
    a1->ReadFloat(a2 + 0xf8);
}
}   // namespace ns_ReadSavedLookAtModifierBoneData

// @f4 0x141628540
namespace ns_AssignBoneWeights {
// The owner.  src: reasoned name
struct Self
{
    char* m_p0;  // 0x00
};

// Fills the indexed 32-bit run with the value's bits.
// src: reasoned name
void AssignBoneWeights(Self* self, float value, int count)
{
    char* base = self->m_p0;
    long long row = *(short*)(base + 0x32);
    long long col = *(short*)(base + 0x34);
    int* p = (int*)(base + row * 0x30 + col);

    for (int i = 0; i < count; ++i)
        p[i] = *(int*)&value;
}
}   // namespace ns_AssignBoneWeights

// @f4 0x1416296c0
namespace ns_lambda_e1b71fb1_operator_call {
// Find functor: when the item's object at +0x20 is of the RTTI type bhkRagdollSystem_ms_RTTI (or derived from it), stores the
// object in the result slot; returns whether a result has been found.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

extern NiRTTI bhkRagdollSystem_ms_RTTI;

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();  // 10
};

struct Item
{
	uint64_t unk00;    // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	NiObject* object;  // 20
};

struct FindObjectFunctor
{
	bool lambda_e1b71fb1_operator_call(Item* a_item);

	NiObject** result;  // 00
};

bool FindObjectFunctor::lambda_e1b71fb1_operator_call(Item* a_item)
{
	NiObject* object = a_item->object;
	if (object) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == &bhkRagdollSystem_ms_RTTI) {
				*result = a_item->object;
				break;
			}
		}
	}
	return *result != 0;
}
}   // namespace ns_lambda_e1b71fb1_operator_call

// @f4 0x1416297c0
namespace ns_lambda_9d03d896_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_9d03d896_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_9d03d896_operator_call

// @f4 0x141629850
namespace ns_lambda_2af8fd66_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2af8fd66_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2af8fd66_operator_call

// @f4 0x1416298a0
namespace ns_lambda_2af8fd66_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2af8fd66_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2af8fd66_helper_func_cdecl

// @f4 0x141629930
namespace ns_AddUnique_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator {
class BSFixedString {
public:
    const char* m_data;

    bool operator==(const BSFixedString& a_rhs) const {
        return m_data == a_rhs.m_data;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;

    bool operator==(const BSTTuple& a_rhs) const {
        return First == a_rhs.First && Second == a_rhs.Second;
    }
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

template <class T, class Allocator>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x141629930
template <>
unsigned int AddUnique<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>& arArray,
    const BSTTuple<BSFixedString, BSFixedString>& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator

// @f4 0x1416299a0
namespace ns_AddUnique_BShkbAnimationGraph {
struct AnimGraphPtr {
    void* ptr;
};

struct AnimGraphArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t Find(const AnimGraphPtr& item) const
    {
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFFu; ++i) {
            AnimGraphPtr* entries = static_cast<AnimGraphPtr*>(allocator.data);
            if (entries[i].ptr == item.ptr) {
                index = i;
            }
        }
        return index;
    }
};

extern uint32_t BSTArray_Add_BShkbAnimationGraph(AnimGraphArray* self, const AnimGraphPtr& item);

uint32_t AddUnique_BShkbAnimationGraph(AnimGraphArray* self, const AnimGraphPtr& item)
{
    uint32_t index = self->Find(item);
    if (index == 0xFFFFFFFFu) {
        index = BSTArray_Add_BShkbAnimationGraph(self, item);
    }
    return index;
}
}   // namespace ns_AddUnique_BShkbAnimationGraph

// @f4 0x141629a00
namespace ns_BSTBTreePolicy_ClearEachImpl_BShkbAnimationGraph {
extern void BSTBTreePolicy_ClearNode_BShkbAnimationGraph(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BShkbAnimationGraph(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BShkbAnimationGraph(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BShkbAnimationGraph

// @f4 0x141629a60
namespace ns_BSTBTreePolicy_ClearNode_BShkbAnimationGraph {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BShkbAnimationGraph(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BShkbAnimationGraph(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BShkbAnimationGraph(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BShkbAnimationGraph

// @f4 0x141629d70
namespace ns_BSTArray_ConstructItems_BShkbAnimationGraph {
void LoadedBehavior_ctor_LoadedBehavior(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_u_int_u_int_LoadedBehavior(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            LoadedBehavior_ctor_LoadedBehavior(current, argument);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BShkbAnimationGraph

// @f4 0x141629e40
namespace ns_BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLayerData {
struct StringSlot
{
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

struct StringOwner
{
    void* unk00;
    StringSlot* slots;
};

void BSFixedString_ctor_BSFixedString(StringSlot* destination, const StringSlot* source);

void BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLayerData(StringOwner* owner, uint32_t index, uint32_t count, const StringSlot* source)
{
    StringSlot* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            BSFixedString_ctor_BSFixedString(slot, source);
            slot->unk08 = source->unk08;
            slot->unk0c = source->unk0c;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLayerData

// @f4 0x141629ea0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData {
namespace BShkbUtils {

struct SavedHavokVectorData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQuaternionData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQsTransformData {
    SavedHavokVectorData Translation;
    SavedHavokQuaternionData Rotation;
    SavedHavokVectorData Scale;
};

// The saved state of one bone of a look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedHavokVectorData CurrentFwdAxisLS;
    SavedHavokQuaternionData CurrentRotMS;
    float fCurrentGain;
    float fDefaultOffsetFwd;
    float fDefaultOffsetVert;
    SavedHavokQsTransformData CustomRefTransformMS;
    SavedHavokQsTransformData CustomRefTransformLS;
    float fCustomOffsetFwd;
    float fCustomOffsetVert;
    SavedHavokQsTransformData CurrentRefTransformMS;
    SavedHavokQsTransformData CurrentRefTransformLS;
    float fCurrentOffsetFwd;
    float fCurrentOffsetVert;
};

} // namespace BShkbUtils

// An array buffer taken from the thread's scrap heap.
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    template <class Arg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);

    unsigned int uiSize;
};

// Copy-constructs aiCount items from aP0 starting at aiStartIndex.  src: PC_PDB_2019 0x141629ea0
template <>
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructItems<const BShkbUtils::SavedLookAtModifierBoneData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BShkbUtils::SavedLookAtModifierBoneData& aP0)
{
    BShkbUtils::SavedLookAtModifierBoneData* pItem = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(pBuffer) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
        ::new (pItem) BShkbUtils::SavedLookAtModifierBoneData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData

// @f4 0x14162c010
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_bool_bool {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void BSFixedString_dtor(FixedString* string);

struct ScrapHeap;

void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);

// Hash-map bucket keyed by string: key, value and the chain link (null marks a free bucket).
struct HashEntry
{
    FixedString key;
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

typedef void (*EntryDestroyer)(HashEntry* entry, void* value);

// String-keyed hash map whose buckets come from a scrap heap.
struct StringHashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c
    void* sentinel;       // 0x10
    ScrapHeap* heap;      // 0x18
    HashEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_void_BSFixedString_bool_bool(EntryDestroyer destroy, bool freeMemory);
};

// Destroys every used bucket and its key, optionally releases the bucket array, and resets the free list.
void StringHashMap::BSTScatterTableBase_KillTable_void_BSFixedString_bool_bool(EntryDestroyer destroy, bool freeMemory)
{
    HashEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }
        if (freeMemory)
        {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_bool_bool

// @f4 0x14162c3b0
namespace ns_ReadNodeData_bool {
extern void BSFixedString_ctor_void(BSFixedString*);
extern void BSFixedString_ctor_BSFixedString(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(void *);

template<class Key, class Value>
class BSTScrapHashMap {
public:
  void *vptr;
  struct Entry {
    Key key;
    Value value;
    Entry *next;
    void Construct(const Key &newKey, const Value &newValue, Entry *following) {
      BSFixedString_ctor_BSFixedString(&key, newKey);
      value = newValue;
      next = following;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const Key &key, const Value &value) {
    unsigned secondHash;
    BSCRC32::GenerateCRC(secondHash, reinterpret_cast<uintptr_t>(key.pData), 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          entry->Construct(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32::GenerateCRC(homeHash, reinterpret_cast<uintptr_t>(entry->key.pData), 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            slot->Construct(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->Construct(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const Key &key, const Value &value) {
    do {
      if (entry->key.pData == key.pData) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void Read(bool &);
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};

namespace {
// src: PC_PDB_2019 0x14162c3b0
template<class T>
void ReadNodeData(IAnimationStreamRead &arReadFrom, BSTScrapHashMap<BSFixedString, T> &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  BSFixedString_ctor_void(&readDataName);
  for (unsigned i = 0; i < auiNumItems; ++i) {
    T readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.Read(readData);
    T oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
  BSFixedString_dtor(&readDataName);
}
template void ReadNodeData<bool>(IAnimationStreamRead&, BSTScrapHashMap<BSFixedString, bool>&, unsigned);
}
}   // namespace ns_ReadNodeData_bool

// @f4 0x14162c600
namespace ns_RemoveFirstEqual_BShkbAnimationGraph {
struct Item {
    uint32_t id;
    uint32_t pad;
    uint64_t key;
    uint32_t variant;
    uint32_t pad2;
};

struct ItemList {
    uint32_t flags;
    uint32_t pad;
    union {
        Item* heap;
        Item inlineItems[1];
    };
    uint32_t count;
};

void BSTArray_Remove_BShkbAnimationGraph(ItemList* list, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BShkbAnimationGraph(ItemList* list, const Item* wanted)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->count && found == 0xFFFFFFFF; ++i) {
        Item* items = (list->flags & 0x80000000) ? list->inlineItems : list->heap;
        if (items[i].id == wanted->id && items[i].variant == wanted->variant && items[i].key == wanted->key)
            found = i;
    }
    if (found != 0xFFFFFFFF)
        BSTArray_Remove_BShkbAnimationGraph(list, found, 1);
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BShkbAnimationGraph

// @f4 0x14162c690
namespace ns_RemoveFirstEqual_BShkbAnimationGraph_2 {
struct PairEntry {
    uint64_t first;
    uint64_t second;
};

struct PairArray {
    uint64_t unk00;
    PairEntry* items;
    uint64_t unk10;
    uint32_t size;
};

void BSTArray_Remove_BShkbAnimationGraph_2(PairArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BShkbAnimationGraph_2(PairArray* array, const PairEntry* value)
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry* entry = &array->items[i];
        if (entry->first == value->first && entry->second == value->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        BSTArray_Remove_BShkbAnimationGraph_2(array, index, 1);

    return index != UINT32_MAX;
}
}   // namespace ns_RemoveFirstEqual_BShkbAnimationGraph_2

// @f4 0x14162c710
namespace ns_RemoveFirstEqual_BShkbAnimationGraph_3 {
struct PairEntry {
    uint64_t first;
    uint64_t second;
};

struct PairArray {
    uint64_t unk00;
    PairEntry* items;
    uint64_t unk10;
    uint32_t size;
};

void BSTArray_Remove_BShkbAnimationGraph_2(PairArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BShkbAnimationGraph_3(PairArray* array, const PairEntry* value)
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry* entry = &array->items[i];
        if (entry->first == value->first && entry->second == value->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        BSTArray_Remove_BShkbAnimationGraph_2(array, index, 1);

    return index != UINT32_MAX;
}
}   // namespace ns_RemoveFirstEqual_BShkbAnimationGraph_3

// @f4 0x14162c790
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph {
struct ScatterEntry {
    uint16_t key;
    uint16_t value;
    ScatterEntry* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_BShkbAnimationGraph(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph

// @f4 0x14162c920
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> >, 8>
    StringShortMapTraits_t;
typedef BSTScatterTableKernel<StringShortMapTraits_t> StringShortMapKernel_t;

// src: PC_PDB_2019 0x14162c920
template bool StringShortMapKernel_t::SetAt<StringShortMapKernel_t::NoOpPreviousValueFunctor>(
    StringShortMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringShortMapKernel_t::Key& aKey, const StringShortMapKernel_t::Value& aValue,
    StringShortMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2

// @f4 0x14162ca90
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3 {
struct FixedStr {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14162ca90
bool ScatterTable::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3

// @f4 0x14162cc00
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2cc00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2cc00* m_next;     // 10

	ScatterEntry2cc00(const BSFixedString& a_key, void* const& a_value, ScatterEntry2cc00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3(ScatterEntry2cc00* a_entry, ScatterEntry2cc00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2cc00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2cc00* m_eolPtr;   // 10

	ScatterEntry2cc00* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4(ScatterEntry2cc00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2cc00* Find(ScatterEntry2cc00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2cc00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(ScatterEntry2cc00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable2cc00::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(ScatterEntry2cc00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2cc00* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2cc00(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2cc00* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry2cc00* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2cc00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2cc00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2cc00), entry, sizeof(ScatterEntry2cc00));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4

// @f4 0x14162cd70
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
void* __fastcall BSFixedString_ctor_BSFixedString(void* dst, const void* src);
void* __fastcall BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_5(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_BSFixedString(this, &o); }
    __forceinline FixedStr& operator=(const FixedStr& o) { BSFixedString_operator_assign_BSFixedString(this, &o); return *this; }
};

struct ValEntry {
    FixedStr name;
    uint32_t f08;
    __forceinline ValEntry(const ValEntry& o) : name(o.name), f08(o.f08) {}
    __forceinline ValEntry& operator=(const ValEntry& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry {
    FixedStr key;
    ValEntry val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, const ValEntry& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x14162cd70
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ValEntry& val);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ValEntry& val) {
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = val;
                result = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_5(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4(slot, sentinel, &key, &val);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5

// @f4 0x14162cee0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData, 0x88 bytes of saved modifier state, copied as a plain struct)
struct SavedDirectAtModifierData
{
    float afData[34];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416315c0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    DirectAtMapTraits_t;
typedef BSTScatterTableKernel<DirectAtMapTraits_t> DirectAtMapKernel_t;

// src: PC_PDB_2019 0x14162cee0
template bool DirectAtMapKernel_t::SetAt<DirectAtMapKernel_t::NoOpPreviousValueFunctor>(
    DirectAtMapKernel_t::Entry* apTable, unsigned int auiHashValue, const DirectAtMapKernel_t::Key& aKey, const DirectAtMapKernel_t::Value& aValue,
    DirectAtMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6

// @f4 0x14162d0e0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2d0e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2d0e0* m_next;     // 10

	ScatterEntry2d0e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry2d0e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6(ScatterEntry2d0e0* a_entry, ScatterEntry2d0e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2d0e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2d0e0* m_eolPtr;   // 10

	ScatterEntry2d0e0* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(ScatterEntry2d0e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2d0e0* Find(ScatterEntry2d0e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2d0e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x14162d0e0
bool ScatterTable2d0e0::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2d0e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2d0e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2d0e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry2d0e0* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2d0e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2d0e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2d0e0), entry, sizeof(ScatterEntry2d0e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7

// @f4 0x14162d250
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct BoneArray {
    void* data[4];
    void BSTArray_CopyTo_BShkbAnimationGraph(BoneArray& arDest) const;
};
struct ValueT {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimits;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BoneArray bonesA;
    BoneArray eyeBonesA;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        bPrevLookAtTarget = arOther.bPrevLookAtTarget;
        bTargetOutsideLimits = arOther.bTargetOutsideLimits;
        bUseCustomRefPose = arOther.bUseCustomRefPose;
        fRefPoseGain = arOther.fRefPoseGain;
        bSnapToTarget = arOther.bSnapToTarget;
        arOther.bonesA.BSTArray_CopyTo_BShkbAnimationGraph(bonesA);
        arOther.eyeBonesA.BSTArray_CopyTo_BShkbAnimationGraph(eyeBonesA);
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_BShkbAnimationGraph_5(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_8(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d250
bool HandleKernel::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_BShkbAnimationGraph_5(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_8(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_BShkbAnimationGraph_5(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_BShkbAnimationGraph_5(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8

// @f4 0x14162d3f0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    unsigned short ActiveTransitionInfoArrayIndex;
    unsigned short NumActiveTransitions;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        CurrentGeneratorName = arOther.CurrentGeneratorName;
        CurrentGeneratorIndex = arOther.CurrentGeneratorIndex;
        ActiveTransitionInfoArrayIndex = arOther.ActiveTransitionInfoArrayIndex;
        NumActiveTransitions = arOther.NumActiveTransitions;
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
};
void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7(HandleEntry* apEntry, HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_9(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d3f0
bool HandleKernel::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* __restrict pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7(pEntry, pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_9(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7(pFree, pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7(pEntry, pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9

// @f4 0x14162d570
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedPoseMatchingGenData: 20 bytes of saved generator state, copied as a plain struct)
struct SavedPoseMatchingGenData
{
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;
};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage> >, 8>
    PoseMatchingMapTraits_t;
typedef BSTScatterTableKernel<PoseMatchingMapTraits_t> PoseMatchingMapKernel_t;

// src: PC_PDB_2019 0x14162d570
template bool PoseMatchingMapKernel_t::SetAt<PoseMatchingMapKernel_t::NoOpPreviousValueFunctor>(
    PoseMatchingMapKernel_t::Entry* apTable, unsigned int auiHashValue, const PoseMatchingMapKernel_t::Key& aKey, const PoseMatchingMapKernel_t::Value& aValue,
    PoseMatchingMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10

// @f4 0x14162d710
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString ActiveStateName;
    unsigned __int64 ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short us[4];
    __forceinline ValueT& operator=(const ValueT& arOther) {
        ActiveStateName = arOther.ActiveStateName;
        ActiveSubgraphIdentifier = arOther.ActiveSubgraphIdentifier;
        iActiveStateID = arOther.iActiveStateID;
        us[0] = arOther.us[0];
        us[1] = arOther.us[1];
        us[2] = arOther.us[2];
        us[3] = arOther.us[3];
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_BShkbAnimationGraph_7(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_11(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d710
bool HandleKernel::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_BShkbAnimationGraph_7(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_11(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_BShkbAnimationGraph_7(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_BShkbAnimationGraph_7(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11

// @f4 0x14162d8b0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedSyncClipGenData, 0x98 bytes of saved generator state, copied as a plain struct)
struct SavedSyncClipGenData
{
    float afData[38];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x141631820
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >, 8>
    SyncClipMapTraits_t;
typedef BSTScatterTableKernel<SyncClipMapTraits_t> SyncClipMapKernel_t;

// src: PC_PDB_2019 0x14162d8b0
template bool SyncClipMapKernel_t::SetAt<SyncClipMapKernel_t::NoOpPreviousValueFunctor>(
    SyncClipMapKernel_t::Entry* apTable, unsigned int auiHashValue, const SyncClipMapKernel_t::Key& aKey, const SyncClipMapKernel_t::Value& aValue,
    SyncClipMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12

// @f4 0x14162dab0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransform: translation, rotation, scale as 12 floats)
struct SavedHavokQsTransform
{
    float afData[12];
};

// src: PC_PDB_2019 (BShkbUtils::SavedTweenerModifierData, 0x68 bytes)
struct SavedTweenerModifierData
{
    SavedHavokQsTransform CurrentTransform;   // 0x00
    SavedHavokQsTransform StartTransform;     // 0x30
    float fDuration;                          // 0x60
    float fTime;                              // 0x64
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416318e0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    TweenerMapTraits_t;
typedef BSTScatterTableKernel<TweenerMapTraits_t> TweenerMapKernel_t;

// src: PC_PDB_2019 0x14162dab0
template bool TweenerMapKernel_t::SetAt<TweenerMapKernel_t::NoOpPreviousValueFunctor>(
    TweenerMapKernel_t::Entry* apTable, unsigned int auiHashValue, const TweenerMapKernel_t::Key& aKey, const TweenerMapKernel_t::Value& aValue,
    TweenerMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13

// @f4 0x14162dcb0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14 {
struct KeyObj { void* pData; };
extern "C" void BSFixedString_ctor_BSFixedString(KeyObj* dst, const KeyObj* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11(ScatterEntry* dst, ScatterEntry* next, const KeyObj* key, const uint8_t* value);

struct ScatterEntry {
    KeyObj key;
    uint8_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const KeyObj& newKey, const uint8_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x14162dcb0
bool ScatterTable::BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14

// @f4 0x14162de20
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph {
struct Entry;
struct EntryValue;

struct ShortKeyTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph(const uint16_t& key, const EntryValue& value, bool* inserted);
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(Entry* storage, uint32_t hash, const uint16_t& key,
                       const EntryValue& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph();
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint16_t key, uint32_t seed);

void ShortKeyTable::BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph(const uint16_t& key, const EntryValue& value, bool* inserted)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph(entries, hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph

// @f4 0x14162deb0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2

// @f4 0x14162df40
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_3 {
struct FixedString
{
    const char* data;
};

struct MapEntry
{
    FixedString key;
    uint32_t value;
    MapEntry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(MapEntry* storage, uint32_t hash, const FixedString& key,
                       const uint32_t& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_3();
    void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_3(const FixedString& key, const uint32_t& value, bool* inserted);
};

void StringTable::BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_3(const FixedString& key, const uint32_t& value, bool* inserted)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashValue, key.data, 0);
    const uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(entries, hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_3();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_3

// @f4 0x14162dfd0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_4 {
// BSFixedString: a reference-counted string handle; the character data pointer is first.
struct BSFixedString
{
  const char *pData;
};

// The scatter-table base of BSAnimationGraphLoadScrapper's lookup table.
struct ScatterTableBase
{
  char pad_0000[0xd8];
  void *pTable;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int *crc, const char *data, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(ScatterTableBase *self, void *pTable, unsigned int hash,
                   const BSFixedString *key, const void *const *value, void *previousValue);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_4(ScatterTableBase *self);

bool BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_4(ScatterTableBase *self, const BSFixedString *aKey,
                   const void *const *aValue, void *arPreviousValue)
{
  unsigned int crcValue;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crcValue, aKey->pData, 0);
  const unsigned int hash = crcValue;
  bool result = BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  while (!result)
  {
    BSTScatterTableBase_Rehash_BShkbAnimationGraph_4(self);
    result = BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  }
  return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_4

// @f4 0x14162f160
namespace ns_hkArrayUtil_destruct_hkaSkeleton_LocalFrameOnBone {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkaSkeleton::LocalFrameOnBone>(hkaSkeleton::LocalFrameOnBone* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaSkeleton_LocalFrameOnBone

// @f4 0x14162f1e0
namespace ns_hkArrayUtil_destruct_hkaSkeleton_Partition {
// src: PC_PDB_2019 0x14162f1e0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	class Partition
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~Partition();
}

template void hkArrayUtil::destruct<hkaSkeleton::Partition>(hkaSkeleton::Partition* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaSkeleton_Partition

// @f4 0x14162f220
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle {
// hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle

// @f4 0x14162f2b0
namespace ns_hkArrayUtil_destruct_hkStringPtr {
void hkStringPtr_dtor(void** element);

// src: reasoned name, processes pointer slots from the last element to the first.
void ProcessPointerSlotsInReverse(void** elements, int32_t count)
{
    for (int32_t index = count - 1; index >= 0; --index) {
        hkStringPtr_dtor(&elements[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkStringPtr

// @f4 0x14162f2f0
namespace ns_hkArrayUtil_destruct_hkaBone {
// src: PC_PDB_2019 0x14162f2f0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaBone

// @f4 0x14162f3f0
namespace ns_hkAllocateChunk_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class Allocator {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext {
    char unk00[0x58];
    Allocator* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates count 24-byte items from this thread allocator (slot 1). Name unknown.
void* hkAllocateChunk_hkbEvent(unsigned int count)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->Slot01(count * 24);
}
}   // namespace ns_hkAllocateChunk_hkbEvent

// @f4 0x14162f420
namespace ns_hkAllocateStack_short {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_short(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_short

// @f4 0x14162f470
namespace ns_hkAllocateStack_CachedBodyInitData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[12]; };

Elem* hkAllocateStack_CachedBodyInitData(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_CachedBodyInitData

// @f4 0x14162f4c0
namespace ns_hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint16_t d[3]; };

Elem* hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo

// @f4 0x14162f510
namespace ns_hkDeallocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkDeallocate_hkVector4f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, p);
}
}   // namespace ns_hkDeallocate_hkVector4f

// @f4 0x14162f540
namespace ns_hkDeallocateChunk_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread data block, reached through the thread's slot.  src: reasoned name
struct ThreadBlock {
    char pad00[0x58];
    class Dispatcher* dispatcher;  // 0x58
};

// The interface the thread dispatcher implements.  src: reasoned name
class Dispatcher {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void Dispatch(void* owner, uint32_t offset);  // 0x10
};

// Hands the item to the thread's dispatcher at a 0x18-byte stride.
void hkDeallocateChunk_hkbEvent(void* owner, unsigned int index)
{
    ThreadBlock* block = (ThreadBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    block->dispatcher->Dispatch(owner, index * 0x18);
}
}   // namespace ns_hkDeallocateChunk_hkbEvent

// @f4 0x14162f580
namespace ns_hkDeallocateStack_short {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<short>(short* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(short)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_short

// @f4 0x14162f5f0
namespace ns_hkDeallocateStack_CachedBodyInitData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct LifoAllocator
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* p, int numBytes);

void hkDeallocateStack_CachedBodyInitData(void* p, int count)
{
    int numBytes = (count * 96 + 127) & ~127;
    LifoAllocator* allocator = static_cast<LifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(p) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != p)
    {
        allocator->cur = static_cast<char*>(p);
    }
    else
    {
        hkLifoAllocator_slowBlockFree(allocator, p, alignedSize);
    }
}
}   // namespace ns_hkDeallocateStack_CachedBodyInitData

// @f4 0x14162f660
namespace ns_hkDeallocateStack_hkbGeneratorOutputUtils_TrackInfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != (char*)m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

namespace hkbGeneratorOutputUtils
{
struct TrackInfo
{
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
}

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x14162f660
template<>
void hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>(hkbGeneratorOutputUtils::TrackInfo* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkbGeneratorOutputUtils::TrackInfo) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(ptr, rounded);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutputUtils_TrackInfo

// @f4 0x14162f790
namespace ns_AutoRegisterFactory_ctor_BShkbAnimationGraph {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_550;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_BSAnimationGraphManager();
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_BShkbAnimationGraph(RegisterObject *self, void *creator)
{
    self->vtable = &AutoRegisterFactory_vftable_550;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper(&BSTSingletonImplicit_QInstance_BSAnimationGraphManager()->unk008, creator, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_BShkbAnimationGraph

// @f4 0x14162f7e0
namespace ns_BSScrapArray_BShkbUtils_SavedActiveTransitionInfo_ctor {
// Stand-in for the member at 0x18; its constructor is BSTArrayBase_ctor (one of the BSTArray constructors listed in BSTArray.h).
class Member_BSTArrayBase_ctor
{
public:
    Member_BSTArrayBase_ctor();

    void* data[3];
};

class Container
{
public:
    Container(uint32_t first, uint32_t second);

    void* pointer00;               // 0x00
    uint64_t value08;              // 0x08
    uint32_t value10;              // 0x10
    Member_BSTArrayBase_ctor member;   // 0x18
};

void BSTArray_InitialSetup_BShkbAnimationGraph(Container* container, uint32_t first, uint32_t second);

// Clears the header fields, constructs the member, then initialises through BSTArray_InitialSetup_BShkbAnimationGraph.
Container::Container(uint32_t first, uint32_t second) : pointer00(0), value08(0), value10(0)
{
    BSTArray_InitialSetup_BShkbAnimationGraph(this, first, second);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedActiveTransitionInfo_ctor

// @f4 0x14162f830
namespace ns_BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_BShkbAnimationGraph_2(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_BShkbAnimationGraph_2(this, a, b);
    }
};
Obj* BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_BShkbAnimationGraph_2(self, a, b);
    return self;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor

// @f4 0x14162f880
namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BShkbUtils::SavedLayerData>: a BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>.
class BShkbUtils_SavedLayerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapArray* BShkbUtils_SavedLayerDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_ctor

// @f4 0x14162f8f0
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData {
void BSTArray_ctor_BShkbAnimationGraph_6(void* apThis);

void* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData(void* apThis)
{
	BSTArray_ctor_BShkbAnimationGraph_6(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData

// @f4 0x14162f910
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_void {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_void(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_void

// @f4 0x14162f940
namespace ns_BSTArray_ctor_BShkbAnimationGraph {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BShkbAnimationGraph: construct the array allocator and base, then return it.
void* BSTArray_ctor_BShkbAnimationGraph(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph

// @f4 0x14162f960
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14162f980
namespace ns_BSTArray_ctor_BShkbAnimationGraph_2 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BShkbAnimationGraph_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_BShkbAnimationGraph_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_2

// @f4 0x14162f9a0
namespace ns_BSTArray_ctor_BShkbAnimationGraph_3 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BShkbAnimationGraph_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_BShkbAnimationGraph_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_3

// @f4 0x14162f9c0
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14162f9e0
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa00
namespace ns_BSTArray_ctor_BShkbAnimationGraph_4 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BShkbAnimationGraph_4(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_4

// @f4 0x14162fa30
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa50
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa70
namespace ns_BSTArray_ctor_BShkbAnimationGraph_5 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BShkbAnimationGraph_5(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_5

// @f4 0x14162faa0
namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_BShkbAnimationGraph(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_BShkbAnimationGraph(this, a, b);
    }
};
Obj* BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_BShkbAnimationGraph(self, a, b);
    return self;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor

// @f4 0x14162faf0
namespace ns_BSTArray_ctor_u_int_u_int_BShkbAnimationGraph {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_BShkbAnimationGraph_2(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_BShkbAnimationGraph_2(this, a, b);
    }
};
Obj* BSTArray_ctor_u_int_u_int_BShkbAnimationGraph(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_BShkbAnimationGraph_2(self, a, b);
    return self;
}
}   // namespace ns_BSTArray_ctor_u_int_u_int_BShkbAnimationGraph

// @f4 0x14162fb40
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
class BShkbUtils_SavedLayerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapBSTArray* BShkbUtils_SavedLayerDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_ctor

// @f4 0x14162fca0
namespace ns_BSTArray_ctor_BShkbAnimationGraph_7 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_BShkbAnimationGraph_7(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_7

// @f4 0x14162fcd0
namespace ns_BSTArray_ctor_BShkbAnimationGraph_8 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BShkbAnimationGraph_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_BShkbAnimationGraph_8(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_8

// @f4 0x14162fcf0
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x14162fd20
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor

// @f4 0x14162fdf0
namespace ns_BSTDefaultScrapScatterTable_short_short_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph(void* apThis);

void* BSTDefaultScrapScatterTable_short_short_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_short_short_ctor

// @f4 0x14162fe10
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_short_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_2(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_short_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_2(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_short_ctor

// @f4 0x14162fe30
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_float_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_3(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_float_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_3(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_float_ctor

// @f4 0x14162fe50
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_4(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_4(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph

// @f4 0x14162fe70
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_2 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_5(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_2(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_5(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_2

// @f4 0x14162fe90
namespace ns_BSTDefaultScrapScatterTable_ctor_void_BShkbAnimationGraph {
extern const char BSTScatterTableKernel_deadbeef_332[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_void_BShkbAnimationGraph(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_332;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_void_BShkbAnimationGraph

// @f4 0x14162fef0
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_3 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_7(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_3(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_7(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_3

// @f4 0x14162ff10
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_4 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_8(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_4(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_8(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_4

// @f4 0x14162ff30
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_5 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_9(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_5(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_9(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_5

// @f4 0x14162ff50
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_6 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_10(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_6(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_10(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_6

// @f4 0x14162ff70
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_7 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_11(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_7(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_11(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_7

// @f4 0x14162ff90
namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_8 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_12(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_8(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_12(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BShkbAnimationGraph_8

// @f4 0x14162ffb0
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_u_int {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_13(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_u_int(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbAnimationGraph_13(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_u_int

// @f4 0x14162ffd0
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_void {
extern const char BSTScatterTableKernel_deadbeef_326[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_void(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_326;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_void

// @f4 0x141630030
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};
struct ArraySize
{
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

struct GuardedArrayStorage
{
    ArrayStorage storage;
    ArraySize size;

    __forceinline GuardedArrayStorage()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union ArrayLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } parts;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    ArrayLock()
    {
        parts.owner = 0;
        parts.depth = 0;
        (void)Read();
    }
};

struct GuardedArrays
{
    ArrayLock lock;
    GuardedArrayStorage pending;
    GuardedArrayStorage active;
    GuardedArrayStorage completed;
    bool updating;

    __forceinline GuardedArrays() : updating(false) {}
    GuardedArrays* BSTEventSource_BSActiveGraphIfInactiveEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_BSActiveGraphIfInactiveEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_ctor

// @f4 0x1416300a0
namespace ns_BSTEventSource_BSAnimationGraphEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416300A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416300A0();
};

// Starts unlocked with empty lists.
LockedLists1416300A0::LockedLists1416300A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_ctor

// @f4 0x141630110
namespace ns_BSTEventSource_BSMovementDataChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_ctor

// @f4 0x141630180
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_ctor

// @f4 0x1416301f0
namespace ns_BSTEventSource_BSTransformDeltaEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416301F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416301F0();
};

// Starts unlocked with empty lists.
LockedLists1416301F0::LockedLists1416301F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_ctor

// @f4 0x141630260
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph {
void BSTScatterTableBase_ctor_BShkbAnimationGraph(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph

// @f4 0x141630280
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_2 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_2(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_2

// @f4 0x1416302a0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_3 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_3(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_3(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_3

// @f4 0x1416302c0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_4 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_4(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_4(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_4(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_4

// @f4 0x1416302e0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_5 {
// BSTHashMapBase_ctor_BShkbAnimationGraph_5: sets up the member at +0x08 and returns the owner.

struct OwnedMember
{
    void BSTScatterTableBase_ctor_BShkbAnimationGraph_5();
};

struct MemberOwner
{
    MemberOwner* BSTHashMapBase_ctor_BShkbAnimationGraph_5();

    void* unk00;
    OwnedMember member;
};

MemberOwner* MemberOwner::BSTHashMapBase_ctor_BShkbAnimationGraph_5()
{
    member.BSTScatterTableBase_ctor_BShkbAnimationGraph_5();
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_5

// @f4 0x141630300
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_6 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_332;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BShkbAnimationGraph_6(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_332;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_6

// @f4 0x141630360
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_7 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_7(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_7(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_7(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_7

// @f4 0x141630380
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_8 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_8(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_8(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_8(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_8

// @f4 0x1416303a0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_9 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_9(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_9(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_9(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_9

// @f4 0x1416303c0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_10 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_10(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_10(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_10

// @f4 0x1416303e0
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_11 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_11(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_11(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_11(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_11

// @f4 0x141630400
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_12 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_12(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_12(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_12(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_12

// @f4 0x141630420
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_13 {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_13(void*);

void* BSTHashMapBase_ctor_BShkbAnimationGraph_13(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_13(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_13

// @f4 0x141630440
namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_14 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_326;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BShkbAnimationGraph_14(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_326;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbAnimationGraph_14

// @f4 0x1416304a0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph

// @f4 0x1416304e0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_2 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_2

// @f4 0x141630520
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_3 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_3

// @f4 0x141630560
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_4 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_4(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_4

// @f4 0x1416305a0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_5 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_5(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_5

// @f4 0x1416305e0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_6 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_6(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_6

// @f4 0x141630620
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_7 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_7(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_7

// @f4 0x141630660
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_8 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_8(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_8

// @f4 0x1416306a0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_9 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_9(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_9

// @f4 0x1416306e0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_10 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_10(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_10

// @f4 0x141630720
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_11 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_11(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_11

// @f4 0x141630760
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_12 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_12(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_12

// @f4 0x1416307a0
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416307e0
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_13 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_13(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_13

// @f4 0x141630820
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_14 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_14(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_14

// @f4 0x141630860
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_15 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph_15(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph_15

// @f4 0x1416308a0
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_322;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[1];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_322),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph

// @f4 0x141630990
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_2 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_333;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_333),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_2

// @f4 0x141630a80
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_3 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_325;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_325),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_3

// @f4 0x141630b70
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_4 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_324;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_324),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_4

// @f4 0x141630c60
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_5 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_329;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[18];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x98)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_329),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_5

// @f4 0x141630d60
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_6 {
extern const char BSTScatterTableKernel_deadbeef_332[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BShkbAnimationGraph_6(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_332;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_6

// @f4 0x141630dc0
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_7 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_327;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[11];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x60)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_327),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_7

// @f4 0x141630eb0
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_8 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_334;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_334),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_8

// @f4 0x141630fa0
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_9 {
// Scatter table of saved pose-matching records in the animation graph.
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,...> >::BSTScatterTableBase  // src: PDB 1.10.155

struct ScrapHeap;  // src: PDB 1.10.155

// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* storage[4];       // key/value storage, 0x20 bytes
    ScatterEntry* pNext;    // 0x20
};

// Layout: gap@0, uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10,
// pThreadScrapHeap@18, pTable@20  // src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    ScatterEntry* pTable;
};

extern unsigned char BSTScatterTableKernel_deadbeef_331[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* pManager, unsigned int* pInitState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(unsigned char* pManager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* pHeap, unsigned __int64 uiBytes, unsigned int uiAlignment);

ScatterTable* BSTScatterTableBase_ctor_BShkbAnimationGraph_9(ScatterTable* pTableBase, unsigned int auiSize)
{
    unsigned int uiBucketCount;
    ScatterTable* thisPtr = pTableBase;
    if (auiSize)
    {
        uiBucketCount = 1;
        for (int i = 31; uiBucketCount < auiSize; uiBucketCount *= 2)
        {
            if (i-- == 0)
                break;
        }
    }
    else
        uiBucketCount = 0;

    thisPtr->uiSize = uiBucketCount;
    thisPtr->uiFree = uiBucketCount;
    thisPtr->pTerminator = (ScatterEntry*)BSTScatterTableKernel_deadbeef_331;
    thisPtr->uiLastFree = uiBucketCount;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* pHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    thisPtr->pThreadScrapHeap = pHeap;

    ScatterEntry* pTable;
    if (auiSize != 0)
        pTable = (ScatterEntry*)ScrapHeap_Allocate_u_int64_u_int64(pHeap, (unsigned __int64)thisPtr->uiSize * 40, 0x10u);
    else
        pTable = nullptr;
    thisPtr->pTable = pTable;

    if (auiSize != 0 && pTable != nullptr)
    {
        unsigned int uiCount = thisPtr->uiSize;
        if (uiCount != 0)
        {
            ScatterEntry** ppNext = &pTable->pNext;
            do
            {
                *ppNext = nullptr;

                uiCount -= 1;
                ppNext += 5;
            } while (uiCount);
        }
    }
    return thisPtr;
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_9

// @f4 0x141631090
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_10 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_323;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[5];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x30)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_323),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_10

// @f4 0x141631180
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_11 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_330;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[20];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0xa8)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_330),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_11

// @f4 0x141631280
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_12 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_328;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[14];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x78)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_328),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_12

// @f4 0x141631370
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_13 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern char BSTScatterTableKernel_deadbeef_326;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct Entry
{
    char pad00[0x10];
    void* next;
};

struct Table
{
    uint32_t pad0;
    uint32_t count;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    void* heap;
    Entry* entries;
};

Table* BSTScatterTableBase_ctor_BShkbAnimationGraph_13(Table* self, uint32_t n)
{
    uint32_t size;
    if (n != 0)
    {
        size = 1;
        int i = 31;
        while (size < n)
        {
            if (i-- == 0)
                break;
            size += size;
        }
    }
    else
        size = 0;
    self->count = size;
    self->freeCount = size;
    self->sentinel = &BSTScatterTableKernel_deadbeef_326;
    self->freeIndex = size;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->heap = heap;
    Entry* e = n != 0 ? (Entry*)ScrapHeap_Allocate_u_int64_u_int64(heap, (size_t)self->count * 24, 0x10) : 0;
    self->entries = e;
    if (n != 0 && e && self->count != 0)
    {
        for (uint32_t k = self->count; k != 0; --k, ++e)
            e->next = 0;
    }
    return self;
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_13

// @f4 0x141631460
namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_14 {
extern const char BSTScatterTableKernel_deadbeef_326[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BShkbAnimationGraph_14(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_326;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbAnimationGraph_14

// @f4 0x1416314f0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor {
uint64_t BSFixedString_ctor_BSFixedString();

uint64_t BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSFixedString_ctor_BSFixedString();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg3);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor

// @f4 0x141631520
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_ctor {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_ctor

// @f4 0x141631550
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSAnimationGraphLoadScrapper {
// Constructor of a name/value pair: builds the name from the given string and copies the value.

struct PairName
{
	void BSFixedString_ctor_BSFixedString(const char* a_string);

	const char* data;  // 00
};

struct NamedValue
{
	NamedValue(const char* a_name, const uint64_t& a_value);

	PairName name;  // 00
	uint64_t value;          // 08
};

// src: reasoned name (constructor of the name/value pair)
NamedValue::NamedValue(const char* a_name, const uint64_t& a_value)
{
	name.BSFixedString_ctor_BSFixedString(a_name);
	value = a_value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSAnimationGraphLoadScrapper

// @f4 0x141631580
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {

struct ClipGeneratorSaveData
{
    BSFixedString sAnimationFileName;
    float fClipLocalTime;
};
}

template <typename TKey, typename TValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
    TKey Key;
    TValue Value;
};

// src: PC_PDB_2019 0x141631580
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x1416315c0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
struct BSFixedString_1416315c0
{
    const char* data;
};

struct Data
{
    char bytes[0x88];
};

struct Entry
{
    BSFixedString_1416315c0 name;
    Data data;
};

// BSFixedString copy constructor
void BSFixedString_ctor_BSFixedString(BSFixedString_1416315c0* self, const BSFixedString_1416315c0* other) throw();

Entry* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(Entry* self, const BSFixedString_1416315c0* n, const Data* d) throw()
{
    BSFixedString_ctor_BSFixedString(&self->name, n);
    memcpy(&self->data, d, sizeof(self->data));
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141631680
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData

// @f4 0x1416316b0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData {
// BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData: initialises an entry from a name and a settings block: sets the name, copies
// the flag bytes and value, then copies the two sub-blocks.

struct EntryName
{
    void* data;
};

void BSFixedString_ctor_BSFixedString(EntryName* a_name, const char* a_text);

struct SettingsSubBlock
{
    void BSTArray_ctor_BShkbAnimationGraph_6(const SettingsSubBlock* a_source);

    unsigned char data[0x20];
};

struct EntrySettings
{
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad03;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad09[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

struct NamedSettingsEntry
{
    NamedSettingsEntry* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData(const char* a_name, const EntrySettings* a_settings);

    EntryName name;
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad0b;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad11[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

NamedSettingsEntry* NamedSettingsEntry::BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData(const char* a_name, const EntrySettings* a_settings)
{
    BSFixedString_ctor_BSFixedString(&name, a_name);
    flagA = a_settings->flagA;
    flagB = a_settings->flagB;
    flagC = a_settings->flagC;
    value = a_settings->value;
    flagD = a_settings->flagD;
    first.BSTArray_ctor_BShkbAnimationGraph_6(&a_settings->first);
    second.BSTArray_ctor_BShkbAnimationGraph_6(&a_settings->second);
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x141631710
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData {
class BSStringPool
{
public:
    class Entry;
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const& rOther);

    BSStringPool::Entry* pData;                             // +0x00
};

namespace BShkbUtils
{
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;                     // +0x00
    short CurrentGeneratorIndex;                            // +0x08
    unsigned short ActiveTransitionInfoArrayIndex;          // +0x0A
    unsigned short NumActiveTransitions;                    // +0x0C
};
}

template <class TKey, class TValue>
class BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableDefaultKVStorage(TKey const& rKey, TValue const& rValue);

    TKey Key;                                               // +0x00
    TValue Value;                                           // +0x08
};

// src: PC_PDB_2019 0x141631710
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::
BSTScatterTableDefaultKVStorage(BSFixedString const& rKey, BShkbUtils::SavedManualSelectorGeneratorData const& rValue)
    : Key(rKey)
    , Value(rValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141631770
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(Struct* self, const BSFixedString* name, const uint32_t* src)
{
    BSFixedString_ctor_BSFixedString(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x1416317b0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedStateMachineData {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTScatterTableDefaultKVStorage {
    A Key;
    B Value;
    BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue);
};

// src: PC_PDB_2019 0x1416317b0
template <class A, class B>
BSTScatterTableDefaultKVStorage<A, B>::BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue) : Key(arKey), Value(arValue) {}

template BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141631820
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);

private:
    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    struct SavedHavokQsTransformData
    {
        // Inferred component names for the saved translation, quaternion and scale.
        float translation[4];
        float rotation[4];
        float scale[4];
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue);

    K Key;
    V Value;
};

// src: PC_PDB_2019 0x141631820
template <>
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedSyncClipGenData>::
BSTScatterTableDefaultKVStorage(const BSFixedString& aKey,
    const BShkbUtils::SavedSyncClipGenData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData

// @f4 0x1416318e0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData {
struct Source {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_BSFixedString(void*);
    Object* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(void*, Source*);
};
Object* Object::BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(void* base, Source* source) {
    BSFixedString_ctor_BSFixedString(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x1416319a0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor {
extern "C" {
    void BSFixedString_ctor_BSFixedString(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_BSFixedString(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor

// @f4 0x1416319f0
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_BShkbAnimationGraph(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_BSFixedString(arg1, arg3);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg4);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph

// @f4 0x141631a30
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_2 {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_2

// @f4 0x141631a70
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_3 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BShkbAnimationGraph_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BShkbAnimationGraph_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_3

// @f4 0x141631ab0
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_4 {
// src: PC_PDB_2019 0x141631ab0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct ClipGeneratorSaveData
	{
		BSFixedString sAnimationFileName;
		float         fClipLocalTime;
	};
}

// The non-template storage the scatter-table entry takes as its storage policy.
struct BSTScatterTableDefaultKVStorage
{
	BSFixedString                key;
	BShkbUtils::ClipGeneratorSaveData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage> ClipGeneratorEntry;

template BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::ClipGeneratorSaveData&);
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_4

// @f4 0x141631b10
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_5 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

void BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_BShkbAnimationGraph_3(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(apThis, auiArg2, auiArg3);
	apThis->u90 = auiArg1;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_5

// @f4 0x141631b50
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_6 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BShkbAnimationGraph_4(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BShkbAnimationGraph_4(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_6

// @f4 0x141631b90
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_7 {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
uint64_t BSTArray_ctor_BShkbAnimationGraph_6(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_BShkbAnimationGraph_5(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_BSFixedString(arg1, arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg4 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg4 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg4 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor_BShkbAnimationGraph_6(arg1 + 0x18, arg4 + 0x10);
    BSTArray_ctor_BShkbAnimationGraph_6(arg1 + 0x38, arg4 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = arg2;
    return arg1;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_7

// @f4 0x141631c10
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_8 {
// src: PC_PDB_2019 0x141631c10
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments; the members are built by the mem-initializer list, which
// is what makes the two BSFixedString copy-constructor calls appear.

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;

		short          CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedManualSelectorGeneratorData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedManualSelectorGeneratorData&);
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_8

// @f4 0x141631c80
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_9 {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_BShkbAnimationGraph_6(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_BSFixedString(arg1, arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg4 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    return arg1;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_9

// @f4 0x141631ce0
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_10 {
// src: PC_PDB_2019 0x141631ce0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SubgraphIdentifier
	{
		unsigned int uiStateGraphID;
		unsigned int uiStateID;
	};

	struct SavedStateMachineData
	{
		BSFixedString      ActiveStateName;
		SubgraphIdentifier ActiveSubgraphIdentifier;

		int iActiveStateID;

		unsigned short usActiveTransitionInfoArrayIndex;
		unsigned short usNumActiveTransitions;
		unsigned short usIntervalTransitionInfoArrayIndex;
		unsigned short usNumIntervalTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedStateMachineData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_10

// @f4 0x141631d60
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_11 {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
};

void BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_BShkbAnimationGraph_8(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(apThis, auiArg2, auiArg3);
	apThis->ua0 = auiArg1;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_11

// @f4 0x141631da0
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_12 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_BShkbAnimationGraph_9(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(apThis, auiArg2, auiArg3);
	apThis->u70 = auiArg1;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_12

// @f4 0x141631dd0
namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_13 {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_BSFixedString(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor_BShkbAnimationGraph_10(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    BSFixedString_ctor_BSFixedString(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbAnimationGraph_13

// @f4 0x141632210
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph

// @f4 0x141632250
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_2(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_2

// @f4 0x141632290
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_3(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_3

// @f4 0x1416322d0
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_4(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_4

// @f4 0x141632310
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_5(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_5

// @f4 0x141632350
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_6(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_6

// @f4 0x141632390
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_7(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_7

// @f4 0x1416323d0
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_8 {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_GetThreadScrapHeap();
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct HeapHandle
{
	HeapHandle();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle::HeapHandle()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	heap = MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_8

// @f4 0x141632410
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_8(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_9

// @f4 0x141632450
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_10 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_9(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_10

// @f4 0x141632490
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_11 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_10(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_11

// @f4 0x1416324d0
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_12 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_11(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_12

// @f4 0x141632510
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_13 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_12(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbAnimationGraph_13

// @f4 0x141632550
namespace ns_BSTScrapHashMap_short_short_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph(void*);

void* BSTScrapHashMap_short_short_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_short_short_ctor

// @f4 0x141632570
namespace ns_BSTScrapHashMap_BSFixedString_short_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_2(void*);

void* BSTScrapHashMap_BSFixedString_short_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_short_ctor

// @f4 0x141632590
namespace ns_BSTScrapHashMap_BSFixedString_float_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_3(void*);

void* BSTScrapHashMap_BSFixedString_float_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_3(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_float_ctor

// @f4 0x1416325b0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_4(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_4(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor

// @f4 0x1416325d0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_5(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_5(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor

// @f4 0x1416325f0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_332;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_332;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor

// @f4 0x141632650
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_7(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_7(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor

// @f4 0x141632670
namespace ns_BSTScrapHashMap_ctor_BShkbAnimationGraph {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_8(void*);

void* BSTScrapHashMap_ctor_BShkbAnimationGraph(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_8(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_BShkbAnimationGraph

// @f4 0x141632690
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_9(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_9(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor

// @f4 0x1416326b0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_10(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_10(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor

// @f4 0x1416326d0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedSyncClipGenData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_11(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedSyncClipGenData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_11(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedSyncClipGenData_ctor

// @f4 0x1416326f0
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_12(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_12(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor

// @f4 0x141632710
namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_u_int {
void BSTScatterTableBase_ctor_BShkbAnimationGraph_13(void*);

void* BSTScrapHashMap_BSFixedString_bool_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_13(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_u_int

// @f4 0x141632730
namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_void {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_326;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_bool_ctor_void(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_326;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_void

// @f4 0x141632790
namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor

// @f4 0x1416327c0
namespace ns_BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor

// @f4 0x1416327f0
namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor

// @f4 0x141632ad0
namespace ns_hkLocalArray_short_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<short>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<short>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_short_ctor

// @f4 0x141632b60
namespace ns_hkLocalBuffer_CachedBodyInitData_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Alloc632b60
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest allocation served from the current slab
	int    unk14;    // 14
	void*  m_top;    // 18: next free address in the current slab
	void*  m_floor;  // 20: end of the current slab
	void*  unk28;    // 28
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(Alloc632b60* a_allocator, int a_size);

struct Buffer632b60
{
	void* m_storage;  // 00
	int   m_capacity; // 08
};

// Reserves capacity 24-byte entries from the thread's lifo allocator.
Buffer632b60* hkLocalBuffer_CachedBodyInitData_ctor(Buffer632b60* a_this, int capacity, char const* what)
{
	Alloc632b60* alloc = static_cast<Alloc632b60*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int size = ((capacity * 3) << 5) + 0x7f;
	size &= ~0x7f;
	void* storage = alloc->m_top;
	void* new_top = static_cast<char*>(storage) + size;
	if (size > alloc->m_limit || new_top > alloc->m_floor) {
		storage = hkLifoAllocator_allocateFromNewSlab(alloc, size);
	} else {
		alloc->m_top = new_top;
	}
	a_this->m_storage = storage;
	a_this->m_capacity = capacity;
	return a_this;
}
}   // namespace ns_hkLocalBuffer_CachedBodyInitData_ctor

// @f4 0x141632bd0
namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
class hkbGeneratorOutputUtils {
public:
    // class key unknown (no RTTI)
    struct TrackInfo {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkbGeneratorOutputUtils::TrackInfo>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_ctor

// @f4 0x141632c80
namespace ns_hkQueue_hkbEvent_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* hkQueue_hkbEvent_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace ns_hkQueue_hkbEvent_ctor

// @f4 0x141632ca0
namespace ns_hkRefPtr_hkaSkeleton_ctor_hkRefPtr_hkaSkeleton {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632ca0 {
    hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632ca0::hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_ctor_hkRefPtr_hkaSkeleton

// @f4 0x141632ce0
namespace ns_hkRefPtr_hkaSkeleton_ctor_hkaSkeleton {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632ce0 {
    hkRefPtr_141632ce0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632ce0::hkRefPtr_141632ce0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_ctor_hkaSkeleton

// @f4 0x141632d30
namespace ns_hkRefPtr_hkbBehaviorGraph_ctor {
struct Pointer {
    void* ptr;
};

Pointer* hkRefPtr_hkbBehaviorGraph_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_ctor

// @f4 0x141632d40
namespace ns_hkRefPtr_hkbEventPayload_ctor_hkRefPtr_hkbEventPayload {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632d40 {
    hkRefPtr_141632d40(const hkRefPtr_141632d40& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632d40::hkRefPtr_141632d40(const hkRefPtr_141632d40& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_ctor_hkRefPtr_hkbEventPayload

// @f4 0x141632d80
namespace ns_hkRefPtr_hkbEventPayload_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* hkRefPtr_hkbEventPayload_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_ctor_void

// @f4 0x141632d90
namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_hkRefPtr_hkbFootIkDriverInfo {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632d90 {
    hkRefPtr_141632d90(const hkRefPtr_141632d90& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632d90::hkRefPtr_141632d90(const hkRefPtr_141632d90& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_hkRefPtr_hkbFootIkDriverInfo

// @f4 0x141632dd0
namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_hkbFootIkDriverInfo {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632dd0 {
    hkRefPtr_141632dd0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632dd0::hkRefPtr_141632dd0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_hkbFootIkDriverInfo

// @f4 0x141632e20
namespace ns_hkStringMap_int_hkContainerHeapAllocator_ctor {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with a value-initialized tag argument, returning the object. Name unknown.
void* hkStringMap_int_hkContainerHeapAllocator_ctor(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_int_hkContainerHeapAllocator_ctor

// @f4 0x141634040
namespace ns_BShkbUtils_SavedStateMachineData_ctor_void {
struct NameField {
    const char* data;
};

struct NodeField {
    uint64_t unk00;
};

void BSFixedString_ctor_void(NameField* name);
void SubgraphIdentifier_ctor_void(NodeField* node);

struct NamedNodeRef {
    NameField name;
    NodeField node;
    int32_t index;
    uint32_t count;
    uint32_t flags;
};

// Initialises the reference: empty name, empty node, index -1 and cleared counters.
NamedNodeRef* BShkbUtils_SavedStateMachineData_ctor_void(NamedNodeRef* ref) {
    BSFixedString_ctor_void(&ref->name);
    SubgraphIdentifier_ctor_void(&ref->node);
    ref->index = -1;
    ref->count = 0;
    ref->flags = 0;
    return ref;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_void

// @f4 0x141634150
namespace ns_hkaBone_ctor_hkaBone {
extern "C" void hkStringPtr_ctor_void(void* self);
extern "C" void hkStringPtr_operator_assign_hkStringPtr(void* dst, void* src);

struct Cls {
    uint64_t unk00;
    uint8_t unk08;
};

extern "C" Cls* hkaBone_ctor_hkaBone(Cls* self, Cls* other)
{
    hkStringPtr_ctor_void(self);
    if (self != other) {
        hkStringPtr_operator_assign_hkStringPtr(self, other);
        self->unk08 = other->unk08;
    }
    return self;
}
}   // namespace ns_hkaBone_ctor_hkaBone

// @f4 0x141634a80
namespace ns_hkbStringEventPayload_ctor_void {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* hkbStringEventPayload_vftable[];
void hkStringPtr_ctor_void(void* apThis);

Object* hkbStringEventPayload_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hkbStringEventPayload_vftable;
	hkStringPtr_ctor_void(&apThis->k10);
	return apThis;
}
}   // namespace ns_hkbStringEventPayload_ctor_void

// @f4 0x141634ab0
namespace ns_hkbSymbolLinker_ctor_void {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

struct Object {
    void* data;          // 00
    unsigned int size;   // 08
    unsigned int flags;  // 0c
    char member[8];      // 10
};

// src: reasoned; empties the object (flags 0x80000000) and initializes its +0x10 member; returns the object. Name unknown.
Object* hkbSymbolLinker_ctor_void(Object* object)
{
    object->flags = 0x80000000;
    object->data = 0;
    object->size = 0;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object->member, Tag());
    return object;
}
}   // namespace ns_hkbSymbolLinker_ctor_void

// @f4 0x141634b10
namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_BShkbUtils_SavedLayerData_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedString_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_dtor

// @f4 0x141634b70
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor

// @f4 0x141634ba0
namespace ns_BSTArray_dtor_BShkbAnimationGraph {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BShkbAnimationGraph();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_dtor_BShkbAnimationGraph()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph

// @f4 0x141634be0
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141634c20
namespace ns_BSTArray_dtor_BShkbAnimationGraph_2 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BShkbAnimationGraph_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMovementDataChangedEventPtrArray::BSTArray_dtor_BShkbAnimationGraph_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_2

// @f4 0x141634c60
namespace ns_BSTArray_dtor_BShkbAnimationGraph_3 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BShkbAnimationGraph_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::BSTArray_dtor_BShkbAnimationGraph_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_3

// @f4 0x141634ca0
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTransformDeltaEventPtrArray::BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141634ce0
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor {
struct BShkNonTransformController;  // BShkNonTransformController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkNonTransformControllerPtrArray::BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor

// @f4 0x141634d20
namespace ns_BSTArray_dtor_BShkbAnimationGraph_4 {
struct Tail20
{
	unsigned int m_value;
};

void BSTArrayBase_dtor(Tail20* a_tail);

// A buffer whose data is stored inline when the high bit of its header is set, otherwise behind a pointer.
struct InlineBuffer
{
	unsigned int m_header;
	unsigned int m_pad04;
	void* m_data;
	unsigned long long m_word10;
	unsigned long long m_word18;
	Tail20 m_tail;

	void* GetData()
	{
		return (m_header & 0x80000000) ? (void*)&m_data : m_data;
	}

	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTArray_dtor_BShkbAnimationGraph_4();
};

void InlineBuffer::BSTArray_dtor_BShkbAnimationGraph_4()
{
	if (GetData())
	{
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		m_tail.m_value = 0;
	}
	BSTArrayBase_dtor(&m_tail);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_4

// @f4 0x141634d60
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor {
struct BSBoneLODSetting;  // BSBoneLODSetting
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBoneLODSettingArray::BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor

// @f4 0x141634da0
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkbAnimationGraph_DeferredMoveArray::BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor

// @f4 0x141634de0
namespace ns_BSTArray_dtor_BShkbAnimationGraph_5 {
// src: PC_PDB_2019 0x141634de0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::~BSTArray()
// (BSAnimation/BShkbAnimationGraph.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class BShkbAnimationGraph
{
public:
    // src: PC_PDB_2019 (BShkbAnimationGraph::PushedSpeedContourInfo, 24 bytes)
    struct PushedSpeedContourInfo
    {
        void* pContour;               // 00
        BSFixedString kName;          // 08
        float fSpeed;                 // 10
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >;
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_5

// @f4 0x141634f60
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedString_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor

// @f4 0x141634fc0
namespace ns_BSTArray_dtor_BShkbAnimationGraph_7 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BShkbAnimationGraph_7();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BShkbAnimationGraph_7()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_7

// @f4 0x141634ff0
namespace ns_BSTArray_dtor_BShkbAnimationGraph_8 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem {
    virtual ~RefCountedItem();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BShkbAnimationGraph_8(RefCountedItemArray* array)
{
    RefCountedItem** items = static_cast<RefCountedItem**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_8

// @f4 0x141635070
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor {
// src: reasoned layout: a member at +0x10 torn down after BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear
struct Object {
    void* unk00;    // 00
    void* unk08;    // 08
    char member[8]; // 10
};

void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(void* member);

// src: reasoned; BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(object, true), then BSTArrayBase_dtor on the +0x10 member (a destructor-like teardown). Name unknown.
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor(Object* object)
{
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(object, true);
    BSTArrayBase_dtor(object->member);
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x141635090
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; uint64_t unk08; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor

// @f4 0x1416351a0
namespace ns_BSTBTreePolicy_dtor_BShkbAnimationGraph {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BShkbAnimationGraph(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BShkbAnimationGraph();
};

void Tree::BSTBTreePolicy_dtor_BShkbAnimationGraph() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BShkbAnimationGraph(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BShkbAnimationGraph(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BShkbAnimationGraph

// @f4 0x141635330
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        return BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayCollection
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array scratch;

    void BSTEventSource_BSActiveGraphIfInactiveEvent_dtor();
};

void ArrayCollection::BSTEventSource_BSActiveGraphIfInactiveEvent_dtor()
{
    scratch.Destroy();
    secondary.Destroy();
    return primary.Destroy();
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_dtor

// @f4 0x1416353d0
namespace ns_BSTEventSource_BSAnimationGraphEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSAnimationGraphEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_dtor

// @f4 0x141635470
namespace ns_BSTEventSource_BSMovementDataChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSMovementDataChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_dtor

// @f4 0x141635510
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSSubGraphActivationUpdate_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_dtor

// @f4 0x1416355b0
namespace ns_BSTEventSource_BSTransformDeltaEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTransformDeltaEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_dtor

// @f4 0x141635740
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141635860
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t val; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph

// @f4 0x141635980
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_2 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad1[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_2

// @f4 0x141635ab0
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_3 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t unk00[18];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_3

// @f4 0x141635bd0
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_4 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Item {
    BSFixedString name;
    uint64_t unk08;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->name.~BSFixedString();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_4

// @f4 0x141635e60
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_6 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad1[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_6

// @f4 0x141635f90
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_7 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t unk00[4];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_7

// @f4 0x1416360b0
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_8 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases queued string pair entries and frees all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_8

// @f4 0x1416361e0
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_9 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint8_t data[0x98];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining 160-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_9

// @f4 0x141636300
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_10 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint8_t data[0x68];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining 112-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_10

// @f4 0x141636420
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_11 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr {
    void* data;
    ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    FixedStr str1;
    FixedStr str2;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_11

// @f4 0x141636550
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_12 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t val; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_12

// @f4 0x141636670
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void ReleaseThis() = 0;
    union {
        long refPair;
        struct {
            uint16_t lowRef;
            uint16_t highRef;
        };
    };
    void DecRef() {
        if (highRef == 0) return;
        long oldVal;
        long newVal;
        do {
            oldVal = refPair;
            newVal = (oldVal & ~0xffffL) | ((oldVal - 1) & 0xffffL);
        } while (_InterlockedCompareExchange(&refPair, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ReleaseThis();
        }
    }
};

struct SmartPtr {
    RefObj* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141636920
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_14 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys queued string pairs and releases all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_14

// @f4 0x141636a50
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_15 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph_15

// @f4 0x141636b70
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph {
// src: reasoned name unknown; kept as the placeholder.
// Clears a scrap-heap table: releases every used entry, frees the block and resets the counts.

class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* p);
};

struct Entry
{
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* data;
};

void BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph(Entry* entry, uint16_t* key);

struct Table
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    ScrapHeap* heap;
    Entry* entries;

    void BSTScatterTableBase_dtor_BShkbAnimationGraph();
};

void Table::BSTScatterTableBase_dtor_BShkbAnimationGraph()
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining--)
        {
            if (entry->data)
            {
                BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph(entry, &entry->unk02);
                entry->data = 0;
            }
            ++entry;
        }
        heap->ScrapHeap_Deallocate(entries);
        count = 0;
        unk08 = 0;
        entries = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
    }
    unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph

// @f4 0x141636c10
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_2 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_short(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BShkbAnimationGraph_2(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_short(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_2

// @f4 0x141636cb0
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_3 {
struct ScatterValue
{
    void* object;
};

struct ScatterEntry
{
    BSFixedString key;
    ScatterValue value;
    ScatterEntry* next;
};

struct MemoryHeap
{
    void ScrapHeap_Deallocate(void* memory);
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BShkbAnimationGraph(ScatterEntry* entry, ScatterValue* value);
void BSFixedString_dtor(BSFixedString* string);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    MemoryHeap* heap;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BShkbAnimationGraph_3();
};

// Clears the table: destroys every used entry, frees the entry block and resets the counts.
void ScatterTable::BSTScatterTableBase_dtor_BShkbAnimationGraph_3()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BShkbAnimationGraph(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        heap->ScrapHeap_Deallocate(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    lastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_3

// @f4 0x141636d50
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_4 {
struct ValueHandle;

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_BShkbAnimationGraph_4(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_4

// @f4 0x141636e10
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_5 {
struct ValueHandle;

struct MapEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10[16];
    MapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(MapEntry* entry, uint64_t* value);
void BSFixedString_dtor(ValueHandle*);

void BSTScatterTableBase_dtor_BShkbAnimationGraph_5(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(entry, &entry->unk08);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_5

// @f4 0x141636ec0
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_6 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BShkbAnimationGraph_6(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_6

// @f4 0x141636f70
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_7 {
struct ValueHandle;

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_BShkbAnimationGraph_7(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_7

// @f4 0x141637030
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_8 {
struct ValueHandle;

struct HashEntry
{
    void* key;
    void* value;
    void* unk10;
    void* unk18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* unk10;
    void* allocator;
    HashEntry* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(HashEntry* entry, void** value);
void BSFixedString_dtor(ValueHandle*);
void ScrapHeap_Deallocate(void* allocator, void* buckets);

void BSTScatterTableBase_dtor_BShkbAnimationGraph_8(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->buckets);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_8

// @f4 0x1416370d0
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_9 {
// Destroys BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage> >, 8> > via its destructor. // src: PC_PDB_2019 0x1416370d0

struct BSFixedString {
	const char* pData;
	~BSFixedString();
};

struct SavedStateMachineData {
	BSFixedString first;
	unsigned char pad[0x18];
	BSFixedString ActiveStateName;
};

struct ScatterEntry {
	BSFixedString Key;
	SavedStateMachineData Value;
};

struct ScatterTable {
	unsigned char pad0[4];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	unsigned char pad1[8];
	void* pThreadScrapHeap;
	ScatterEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedStateMachineData(const BSFixedString& key, const SavedStateMachineData& value);
void ScrapHeap_Deallocate(void* heap, void* memory);

void BSTScatterTableBase_dtor_BShkbAnimationGraph_9(ScatterTable* self)
{
	ScatterEntry* pTable = self->pTable;
	if (pTable != nullptr)
	{
		unsigned int uiSize = self->uiSize;
		if (uiSize != 0)
		{
			SavedStateMachineData* pValue = &pTable->Value;
			do
			{
				--uiSize;
				if (pValue->ActiveStateName.pData != nullptr)
				{
					BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedStateMachineData(pTable->Key, *pValue);
					pValue->ActiveStateName.pData = nullptr;
					pValue->first.~BSFixedString();
					pTable->Key.~BSFixedString();
				}
				++pTable;
				pValue = reinterpret_cast<SavedStateMachineData*>(reinterpret_cast<char*>(pValue) + sizeof(ScatterEntry));
			} while (uiSize != 0);
		}
		ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
		self->uiSize = 0;
		self->uiFree = 0;
		self->pTable = nullptr;
		self->uiLastFree = 0;
	}
	else
	{
		self->uiSize = 0;
		self->uiFree = 0;
		self->uiLastFree = 0;
	}
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_9

// @f4 0x141637190
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_10 {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BShkbUtils {
struct SavedSyncClipGenData {
    uint8_t data[0x98];
};
}

struct ScrapHeap {
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int uiMinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    typename Traits::entry_type* pSentinel;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(BSFixedString* apKey, BShkbUtils::SavedSyncClipGenData* apValue);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BShkbUtils::SavedSyncClipGenData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >,
    8> SavedSyncClipGenDataTraits;

// src: PC_PDB_2019 0x141637190
template <>
BSTScatterTableBase<SavedSyncClipGenDataTraits>::~BSTScatterTableBase() {
    BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage>* pEntries = this->pTable;
    if (pEntries) {
        uint32_t uiCount = this->uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntries->pNext) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(&pEntries->key, &pEntries->value);
                pEntries->pNext = 0;
                pEntries->key.~BSFixedString();
            }
            ++pEntries;
        }
        this->pScrapHeap->Deallocate(this->pTable);
        this->uiSize = 0;
        this->uiFreeCount = 0;
        this->pTable = 0;
        this->uiFreeOffset = 0;
        return;
    }
    this->uiSize = 0;
    this->uiFreeCount = 0;
    this->uiFreeOffset = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_10

// @f4 0x141637240
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_11 {
// BSTScatterTableBase destructor for the SavedTweenerModifierData map. // src: PDB 1.10.155

struct TweenerEntry;

struct ScrapHeap;

struct TweenerEntry
{
    void* Key;            // BSFixedString // src: PDB 1.10.155
    char Value[0x68];     // SavedTweenerModifierData
    TweenerEntry* pNext;  // offset 0x70
};

struct TweenerTable
{
    char gap0;                      // offset 0 // src: PDB 1.10.155
    unsigned int uiSize;            // 4
    unsigned int uiFree;            // 8
    unsigned int uiLastFree;        // 0xc
    void* pTerminator;              // 0x10
    ScrapHeap* pThreadScrapHeap;    // 0x18
    TweenerEntry* pTable;           // 0x20
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(void* aKey, void* aValue); // NoOpFunctor
void ScrapHeap_Deallocate(ScrapHeap* aHeap, void* aTable); // ScrapHeap::Deallocate
void BSFixedString_dtor(void* aString); // BSFixedString destructor

void BSTScatterTableBase_dtor_BShkbAnimationGraph_11(TweenerTable* thisTable)
{
    TweenerEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        ScrapHeap_Deallocate(thisTable->pThreadScrapHeap, thisTable->pTable);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_11

// @f4 0x1416372e0
namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_12 {
struct Entry
{
    const char* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool(Entry* entry, void** value);
void BSFixedString_dtor(const char** key);
void ScrapHeap_Deallocate(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void BSTScatterTableBase_dtor_BShkbAnimationGraph_12(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbAnimationGraph_12

// @f4 0x1416373b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph

// @f4 0x1416373f0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_2 {
struct ValueHandle;

struct ArrayBlock {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
    uint32_t unk1c;
};

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    ArrayBlock first;
    ArrayBlock second;
};

void BSScrapArrayAllocator_Deallocate(ArrayBlock* block);
void BSTArrayBase_dtor(uint32_t* count);
void BSFixedString_dtor(ValueHandle*);

static inline void ClearArray(ArrayBlock* block)
{
    if (block->data)
    {
        BSScrapArrayAllocator_Deallocate(block);
        block->size = 0;
    }
}

void BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_2(Owner* owner)
{
    ArrayBlock* block = &owner->second;
    ClearArray(block);
    BSTArrayBase_dtor(&block->size);
    block = &owner->first;
    ClearArray(block);
    BSTArrayBase_dtor(&block->size);
    BSFixedString_dtor((ValueHandle*)owner);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_2

// @f4 0x141637450
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_3 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_3(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_3

// @f4 0x141637480
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_4 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_4(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BShkbAnimationGraph_4

// @f4 0x141637500
namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_BShkbAnimationGraph(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph

// @f4 0x1416375c0
namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph_3 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_BShkbAnimationGraph_3(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph_3

// @f4 0x141637600
namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph_4 {
void BSFixedString_dtor(void* object);

struct Object {
    void* unk00;      // 00
    char member[0x20]; // 08
    void* pointer;    // 28
};

// src: reasoned; clears the +0x28 pointer, then BSFixedString_dtor on the +8 member and on the object. Name unknown.
void BSTScatterTableEntry_dtor_BShkbAnimationGraph_4(Object* object)
{
    object->pointer = 0;
    BSFixedString_dtor(object->member);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BShkbAnimationGraph_4

// @f4 0x1416378f0
namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor {
// BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor

// @f4 0x141637940
namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor {
struct Obj
{
    char pad[0x10];
    char sub[1];            // 0x10

    void BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor();
};

void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(Obj* self, bool flag);
void BSTArrayBase_dtor(void* sub);

void Obj::BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor()
{
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(this, true);
    BSTArrayBase_dtor(sub);
}
}   // namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor

// @f4 0x141637970
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor

// @f4 0x1416379b0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor {
struct BSFixedString;
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

class BSScrapArrayAllocator;
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The storage of an array kept in a scrap heap.  src: RTTI (name), reasoned layout
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A plain element of the arrays.
struct Element {
    uint64_t unk00;
};

// A scrap-heap array of plain elements, laid out as the engine's dynamic array.
struct ScrapElementArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ScrapElementArray() throw()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct NamedArrays {
    void BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor();

    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    ScrapElementArray first;
    ScrapElementArray second;
};

// Destroys the record: its two arrays, then its name.
void NamedArrays::BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor()
{
    this->~NamedArrays();
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor

// @f4 0x141637a10
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor

// @f4 0x141637a40
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor

// @f4 0x141637a80
namespace ns_hkArray_short_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_short_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_dtor

// @f4 0x141637ae0
namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_BShkbAnimationGraph {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_float_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_BShkbAnimationGraph

// @f4 0x141637b40
namespace ns_hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor

// @f4 0x141637ba0
namespace ns_hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor

// @f4 0x141637c70
namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* buffer, int32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetHeapAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct Element;
void hkStringPtr_dtor(Element* element);

struct Element {
    __forceinline ~Element() {
        hkStringPtr_dtor(this);
    }

    uint8_t unk00[0x10];
};

struct ElementArray {
    void hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor();

    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element and frees the storage.
void ElementArray::hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor() {
    Element* items = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        items[i].~Element();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        GetHeapAllocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor

// @f4 0x141637cf0
namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_141637cf0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_141637cf0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_141637cf0 hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_141637cf0 {
    RefCountedObject_141637cf0** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor(PointerArray_141637cf0* array)
{
    RefCountedObject_141637cf0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_141637cf0*& slot = items[i];
        RefCountedObject_141637cf0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_141637cf0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor

// @f4 0x141637dc0
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor

// @f4 0x141637e20
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* element) throw();

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hkStringPtr_hkContainerHeapAllocator_dtor();

    void** m_data;                  // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray::hkArray_hkStringPtr_hkContainerHeapAllocator_dtor()
{
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        hkStringPtr_dtor(&data[i]);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_dtor

// @f4 0x141637ea0
namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141637ea0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkaBone
{
public:
	hkStringPtr m_name;
	unsigned int m_lockTranslation;
	unsigned int m_pad;
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = this->m_data;
	for (int i = this->m_size - 1; i >= 0; --i)
		pData[i].~T();
	this->m_size = 0;
	if (this->m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(this->m_data, (this->m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	this->m_data = 0;
	this->m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkaBone, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_dtor

// @f4 0x141638060
namespace ns_hkLocalBuffer_CachedBodyInitData_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap638060
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap638060* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlock638060
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void hkLocalBuffer_CachedBodyInitData_dtor();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlock638060::hkLocalBuffer_CachedBodyInitData_dtor()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeap638060* heap = static_cast<ScrapHeap638060*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkLocalBuffer_CachedBodyInitData_dtor

// @f4 0x1416380d0
namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_dtor {
// src: Havok (hkLocalBuffer<T>::~hkLocalBuffer -> hkDeallocateStack): returns the buffer to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (hkLifoAllocator_slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack1416380d0(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

struct Element
{
    char data[0x6];
};

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class hkLocalBuffer1416380d0
{
public:
    ~hkLocalBuffer1416380d0() { hkDeallocateStack1416380d0(m_p, m_size); }

    T* m_p;       // 00
    int m_size;   // 08
};

template class hkLocalBuffer1416380d0<Element>;
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_dtor

// @f4 0x141638140
namespace ns_hkPointerMap_dtor_BShkbAnimationGraph {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_BShkbAnimationGraph(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_BShkbAnimationGraph

// @f4 0x141638170
namespace ns_hkQueue_hkbEvent_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkQueue_hkbEvent_dtor_Struct {
    void* data;
    uint32_t count;
};

extern "C" void hkQueue_hkbEvent_dtor(hkQueue_hkbEvent_dtor_Struct* self)
{
    uint32_t count = self->count;
    if (count == 0) {
        return;
    }
    void* data = self->data;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, data, count * 24);
}
}   // namespace ns_hkQueue_hkbEvent_dtor

// @f4 0x1416381c0
namespace ns_hkRefPtr_hkaSkeleton_dtor_BShkbAnimationGraph {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_dtor_BShkbAnimationGraph

// @f4 0x141638220
namespace ns_hkRefPtr_hkbAssetBundle_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAssetBundle_dtor

// @f4 0x141638280
namespace ns_hkRefPtr_hkbBehaviorGraph_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_dtor

// @f4 0x1416382e0
namespace ns_hkRefPtr_hkbEventPayload_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_dtor

// @f4 0x141638340
namespace ns_hkRefPtr_hkbFootIkDriverInfo_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_dtor

// @f4 0x1416383d0
namespace ns_BShkbAutoScrapTracks_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
    uint8_t flag8;
};

extern "C" void BShkbAutoScrapTracks_dtor(Cls* self)
{
    if (self->flag8 == 0) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mgr = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(mgr, self->ptr);
        self->ptr = nullptr;
        return;
    }
    self->ptr = nullptr;
}
}   // namespace ns_BShkbAutoScrapTracks_dtor

// @f4 0x141638450
namespace ns_BShkbUtils_DataToSave_dtor {
struct Object;

struct Member40_Object
{
	char data[0x40];
};

struct Member80_Object
{
	char data[0x40];
};

struct Memberc0_Object
{
	char data[0x40];
};

struct Member100_Object
{
	char data[0x40];
};

struct Member140_Object
{
	char data[0x40];
};

struct Member180_Object
{
	char data[0x40];
};

struct Member1c0_Object
{
	char data[0x40];
};

struct Member200_Object
{
	char data[0x40];
};

struct Member240_Object
{
	char data[0x40];
};

struct Member280_Object
{
	char data[0x40];
};

struct Member2c0_Object
{
	char data[0x40];
};

struct Member300_Object
{
	char data[0x40];
};

struct Member340_Object
{
	char data[0x40];
};

struct Member380_Object
{
	char data[0x40];
};

struct Member3c0_Object
{
	char data[0x40];
};

struct Member400_Object
{
	char data[0x40];
};

struct Member440_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member80_Object k80;
	Memberc0_Object kc0;
	Member100_Object k100;
	Member140_Object k140;
	Member180_Object k180;
	Member1c0_Object k1c0;
	Member200_Object k200;
	Member240_Object k240;
	Member280_Object k280;
	Member2c0_Object k2c0;
	Member300_Object k300;
	Member340_Object k340;
	Member380_Object k380;
	Member3c0_Object k3c0;
	Member400_Object k400;
	Member440_Object k440;
};

void BSTObjectArena_dtor_BShkbAnimationGraph_6(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_14(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_4(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_3(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_7(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_9(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_10(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_11(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_5(void*);
void BSTObjectArena_dtor_Actor(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_13(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_12(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_2(void*);
void BSTObjectArena_dtor_BShkbAnimationGraph_8(Object*);

void BShkbUtils_DataToSave_dtor(Object* apThis)
{
	BSTObjectArena_dtor_BShkbAnimationGraph_6(&apThis->k440);
	BSTObjectArena_dtor_BShkbAnimationGraph(&apThis->k400);
	BSTObjectArena_dtor_BShkbAnimationGraph_14(&apThis->k3c0);
	BSTObjectArena_dtor_BShkbAnimationGraph_4(&apThis->k380);
	BSTObjectArena_dtor_BShkbAnimationGraph_3(&apThis->k340);
	BSTObjectArena_dtor_BShkbAnimationGraph_7(&apThis->k300);
	BSTObjectArena_dtor_BShkbAnimationGraph_9(&apThis->k2c0);
	BSTObjectArena_dtor_BShkbAnimationGraph_10(&apThis->k280);
	BSTObjectArena_dtor_BShkbAnimationGraph_11(&apThis->k240);
	BSTObjectArena_dtor_BShkbAnimationGraph_5(&apThis->k200);
	BSTObjectArena_dtor_Actor(&apThis->k1c0);
	BSTObjectArena_dtor_Actor(&apThis->k180);
	BSTObjectArena_dtor_BShkbAnimationGraph_13(&apThis->k140);
	BSTObjectArena_dtor_BShkbAnimationGraph_12(&apThis->k100);
	BSTObjectArena_dtor_BShkbAnimationGraph_11(&apThis->kc0);
	BSTObjectArena_dtor_Actor(&apThis->k80);
	BSTObjectArena_dtor_BShkbAnimationGraph_2(&apThis->k40);
	BSTObjectArena_dtor_BShkbAnimationGraph_8(apThis);
}
}   // namespace ns_BShkbUtils_DataToSave_dtor

// @f4 0x1416385e0
namespace ns_BShkbUtils_GraphTraverser_dtor {
extern "C" {
    void BSTBTreePolicy_dtor_BShkbAnimationGraph(void* param);
    void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void* param);
}

void BShkbUtils_GraphTraverser_dtor(void* self) {
    BSTBTreePolicy_dtor_BShkbAnimationGraph((uint8_t*)self + 0x40);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(self);
}
}   // namespace ns_BShkbUtils_GraphTraverser_dtor

// @f4 0x141638600
namespace ns_hkaSkeleton_LocalFrameOnBone_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_dtor

// @f4 0x141638660
namespace ns_NonTransControllerTargetFinder_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_NonTransControllerTargetFinder_dtor

// @f4 0x1416386c0
namespace ns_hkbGeneratorOutput_OutputSetup_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator_1416386c0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

class Allocator;
extern Allocator hkContainerHeapAllocator_s_alloc;

// An object whose buffer of values starts after three words.
struct ValueBufferOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* data;
    uint32_t unk20;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkbGeneratorOutput_OutputSetup_dtor(ValueBufferOwner* buffer)
{
    int32_t count = buffer->count;
    buffer->unk20 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_1416386c0* allocator = reinterpret_cast<Allocator_1416386c0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkbGeneratorOutput_OutputSetup_dtor

// @f4 0x141638770
namespace ns_BShkbUtils_SavedActiveTransitionInfo_dtor {
void BSFixedString_dtor(void* object);

struct Object {
    void* unk00;       // 00
    char a[0x10];      // 08
    char b[0x10];      // 18
    char c[8];         // 28
    char d[8];         // 30
};

// src: reasoned; BSFixedString_dtor on the members at +0x30, +0x28, +0x18 and +8 (a destructor-like teardown). Name unknown.
void BShkbUtils_SavedActiveTransitionInfo_dtor(Object* object)
{
    BSFixedString_dtor(object->d);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_dtor

// @f4 0x1416387b0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BShkbUtils_SavedIntervalTransitionInfo_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_dtor

// @f4 0x1416387e0
namespace ns_BShkbUtils_SavedLookAtModifierData_dtor {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Pair of scrap arrays after a 16-byte header.
struct ScrapArrayPair
{
    uint8_t header[0x10];
    ScrapArray first;   // 0x10
    ScrapArray second;  // 0x30

    void BShkbUtils_SavedLookAtModifierData_dtor();
};

// Destructor: destroys both arrays, last member first.
void ScrapArrayPair::BShkbUtils_SavedLookAtModifierData_dtor()
{
    second.~ScrapArray();
    first.~ScrapArray();
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_dtor

// @f4 0x1416388a0
namespace ns_hkaSkeleton_dtor {
// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: RTTI and allocator interface
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void bufFree(void* block, int bytes) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: RTTI and packed reference count layout
class hkReferencedObject : public hkBaseObject {
public:
    virtual const void* getClassType() const;
    virtual void calcContentStatistics() const;
    virtual void deleteThisReferencedObject() const throw();

    union ReferenceState {
        struct {
            unsigned int count : 16;
            unsigned int memSizeAndFlags : 16;
        } parts;
        long packed;
    } references;

    struct DecrementCount {
        uint32_t operator()(uint32_t packed) const {
            ReferenceState state;
            state.packed = static_cast<long>(packed);
            --state.parts.count;
            return static_cast<uint32_t>(state.packed);
        }
    };

    template <class Operation>
    static uint32_t atomicUpdate(long* address, const Operation& operation) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = static_cast<uint32_t>(*address);
            newValue = operation(oldValue);
        } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                     address, static_cast<long>(newValue), static_cast<long>(oldValue))) != oldValue);
        return newValue;
    }

    void removeReference() const throw() {
        if (references.parts.memSizeAndFlags != 0) {
            const uint32_t updated = atomicUpdate(const_cast<long*>(&references.packed), DecrementCount());
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }
};

// src: string pointer layout and shared cleanup routine
struct HavokString;
void hkStringPtr_dtor(HavokString* string) throw();

struct HavokString {
    ~HavokString() throw() { hkStringPtr_dtor(this); }

    const char* text;
};

// src: member layout and string cleanup
struct HavokNamedEntry {
    HavokString name;
    uintptr_t value;
};

// src: reference cleanup and entry stride
struct HavokReferenceEntry {
    ~HavokReferenceEntry() throw() {
        if (object) {
            object->removeReference();
        }
        object = nullptr;
    }

    hkReferencedObject* object;
    uintptr_t value;
};

// src: element stride and lack of element cleanup
struct HavokDataEntry {
    uint64_t words[6];
};

// src: Havok array layout and capacity flags
template <class T>
struct HavokArray {
    T* data;
    int size;
    int capacityAndFlags;

    __forceinline ~HavokArray() throw() {
        destroyElements(data, size);
        deallocate(hkContainerHeapAllocator_s_alloc);
    }

    static __forceinline void destroyElements(T* data, int size) {
        for (int index = size - 1; index >= 0; --index) {
            data[index].~T();
        }
    }

    __forceinline void deallocate(hkMemoryAllocator& allocator) throw() {
        const int flags = capacityAndFlags;
        size = 0;
        if (flags >= 0) {
            allocator.bufFree(data, (flags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        data = nullptr;
        capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

// src: array members released by the destructor
class HavokArrayOwner {
public:
    ~HavokArrayOwner() throw();

    hkBaseObject base;
    uint32_t referenceState;
    HavokString name;
    HavokArray<uint16_t> indices;
    HavokArray<HavokNamedEntry> namedValues;
    HavokArray<HavokDataEntry> dataEntries;
    HavokArray<uint32_t> values;
    HavokArray<HavokString> strings;
    HavokArray<HavokReferenceEntry> references;
    HavokArray<HavokNamedEntry> namedEntries;
};

// src: releases the owner's arrays in reverse member order
HavokArrayOwner::~HavokArrayOwner() throw() {}
}   // namespace ns_hkaSkeleton_dtor

// @f4 0x141638b60
namespace ns_hkbEventQueue_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// src: PDB 1.10.155 hkMemoryAllocator
struct Alloc
{
    virtual ~Alloc();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct Router
{
    Alloc* m_allocators[12];
};

// src: PDB 1.10.155 hkQueue<hkbEvent>
struct hkEvent
{
    unsigned char m_storage[24];
};

struct hkbEventQueue_141638b60
{
    hkEvent* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// hkbEventQueue::~hkbEventQueue  // src: PDB 1.10.155
void hkbEventQueue_dtor(hkbEventQueue_141638b60* queue)
{
    int capacity = queue->m_capacity;
    if (capacity != 0)
    {
        hkEvent* data = queue->m_data;
        Router* router = (Router*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_allocators[11]->blockFree(data, (unsigned int)(24 * capacity));
    }
}
}   // namespace ns_hkbEventQueue_dtor

// @f4 0x141638bb0
namespace ns_hkbGeneratorOutput_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void hkMemoryRouter_easyFree(void* allocator, void* memory);

struct Buffer {
    void* memory;  // 00
    bool owned;    // 08
};

// src: Windows import (TlsGetValue); returns an owned buffer to this thread allocator (hkMemoryRouter_easyFree). Name unknown.
void hkbGeneratorOutput_dtor(const Buffer* buffer)
{
    if (buffer->owned) {
        void* memory = buffer->memory;
        ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter_easyFree(context->allocator, memory);
    }
}
}   // namespace ns_hkbGeneratorOutput_dtor

// @f4 0x141638bf0
namespace ns_hkbStringEventPayload_dtor {
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hkbStringEventPayload_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hkbStringEventPayload_dtor

// @f4 0x141638c20
namespace ns_hkbSymbolLinker_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Array {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* p);
void hkStringPtr_dtor(void** p);

void hkbSymbolLinker_dtor(Array* array)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(reinterpret_cast<uint8_t*>(array) + 0x10);

    void** items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator* allocator = reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkbSymbolLinker_dtor

// @f4 0x141638cc0
namespace ns_hkReferencedObject_operator_new_u_int64 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkReferencedObject_operator_new_u_int64(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkReferencedObject_operator_new_u_int64

// @f4 0x141638cf0
namespace ns_hkaSkeleton_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkaSkeleton_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkaSkeleton_operator_new

// @f4 0x141638d20
namespace ns_hkaSkeletonMapper_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class ThreadService
{
public:
    virtual ~ThreadService();
    virtual void Dispatch(uint32_t operation);
};

struct ThreadContext
{
    uint8_t threadState[0x58];
    ThreadService* service;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaSkeletonMapper_operator_new(uint64_t operation)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->service->Dispatch(static_cast<uint32_t>(operation));
}
}   // namespace ns_hkaSkeletonMapper_operator_new

// @f4 0x141638d50
namespace ns_hkbAnimationBindingSet_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbAnimationBindingSet_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbAnimationBindingSet_operator_new

// @f4 0x141638d80
namespace ns_hkbCharacterSetup_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbCharacterSetup_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbCharacterSetup_operator_new

// @f4 0x141638db0
namespace ns_hkbGeneratorOutput_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorOutput_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkbGeneratorOutput_operator_new

// @f4 0x141638de0
namespace ns_hkbRagdollInterface_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbRagdollInterface_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbRagdollInterface_operator_new

// @f4 0x141638e10
namespace ns_hkbStringEventPayload_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbStringEventPayload_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbStringEventPayload_operator_new

// @f4 0x141638e40
namespace ns_hknpSafeEaseConstraintsAction_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpSafeEaseConstraintsAction_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpSafeEaseConstraintsAction_operator_new

// @f4 0x141638e90
namespace ns_BShkbAnimationGraph_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BShkbAnimationGraph_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BShkbAnimationGraph_operator_delete

// @f4 0x141638ed0
namespace ns_hkaSkeleton_LocalFrameOnBone_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_LocalFrameOnBone_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_operator_delete

// @f4 0x141638f10
namespace ns_hkaSkeleton_Partition_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_Partition_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaSkeleton_Partition_operator_delete

// @f4 0x141638f50
namespace ns_hkStringPtr_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkStringPtr_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkStringPtr_operator_delete

// @f4 0x141638f90
namespace ns_hkaBone_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaBone_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaBone_operator_delete

// @f4 0x141638fd0
namespace ns_hkaSkeleton_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaSkeleton_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaSkeleton_operator_delete

// @f4 0x141639020
namespace ns_hkbAnimationBindingSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbAnimationBindingSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbAnimationBindingSet_operator_delete

// @f4 0x141639070
namespace ns_hkbEventPayload_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbEventPayload_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbEventPayload_operator_delete

// @f4 0x1416390c0
namespace ns_hkbGeneratorOutput_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbGeneratorOutput_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkbGeneratorOutput_operator_delete

// @f4 0x141639100
namespace ns_hkbStringEventPayload_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbStringEventPayload_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbStringEventPayload_operator_delete

// @f4 0x141639160
namespace ns_BSTSmartPointer_operator_assign_BShkbGlobalTransitionData {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_141639160 {
    hkRefPtr_141639160& operator=(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr assignment from a pointer: takes the new reference, then drops the old one)
hkRefPtr_141639160& hkRefPtr_141639160::operator=(hkReferencedObject* pointer)
{
    hkReferencedObject* old = object;
    if (pointer != old) {
        if (pointer)
            pointer->addReference();
        object = pointer;
        if (old)
            old->removeReference();
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BShkbGlobalTransitionData

// @f4 0x1416391f0
namespace ns_BSTSmartPointer_operator_assign_BShkbAnimationGraph_2 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_1416391f0 {
    hkRefPtr_1416391f0& operator=(const hkRefPtr_1416391f0& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy assignment: takes the new reference, then drops the old one)
hkRefPtr_1416391f0& hkRefPtr_1416391f0::operator=(const hkRefPtr_1416391f0& other)
{
    hkReferencedObject* pointer = other.object;
    hkReferencedObject* old = object;
    if (pointer != old) {
        if (pointer)
            pointer->addReference();
        object = pointer;
        if (old)
            old->removeReference();
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BShkbAnimationGraph_2

// @f4 0x141639280
namespace ns_hkArray_short_hkContainerHeapAllocator_operator_assign {
// Independently reviewed target: two-byte loads/stores, signed division by 2 and shared allocator bindings; source family task-0842.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target unsigned-short stride 2 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count,capacity;Array& hkArray_short_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkArray_short_hkContainerHeapAllocator_operator_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<unsigned short>(n);capacity=n;}int n=other.count;count=n;unsigned short* d=data;const unsigned short* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_operator_assign

// @f4 0x141639ab0
namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeleton {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkaSkeleton_operator_assign_hkaSkeleton(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeleton

// @f4 0x141639b40
namespace ns_hkRefPtr_hkbBehaviorGraph_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkbBehaviorGraph_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_operator_assign

// @f4 0x141639bd0
namespace ns_hkRefPtr_hkbProjectData_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkbProjectData_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbProjectData_operator_assign

// @f4 0x141639c60
namespace ns_BShkbUtils_ClipGeneratorSaveData_operator_assign {
void BSFixedString_operator_assign_BSFixedString(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign_BSFixedString(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_operator_assign

// @f4 0x141639c90
namespace ns_LoadedBehavior_operator_assign {
void BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(void* apThis);

void* LoadedBehavior_operator_assign(void* apThis)
{
	BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(apThis);
	return apThis;
}
}   // namespace ns_LoadedBehavior_operator_assign

// @f4 0x141639cb0
namespace ns_hkaSkeleton_LocalFrameOnBone_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkaSkeleton_LocalFrameOnBone_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_operator_assign

// @f4 0x141639e40
namespace ns_hkaSkeleton_Partition_operator_assign {
extern "C" void hkStringPtr_operator_assign_hkStringPtr(void* self, void* other);

struct hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* hkaSkeleton_Partition_operator_assign(hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* self, hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* other)
{
    hkStringPtr_operator_assign_hkStringPtr(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace ns_hkaSkeleton_Partition_operator_assign

// @f4 0x141639e80
namespace ns_BShkbUtils_SavedLookAtModifierData_operator_assign {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void BSTArray_CopyTo_BShkbAnimationGraph(void*, void*);

Object* BShkbUtils_SavedLookAtModifierData_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSTArray_CopyTo_BShkbAnimationGraph(&apArg1->k10, &apThis->k10);
	BSTArray_CopyTo_BShkbAnimationGraph(&apArg1->k30, &apThis->k30);
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_operator_assign

// @f4 0x141639ee0
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

struct Object
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

void BSFixedString_operator_assign_BSFixedString();

Object* BShkbUtils_SavedManualSelectorGeneratorData_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign_BSFixedString();
	apThis->u8 = (unsigned short)apArg1->u8;
	apThis->ua = (unsigned short)apArg1->ua;
	apThis->uc = (unsigned short)apArg1->uc;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_operator_assign

// @f4 0x141639f20
namespace ns_BShkbUtils_SavedStateMachineData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

void BSFixedString_operator_assign_BSFixedString();

Object* BShkbUtils_SavedStateMachineData_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign_BSFixedString();
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_operator_assign

// @f4 0x141639f80
namespace ns_hkaBone_operator_assign {
uint64_t hkStringPtr_operator_assign_hkStringPtr();

uint64_t hkaBone_operator_assign(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == arg2) {
        return arg1;
    }
    hkStringPtr_operator_assign_hkStringPtr();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace ns_hkaBone_operator_assign

// @f4 0x14163a2f0
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index {
// BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index: returns the element at an index of a small array whose elements sit in place while the high bit of
// its first word is set, and in a heap block otherwise. A private stand-in (the layout of BSTSmallArray after CommonLibF4
// BSTArray.h, with an 8-byte element) until include/ has it.

struct SmallArray
{
    void*& BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index(uint32_t index);

    void** GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;   // high bit: the elements are stored in place
    uint8_t unknown004[4];
    union
    {
        void** heap;
        void* local[1];
    };
};

void*& SmallArray::BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index(uint32_t index)
{
    return GetData()[index];
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index

// @f4 0x14163a310
namespace ns_BSTArray_operator_index_BShkbAnimationGraph {
// src: reasoned; a 24-byte element
struct Element {
    void* unk[3];
};

// src: reasoned layout: a small array with inline storage (bit 31 of the header says inline)
struct SmallArray {
    unsigned int header;         // 00
    unsigned int unk04;          // 04
    Element* heap;     // 08 (or the first inline element)
};

// src: reasoned; address of element i, inline or on the heap. Name unknown.
Element* BSTArray_operator_index_BShkbAnimationGraph(SmallArray* array, unsigned int i)
{
    Element* data = (array->header & 0x80000000) ? (Element*)&array->heap : array->heap;
    return &data[i];
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph

// @f4 0x14163a330
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_2 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride48(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a340
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_3 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_3

// @f4 0x14163a350
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_4 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8StrideFC(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0xfc;
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_4

// @f4 0x14163a360
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_5 {
// BSTArray_operator_index_BShkbAnimationGraph_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BShkbAnimationGraph_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BShkbAnimationGraph_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_5

// @f4 0x14163a370
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_6 {
// BSTArray_operator_index_BShkbAnimationGraph_3: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BShkbAnimationGraph_3(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BShkbAnimationGraph_3(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_6

// @f4 0x14163a380
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph

// @f4 0x14163a390
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2 {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a3a0
namespace ns_hkArrayBase_short_operator_index {
// A run of 16-bit values that starts at the pointer at +0x0, indexed by a signed slot number.
struct ShortRun
{
	unsigned short* m_values;  // 00

	unsigned short* hkArrayBase_short_operator_index(int a_index);
};

// Address of value a_index.
unsigned short* ShortRun::hkArrayBase_short_operator_index(int a_index)
{
	return &m_values[a_index];
}
}   // namespace ns_hkArrayBase_short_operator_index

// @f4 0x14163a3b0
namespace ns_hkArrayBase_hkbNodeInfo_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkbNodeInfo_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkbNodeInfo_operator_index(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkArrayBase_hkbNodeInfo_operator_index

// @f4 0x14163a3c0
namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index {
// src: reasoned; an 80-byte element
struct Element {
    char data[0x50];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index

// @f4 0x14163a3d0
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index {
// One 0x40-byte entry of the run below (its contents are not known here).
struct Entry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// A run of 0x40-byte entries that starts at the pointer at +0x0, indexed by a signed entry number.
struct EntryRun
{
	Entry* m_entries;  // 00

	Entry* hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index(int a_index);
};

// Address of entry a_index.
Entry* EntryRun::hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index(int a_index)
{
	return &m_entries[a_index];
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index

// @f4 0x14163a3e0
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkRefPtr_hkReferencedObject_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkRefPtr_hkReferencedObject_operator_index(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_operator_index

// @f4 0x14163a3f0
namespace ns_hkArrayBase_hkQsTransformf_operator_index {
// src: reasoned; a 48-byte element
struct Element {
    char data[0x30];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkArrayBase_hkQsTransformf_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkArrayBase_hkQsTransformf_operator_index

// @f4 0x14163a400
namespace ns_hkArrayBase_hkStringPtr_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkStringPtr_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkStringPtr_operator_index(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_index

// @f4 0x14163a410
namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun
{
	Item* m_items;  // 00

	Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int a_index);
	const Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int a_index) const;
};

// Address of item a_index.
Item* ItemRun::hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int a_index)
{
	return &m_items[a_index];
}
}   // namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph

// @f4 0x14163a420
namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2 {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun
{
	Item* m_items;  // 00

	Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int a_index);
	const Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int a_index) const;
};

// Address of item a_index (const overload).
const Item* ItemRun::hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int a_index) const
{
	return &m_items[a_index];
}
}   // namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a430
namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph {
struct Object
{
    uint32_t* hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph

// @f4 0x14163a440
namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2 {
struct Object
{
    uint32_t* hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a450
namespace ns_hkFixedArray_CachedBodyInitData_operator_index {
// src: reasoned; a 96-byte element
struct Element {
    char data[0x60];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkFixedArray_CachedBodyInitData_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkFixedArray_CachedBodyInitData_operator_index

// @f4 0x14163a460
namespace ns_hkPadSpu_operator_anonymous_namespace_CachedBodyInitData_ptr64 {
__int64 hkPadSpu_operator_anonymous_namespace_CachedBodyInitData_ptr64(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkPadSpu_operator_anonymous_namespace_CachedBodyInitData_ptr64

// @f4 0x14163a470
namespace ns_hkPadSpu_operator_hkbGeneratorOutputUtils_TrackInfo_ptr64 {
__int64 hkPadSpu_operator_hkbGeneratorOutputUtils_TrackInfo_ptr64(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkPadSpu_operator_hkbGeneratorOutputUtils_TrackInfo_ptr64

// @f4 0x14163a480
namespace ns_hkRefPtr_hkaSkeleton_operator_cast_hkaSkeleton {
__int64 hkRefPtr_hkaSkeleton_operator_cast_hkaSkeleton(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_operator_cast_hkaSkeleton

// @f4 0x14163a490
namespace ns_hkRefPtr_hkaSkeletonMapper_operator_cast_hkaSkeletonMapper {
__int64 hkRefPtr_hkaSkeletonMapper_operator_cast_hkaSkeletonMapper(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_operator_cast_hkaSkeletonMapper

// @f4 0x14163a4a0
namespace ns_hkRefPtr_hkbAnimationBindingSet_operator_cast_hkbAnimationBindingSet {
__int64 hkRefPtr_hkbAnimationBindingSet_operator_cast_hkbAnimationBindingSet(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingSet_operator_cast_hkbAnimationBindingSet

// @f4 0x14163a4b0
namespace ns_hkRefPtr_hkbCharacterStringData_operator_cast_hkbCharacterStringData {
__int64 hkRefPtr_hkbCharacterStringData_operator_cast_hkbCharacterStringData(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbCharacterStringData_operator_cast_hkbCharacterStringData

// @f4 0x14163a4c0
namespace ns_hkRefPtr_hkbHandIkDriver_operator_cast_hkbHandIkDriver {
__int64 hkRefPtr_hkbHandIkDriver_operator_cast_hkbHandIkDriver(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbHandIkDriver_operator_cast_hkbHandIkDriver

// @f4 0x14163a4d0
namespace ns_hkRefPtr_hkbHandIkDriverInfo_operator_cast_hkbHandIkDriverInfo {
__int64 hkRefPtr_hkbHandIkDriverInfo_operator_cast_hkbHandIkDriverInfo(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbHandIkDriverInfo_operator_cast_hkbHandIkDriverInfo

// @f4 0x14163a4e0
namespace ns_hkRefPtr_hkbRagdollDriver_operator_cast_hkbRagdollDriver {
__int64 hkRefPtr_hkbRagdollDriver_operator_cast_hkbRagdollDriver(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbRagdollDriver_operator_cast_hkbRagdollDriver

// @f4 0x14163a4f0
namespace ns_hkRefPtr_hkbSymbolIdMap_operator_cast_hkbSymbolIdMap {
__int64 hkRefPtr_hkbSymbolIdMap_operator_cast_hkbSymbolIdMap(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbSymbolIdMap_operator_cast_hkbSymbolIdMap

// @f4 0x14163a500
namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_cast_hkbnpPhysicsInterface {
__int64 hkRefPtr_hkbnpPhysicsInterface_operator_cast_hkbnpPhysicsInterface(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_cast_hkbnpPhysicsInterface

// @f4 0x14163a510
namespace ns_hkRefPtr_hknpPhysicsSystem_operator_cast_hknpPhysicsSystem {
__int64 hkRefPtr_hknpPhysicsSystem_operator_cast_hknpPhysicsSystem(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystem_operator_cast_hknpPhysicsSystem

// @f4 0x14163a520
namespace ns_hkRefPtr_hkaSkeletonMapper_operator_arrow {
__int64 hkRefPtr_hkaSkeletonMapper_operator_arrow(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_operator_arrow

// @f4 0x14163a530
namespace ns_hkRefPtr_hkbBehaviorGraph_operator_arrow {
__int64 hkRefPtr_hkbBehaviorGraph_operator_arrow(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_operator_arrow

// @f4 0x14163a540
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph

// @f4 0x14163a550
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_2 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_2

// @f4 0x14163a560
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_3 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_3(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_3

// @f4 0x14163a570
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_4 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_4(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_4

// @f4 0x14163a580
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_5 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_5(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_5

// @f4 0x14163a590
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_6 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_6(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_6

// @f4 0x14163a5a0
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_7 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_7(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_7

// @f4 0x14163a5b0
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_8 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_8(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_8

// @f4 0x14163a5c0
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_9 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_9(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_9

// @f4 0x14163a5d0
namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_10 {
__int64 BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_10(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BShkbAnimationGraph_10

// @f4 0x14163a5e0
namespace ns_BSTArrayConstIterator_operator_mul_BShkbAnimationGraph {
__int64 BSTArrayConstIterator_operator_mul_BShkbAnimationGraph(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayConstIterator_operator_mul_BShkbAnimationGraph

// @f4 0x14163a5f0
namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_mul {
__int64 BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_mul

// @f4 0x14163a600
namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_mul {
__int64 BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_mul

// @f4 0x14163a610
namespace ns_BSTArrayIterator_BShkNonTransformController_operator_mul {
__int64 BSTArrayIterator_BShkNonTransformController_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayIterator_BShkNonTransformController_operator_mul

// @f4 0x14163a620
namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_mul {
__int64 BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_mul

// @f4 0x14163a630
namespace ns_BSTSmartPointer_operator_mul_BShkbAnimationGraph {
__int64 BSTSmartPointer_operator_mul_BShkbAnimationGraph(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTSmartPointer_operator_mul_BShkbAnimationGraph
