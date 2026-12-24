// Functions of gamebryo/corelibs/nianimation/NiMorphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>
#include "NiMatrix3.h"
#include "NiTransform.h"

// @f4 0x141c3f800
namespace ns_NiMorphData_LinkObject {
void NiObject_LinkObject();

void NiMorphData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiMorphData_LinkObject

// @f4 0x141c3f810
namespace ns_NiMorphData_RegisterStreamables {
// src: modding community (Gamebryo NiStream: RegisterFixedString is vtable slot 7)
class NiStream {
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void RegisterFixedString(const BSFixedString& string);
};

// src: modding community (Gamebryo NiMorphData::MorphTarget: 32 bytes, its frame name at +0x08)
struct NiMorphTarget {
    void* unk00;
    BSFixedString frameName;  // 08
    void* unk10;
    void* unk18;
};

// src: RTTI (.?AVNiMorphData@@); fields from this function, names from the modding community (Gamebryo)
class NiMorphData {
public:
    virtual ~NiMorphData();

    NiMorphTarget* GetMorph(uint32_t index) { return index < morphCount ? &morphs[index] : 0; }

    void* unk08;
    uint32_t morphCount;    // 10
    uint32_t unk14;
    NiMorphTarget* morphs;  // 18
};

bool NiObject_RegisterStreamables(NiMorphData* data, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by NiMorphData) and RTTI. Registers the
// base object, then every morph target's frame name with the stream.
bool RegisterStreamables(NiMorphData* data, NiStream& stream)
{
    if (!NiObject_RegisterStreamables(data, stream)) {
        return false;
    }
    for (uint32_t i = 0; i < data->morphCount; ++i) {
        stream.RegisterFixedString(data->GetMorph(i)->frameName);
    }
    return true;
}
}   // namespace ns_NiMorphData_RegisterStreamables

// @f4 0x141c3f890
namespace ns_NiMorphData_SaveBinary {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(const void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream {
public:
    uint64_t unk000[116];
    StreamWriter* writer;     // 0x3a0
};

static inline void WriteBytes(Stream* stream, const void* buffer, uint64_t size)
{
    StreamWriter* w = stream->writer;
    w->field08 += w->unk30(buffer, size);
}

static inline void WriteByte(Stream* stream, uint8_t value)
{
    WriteBytes(stream, &value, 1);
}

struct Target {
    void* values;
    uint8_t field08[0x18];
};

struct Object {
    uint8_t field00[0x10];
    uint32_t count;             // 0x10
    uint32_t valueCount;        // 0x14
    Target* targets;  // 0x18
    uint8_t flag;               // 0x20
};

void NiObject_SaveBinary(Object* self, Stream* stream);
void NiStream_SaveFixedString(Stream* stream, void* data);

void NiMorphData_SaveBinary(Object* self, Stream* stream)
{
    NiObject_SaveBinary(self, stream);
    WriteBytes(stream, &self->count, 4);
    WriteBytes(stream, &self->valueCount, 4);
    WriteByte(stream, self->flag);
    for (uint32_t i = 0; i < self->count; ++i) {
        Target* target = &self->targets[i];
        uint32_t n = self->valueCount;
        NiStream_SaveFixedString(stream, target->field08);
        if (n != 0)
            WriteBytes(stream, target->values, n * 12);
    }
}
}   // namespace ns_NiMorphData_SaveBinary

// @f4 0x141c3f990
namespace ns_NiMorphData_IsEqual {
// src: PC_PDB_2019 0x141c3f990
// NiMorphData equality: the object base state, the target count, the vertex
// count per target and the relative-target flag must all match, and every morph
// target must compare equal over its vertex block.


// Base of every game object: a vtable pointer plus the reference counter.
class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiRefCount;   // 0x08
    unsigned int m_uiUnknown;    // 0x0c
};

class NiMorphData : public NiObject
{
public:
    // One morph target: the per-vertex block it holds, compared vertex by
    // vertex against the matching target of the other object.
    class MorphTarget
    {
    public:
        bool IsEqual(MorphTarget* pkTarget, unsigned int uiNumVerts);

        float* m_pfVertices;    // 0x00
        float* m_pfNormals;     // 0x08
        float* m_pfBinormals;   // 0x10
        float* m_pfTangents;    // 0x18
    };

    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiNumTargets;         // 0x10: number of morph targets
    unsigned int m_uiNumVertsPerTarget;  // 0x14: vertices in each target
    MorphTarget* m_aMorphTargets;        // 0x18: the array of targets
    bool m_bRelativeTargets;             // 0x20: offsets are relative, not absolute
};

bool NiMorphData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiMorphData* pkOther = (NiMorphData*)pkObject;

    // The shape is compared first: the targets are only compared one by one when
    // the two objects hold the same number of targets and vertices and agree on how
    // the offsets are stored.
    if (m_uiNumTargets != pkOther->m_uiNumTargets
        || m_uiNumVertsPerTarget != pkOther->m_uiNumVertsPerTarget
        || m_bRelativeTargets != pkOther->m_bRelativeTargets)
    {
        return false;
    }

    // The counts are taken once, for the bounds of the loop below.
    unsigned int uiNumTargets = m_uiNumTargets;
    unsigned int uiOtherNumTargets = pkOther->m_uiNumTargets;
    unsigned int uiNumVerts = m_uiNumVertsPerTarget;

    // Each side is bounded by its own target count; an index past either end
    // contributes no target rather than a read outside the array.
    for (unsigned int i = 0; i < uiNumTargets; i++)
    {
        MorphTarget* pkThat =
            (i < uiOtherNumTargets) ? &pkOther->m_aMorphTargets[i] : 0;
        MorphTarget* pkThis = (i < uiNumTargets) ? &m_aMorphTargets[i] : 0;
        if (!pkThis->IsEqual(pkThat, uiNumVerts))
            return false;
    }

    return true;
}
}   // namespace ns_NiMorphData_IsEqual

// @f4 0x141c3fa50
namespace ns_NiMorphData_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class MorphTarget;

class NiObject : public NiObject_ctor_ {};

class NiMorphData : public NiObject
{
public:
    NiMorphData() throw() : m_uiNumTargets(0), m_uiNumVertsPerTarget(0), m_aMorphTargets(0), m_bRelativeTargets(false) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t m_uiNumTargets;            // 0x10
    uint32_t m_uiNumVertsPerTarget;     // 0x14
    MorphTarget* m_aMorphTargets;       // 0x18
    bool m_bRelativeTargets;            // 0x20
};

// src: PC_PDB_2019 0x141c3fa50
NiObject* NiMorphData::CreateObject()
{
    ScopedMemoryContext context(0x74);
    return new NiMorphData;
}
}   // namespace ns_NiMorphData_CreateObject

// @f4 0x141c3fb10
namespace ns_NiMorphData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
extern void* NiMorphData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiMorphData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiMorphData_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_NiMorphData_ctor

// @f4 0x141c3fb50
namespace ns_NiMorphData_dtor {
extern "C" void* NiMorphData_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void NiMorphData_MorphTarget_vector_deleting_dtor(void* ptr, int mode);
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiMorphData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void NiMorphData_dtor(NiMorphData* self)
{
    self->vtable = &NiMorphData_vftable;
    void* p = self->unk18;
    if (p != nullptr) {
        NiMorphData_MorphTarget_vector_deleting_dtor(p, 3);
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiMorphData_dtor

// @f4 0x141c3fba0
namespace ns_NiMorphData_MorphTarget_ctor {
struct Member8
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8 k8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};
void BSFixedString_ctor_void(void* apThis);

Object* NiMorphData_MorphTarget_ctor(Object* apThis)
{
	apThis->u0 = 0;
	BSFixedString_ctor_void(&apThis->k8);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_NiMorphData_MorphTarget_ctor

// @f4 0x141c3fbe0
namespace ns_NiMorphData_MorphTarget_dtor {
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;

extern "C" long _InterlockedDecrement(volatile long* value);

extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* block, int flags);
extern "C" void BSFixedString_dtor(void* name);

struct NiInterpolator {
    virtual void dtr_NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // 0x08
};

struct MorphTarget {
    void* m_aTargetVerts;                  // 0x00
    char m_kName[8];                       // 0x08 BSFixedString
    float m_fLegacyWeight;                 // 0x10
    char m_pad14[4];                       // 0x14
    NiInterpolator* m_spLegacyInterpolator; // 0x18
};

void NiMorphData_MorphTarget_dtor(MorphTarget* self) // src: PDB 1.10.155 NiMorphData::MorphTarget::~MorphTarget
{
    void* targetVerts = self->m_aTargetVerts;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, targetVerts, 0);

    NiInterpolator* interpolator = self->m_spLegacyInterpolator;
    if (interpolator != nullptr) {
        const unsigned int newRefCount = _InterlockedDecrement(&interpolator->m_uiRefCount);
        if (newRefCount == 0)
            interpolator->DeleteThis();
    }

    BSFixedString_dtor(&self->m_kName);
}
}   // namespace ns_NiMorphData_MorphTarget_dtor

// @f4 0x141c3fc50
namespace ns_NiMorphData_MorphTarget_ReplaceTargetVerts {
// The engine's allocator state and its manager singleton state.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// Prepares the allocator for the current thread.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
// Returns the old pointer to the allocator.  src: reasoned name
extern "C" void MemoryManager_Deallocate(void* manager, void* pointer, bool noFree);

// Replaces the pointer held in the slot, releasing the previous one.
// src: reasoned name
void AssignPointer(void** slot, void* value)
{
    void* old = *slot;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);

    *slot = value;
}
}   // namespace ns_NiMorphData_MorphTarget_ReplaceTargetVerts

// @f4 0x141c3fcd0
namespace ns_NiMorphData_MorphTarget_LoadBinary {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Three floats, allocated from the game heap.
struct NiMorphData_MorphTarget_LoadBinary_Point
{
    float x, y, z;
    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};

// The raw stream under a load stream: its read function and running position.
class NiMorphData_MorphTarget_LoadBinary_RawStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual uint64_t Read(void* buffer, uint64_t size); // 0x28

    uint64_t position; // 0x08
};

struct NiMorphData_MorphTarget_LoadBinary_Stream
{
    void NiStream_LoadFixedString(void* value); // reads one value

    uint8_t                  unk000[0x398];
    NiMorphData_MorphTarget_LoadBinary_RawStream* raw; // 0x398

    void ReadBytes(void* buffer, uint64_t size)
    {
        NiMorphData_MorphTarget_LoadBinary_RawStream* r = raw;
        r->position += r->Read(buffer, size);
    }
};

// Reasoned: a block of points loaded from a stream, with one header value read first.
struct NiMorphData_MorphTarget_LoadBinary_Points
{
    NiMorphData_MorphTarget_LoadBinary_Point* points; // 0x00
    uint8_t              header[8]; // 0x08

    void NiMorphData_MorphTarget_LoadBinary(NiMorphData_MorphTarget_LoadBinary_Stream* stream, uint32_t count);
};

void NiMorphData_MorphTarget_LoadBinary_Points::NiMorphData_MorphTarget_LoadBinary(NiMorphData_MorphTarget_LoadBinary_Stream* stream, uint32_t count)
{
    stream->NiStream_LoadFixedString(header);
    points = new NiMorphData_MorphTarget_LoadBinary_Point[count];
    stream->ReadBytes(points, (count * 3) * sizeof(float));
}
}   // namespace ns_NiMorphData_MorphTarget_LoadBinary

// @f4 0x141c3fd80
namespace ns_NiMorphData_MorphTarget_SaveBinary {
// Binary input stream; Read returns the number of bytes read.
class InputStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t position;                                // 0x08
};

struct LoadStream
{
    char pad000[0x3A0];
    InputStream* input;                     // 0x3A0

    void ReadArray(void* buffer, uint32_t size)
    {
        InputStream* stream = input;
        stream->position += stream->Read(buffer, size);
    }
};

void NiStream_SaveFixedString(LoadStream* stream, void* value);

struct PointBlock
{
    void NiMorphData_MorphTarget_SaveBinary(LoadStream* stream, uint32_t count);

    NiPoint3* points;       // 0x00
    char value08[0x8];      // 0x08
};

// Loads the 0x08 value, then count points into the buffer.
void PointBlock::NiMorphData_MorphTarget_SaveBinary(LoadStream* stream, uint32_t count)
{
    NiStream_SaveFixedString(stream, value08);
    if (count)
        stream->ReadArray(points, count * sizeof(NiPoint3));
}
}   // namespace ns_NiMorphData_MorphTarget_SaveBinary

// @f4 0x141c3fec0
namespace ns_NiMorphData_ReplaceTargets {
extern "C" void NiMorphData_MorphTarget_vector_deleting_dtor(void* self, int mode);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t field10;
    uint32_t field14;
    void* field18;
};

extern "C" void NiMorphData_ReplaceTargets(Cls* self, void* ptr, uint32_t a, uint32_t b)
{
    void* old = self->field18;
    if (old != nullptr) {
        NiMorphData_MorphTarget_vector_deleting_dtor(old, 3);
    }
    self->field18 = ptr;
    self->field10 = a;
    self->field14 = b;
}
}   // namespace ns_NiMorphData_ReplaceTargets

// @f4 0x141c40060
namespace ns_CreateNS_NiMorphData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiMorphData_CreateObject();

void CreateNS_NiMorphData_Create(void)
{
    NiMorphData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiMorphData_Create

// @f4 0x141c40070
namespace ns_NiMorphData_MorphTarget_vector_deleting_dtor {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern "C" void MemoryManager_Deallocate(__int64, __int64, int);
extern "C" void MemoryManager_UpdateInitState(__int64, __int64);
extern "C" void BSFixedString_dtor(__int64);
extern "C" void NiMorphData_MorphTarget_dtor();

__int64 NiMorphData_MorphTarget_vector_deleting_dtor(__int64 a0, int a1)
{
    unsigned int v1006;
    __int64 v1007;
    int count;
    __int64 offset;
    __int64 v1010;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1031;
    unsigned int v1032;
    __int64 v1033;
    __int64 v1047;
    __int64 v1048;
    __int64 v1062;
    __int64 v1078;
    __int64 v1079;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1095;
    __int64 v1109;
    __int64 v1126;
    __int64 v1127;
    __int64 v1141;
    unsigned int v1142;
    __int64 v1143;
    __int64 v1157;
    unsigned char t1;
    __int64 t11;
    int t13;
    unsigned char t18;
    unsigned char t26;
    v1006 = (unsigned int)((unsigned int)(a1));
    v1007 = (__int64)((__int64)(a0));
    t1 = (unsigned char)((unsigned char)(a1) & (unsigned char)2);
    if (t1 != (unsigned char)0) {
        count = *(int*)((char*)((__int64)(a0)) - 8);
        offset = (__int64)(count);
        v1010 = (__int64)((__int64)(a0) + (__int64)(-8));
        offset = (__int64)((__int64)(offset << (unsigned char)5) + (__int64)8);
        if (--count >= (int)0) {
            v1014 = (__int64)(v1007 + offset);
            do {
                v1015 = (__int64)(*(__int64*)((char*)(v1014) - 40));
                v1014 = (__int64)(v1014 - (__int64)32);
                if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                    v1016 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                    v1017 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                    MemoryManager_UpdateInitState((__int64)(v1017), (__int64)(v1016));
                }
                v1031 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                v1032 = (unsigned int)((unsigned int)0);
                v1033 = (__int64)(v1015);
                MemoryManager_Deallocate((__int64)(v1031), (__int64)(v1033), (int)((int)(v1032)));
                v1047 = (__int64)(*(__int64*)((char*)(v1014) + 16));
                if (v1047 != (__int64)0) {
                    t11 = (__int64)((__int64)&*(int*)((char*)(v1047) + 8));
                    t13 = (int)_InterlockedDecrement((long*)(t11));
                    if (t13 == (int)0) {
                        v1048 = (__int64)(*(__int64*)((char*)(v1047)));
                        ((vc0*)(v1047))->s1();
                    }
                }
                v1062 = (__int64)(v1014);
                BSFixedString_dtor((__int64)(v1062));
            } while (--count >= (int)0);
        }
        t18 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
        if (t18 != (unsigned char)0) {
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1078 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1079 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1079), (__int64)(v1078));
            }
            v1093 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1094 = (unsigned int)((unsigned int)0);
            v1095 = (__int64)(v1010);
            MemoryManager_Deallocate((__int64)(v1093), (__int64)(v1095), (int)((int)(v1094)));
        }
        v1109 = (__int64)(v1010);
        return (__int64)(v1109);
    }
    NiMorphData_MorphTarget_dtor();
    t26 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
    if (t26 != (unsigned char)0) {
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1126 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1127 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1127), (__int64)(v1126));
        }
        v1141 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1142 = (unsigned int)((unsigned int)0);
        v1143 = (__int64)(v1007);
        MemoryManager_Deallocate((__int64)(v1141), (__int64)(v1143), (int)((int)(v1142)));
    }
    v1157 = (__int64)(v1007);
    return (__int64)(v1157);
}
}   // namespace ns_NiMorphData_MorphTarget_vector_deleting_dtor

// @f4 0x141c401a0
namespace ns_NiMorphData_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiMorphData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiMorphData_MorphTarget_vector_deleting_dtor(void*, int);

void* NiMorphData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiMorphData_vftable;
    if (apArg1->m18 != 0)
    {
        NiMorphData_MorphTarget_vector_deleting_dtor(apArg1->m18, 3);
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NiMorphData_scalar_deleting_dtor

// @f4 0x141c40220
namespace ns_NiMorphData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiMorphData_ms_RTTI;

class NiMorphData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMorphData::GetRTTI() const
{
    return &NiMorphData_ms_RTTI;
}
}   // namespace ns_NiMorphData_GetRTTI

// @f4 0x141c40230
namespace ns_NiMorphData_GetTarget {
struct Record
{
    uint8_t storage[32];
};

struct RecordArray
{
    const void* dispatch;
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    Record* records;

    Record* NiMorphData_GetTarget(uint32_t index) const;
};

Record* RecordArray::NiMorphData_GetTarget(uint32_t index) const
{
    if (index < count)
        return records + index;
    return 0;
}
}   // namespace ns_NiMorphData_GetTarget

// @f4 0x141c40250
namespace ns_NiMorphData_MorphTarget_GetTargetVert {
struct Triple_141c40250
{
    uint32_t a, b, c;
};

struct TripleArray_141c40250
{
    uint32_t* data;
};

Triple_141c40250* NiMorphData_MorphTarget_GetTargetVert(TripleArray_141c40250* array, Triple_141c40250* out, uint32_t index)
{
    uint64_t i = (uint64_t)index * 3;
    uint32_t* d = array->data;
    out->a = d[i];
    out->b = d[i + 1];
    out->c = d[i + 2];
    return out;
}
}   // namespace ns_NiMorphData_MorphTarget_GetTargetVert

// @f4 0x141c40280
namespace ns_NiMorphData_MorphTarget_GetTargetVerts {
__int64 NiMorphData_MorphTarget_GetTargetVerts(const __int64* value)
{
    return *value;
}
}   // namespace ns_NiMorphData_MorphTarget_GetTargetVerts

// @f4 0x141c40290
namespace ns_NiMorphData_SetRelativeTargets {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
};
void NiMorphData_SetRelativeTargets(UnknownRecord* record, unsigned char value)
{
    record->unk20 = value;
}
}   // namespace ns_NiMorphData_SetRelativeTargets

// @f4 0x142af1ab0
namespace ns_init_NiMorphData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiMorphData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMorphData type by name.  src: STRING "NiMorphData"
void init_NiMorphData_ms_RTTI()
{
    NiRTTI_ctor(&NiMorphData_ms_RTTI, "NiMorphData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiMorphData_ms_RTTI
