// Functions of Havok/behavior/behavior/generator/modifier/hkbModifierGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x141eef6c0
namespace ns_hkbModifierGenerator_ctor_hkbModifier_hkbGenerator {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0x27];
    void* m78;
    uint8_t pad80[0x8];
    void* m88;
    void* m90;
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbModifierGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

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

void* hkbModifierGenerator_ctor_hkbModifier_hkbGenerator(Object* apArg1, void* apArg2, void* apArg3)
{
    hkbNode_ctor_hkbNodeType(apArg1, 6);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = hkbModifierGenerator_vftable;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m88 = apArg2;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    (&apArg1->m90)[0] = apArg3;
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace ns_hkbModifierGenerator_ctor_hkbModifier_hkbGenerator

// @f4 0x141eef790
namespace ns_hkbModifierGenerator_ctor_hkbModifierGenerator {
class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }
};

class hkbNode_ctor_hkbNode_
{
public:
    hkbNode_ctor_hkbNode_(const hkbNode_ctor_hkbNode_& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    uint64_t m_flags;               // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_ctor_void_
{
public:
    hkbGeneratorPartitionInfo_ctor_void_() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkbNode_
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_ctor_hkbNode_(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_ctor_void_ m_partitionInfo;    // 0x50
};

template <class T>
struct hkRefPtr
{
    hkRefPtr(const hkRefPtr& o) throw()
    {
        if (o.m_pntr)
            o.m_pntr->addReference();
        m_pntr = o.m_pntr;
    }
    T* m_pntr;
};

// src: RTTI.
class hkbModifierGenerator : public hkbGenerator
{
public:
    hkbModifierGenerator(const hkbModifierGenerator& modGen) throw();
    virtual void Update();

    hkRefPtr<hkReferencedObject> m_modifier;   // 0x88
    hkRefPtr<hkReferencedObject> m_generator;  // 0x90
};

// src: PC_PDB_2019 0x141eef790
hkbModifierGenerator::hkbModifierGenerator(const hkbModifierGenerator& modGen) throw()
    : hkbGenerator(modGen), m_modifier(modGen.m_modifier), m_generator(modGen.m_generator)
{
    m_flags |= 1;
}
}   // namespace ns_hkbModifierGenerator_ctor_hkbModifierGenerator

// @f4 0x141eef870
namespace ns_hkbModifierGenerator_dtor {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x80];
    void* m88;
    void* m90;
};

extern unsigned char hkbModifierGenerator_vftable[];
void hkbGenerator_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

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

void hkbModifierGenerator_dtor(Object* apArg1)
{
    apArg1->m0 = hkbModifierGenerator_vftable;
    if ((&apArg1->m90)[0] != 0)
    {
        HkRemoveReference((&apArg1->m90)[0]);
    }
    apArg1->m90 = 0;
    if ((&apArg1->m88)[0] != 0)
    {
        HkRemoveReference((&apArg1->m88)[0]);
    }
    apArg1->m88 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbModifierGenerator_dtor

// @f4 0x141eef940
namespace ns_hkbModifierGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbModifier : public hkbNode {
  char m_modifierState[0x38];
};
class hkbModifierGenerator : public hkbGenerator {
public:
  hkbGenerator *m_generator;
  hkbModifier *m_modifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eef940
void hkbModifierGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_modifier) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_modifier;
    if (flags & 1)
      childrenInfo.m_childInfos[0].m_syncToParent = true;
  }
  if (!(flags & 4) && m_generator) {
    int index = childrenInfo.m_childInfos.getSize();
    childrenInfo.m_childInfos.setSize(index + 1);
    childrenInfo.m_childInfos[index].m_node = m_generator;
    if (flags & 1)
      childrenInfo.m_childInfos[index].m_syncToParent = false;
  }
}
}   // namespace ns_hkbModifierGenerator_getChildren

// @f4 0x141eefb00
namespace ns_hkbModifierGenerator_isValid {
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbModifierGenerator_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x90) == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(argument3), (uint64_t)("You must specify a child generator."));
    return 0;
  }
  if (*(int64_t *)(argument1 + 0x88) == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(argument3), (uint64_t)("You must specify a child modifier."));
    return 0;
  }
  return 1;
}
}   // namespace ns_hkbModifierGenerator_isValid

// @f4 0x141eefb60
namespace ns_hkbModifierGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbModifierGenerator_ctor_hkbModifierGenerator(uint64_t, uint64_t);

void hkbModifierGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  hkbModifierGenerator_ctor_hkbModifierGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbModifierGenerator_cloneNode

// @f4 0x141eefbb0
namespace ns_hkbModifierGenerator_generate {
extern "C" unsigned int hkMonitorStream_m_instance;
extern "C" char string_92[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void hkbGeneratorOutputUtils_copyGeneratorOutput(const void* source, void* destination);
extern "C" void hkbModifierUtils_modify(const void* context, void* modifier, void* output, float delta);

struct TraceEntry
{
    const char* name;
    int cycles;
    uint8_t padc[0x4];
    uint8_t next;
};

struct TraceOwner
{
    uint8_t pad0[0x8];
    TraceEntry* current;
    uint8_t pad10[0x8];
    TraceEntry* end;
};

class hkbContext
{
};

class hkbGeneratorOutput
{
};

class hkbModifier
{
};

class hkbModifierGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** outputs,
        hkbGeneratorOutput& output, float delta) const;

private:
    uint8_t pad8[0x80];
    hkbModifier* modifier;
};

void hkbModifierGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** outputs,
    hkbGeneratorOutput& output, float delta) const
{
    TraceOwner* owner1 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    TraceEntry* entry1 = owner1->current;
    if (entry1 < owner1->end)
    {
        entry1->name = "TthkbModifierGenerator::generate";
        entry1->cycles = (int)__rdtsc();
        owner1->current = (TraceEntry*)&entry1->next;
    }

    if (static_cast<const hkbGeneratorOutput*>(&output) != *outputs)
    {
        TraceOwner* owner2 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry2 = owner2->current;
        if (entry2 < owner2->end)
        {
            entry2->name = "Ttcopy output";
            entry2->cycles = (int)__rdtsc();
            owner2->current = (TraceEntry*)&entry2->next;
        }

        hkbGeneratorOutputUtils_copyGeneratorOutput(*outputs, &output);

        TraceOwner* owner3 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry3 = owner3->current;
        if (entry3 < owner3->end)
        {
            entry3->name = string_92;
            entry3->cycles = (int)__rdtsc();
            owner3->current = (TraceEntry*)&entry3->next;
        }
    }

    if (modifier != nullptr)
    {
        TraceOwner* owner4 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry4 = owner4->current;
        if (entry4 < owner4->end)
        {
            entry4->name = "Ttcall modify";
            entry4->cycles = (int)__rdtsc();
            owner4->current = (TraceEntry*)&entry4->next;
        }

        hkbModifierUtils_modify(&context, modifier, &output, delta);

        TraceOwner* owner5 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry5 = owner5->current;
        if (entry5 < owner5->end)
        {
            entry5->name = string_92;
            entry5->cycles = (int)__rdtsc();
            owner5->current = (TraceEntry*)&entry5->next;
        }
    }

    TraceOwner* owner6 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    TraceEntry* entry6 = owner6->current;
    if (entry6 < owner6->end)
    {
        entry6->name = string_92;
        entry6->cycles = (int)__rdtsc();
        owner6->current = (TraceEntry*)&entry6->next;
    }
}
}   // namespace ns_hkbModifierGenerator_generate

// @f4 0x141eefd70
namespace ns_hkbModifierGenerator_updateSync {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object8* m8;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78;
    uint8_t pad80[0x8];
    void* m88;
    void* m90;
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(Object*, void*);
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x27];
    void* m78;
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e;
};

struct Object8
{
    uint8_t pad0[0x1ae];
    unsigned char m1ae;
};

extern int hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(int);
void* hkStringPtr_ctor_void(void*);
void* hkStringPtr_dtor(void*);
void* hkString_memCpy(void*, void*, int);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor_void(void*);

void hkbModifierGenerator_updateSync(Object3* apArg1, Object* apArg2)
{
    __int64 tmp;
    void* value;
    Object4* result;
    void* result2;
    void* value5;
    void* result3;
    Object7* value6;
    Object6* result4;
    void* result5;
    void* value16;
    void* value9;
    Object6* result6;
    void* result7;
    Object8* value12;
    unsigned char result8;
    void* result9;
    void* result10;

    value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    if (apArg1->m78 == 0)
    {
        result = (Object4*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2 = result->m58->vf1(0xa8);
        value5 = result2;
        if (result2 != 0)
        {
            result3 = hkbGeneratorSyncInfo_ctor_void(result2);
            value5 = result3;
        }
        apArg1->m78 = (Object7*)value5;
    }
    value6 = apArg1->m78;
    result4 = (Object6*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m90));
    result5 = hkString_memCpy(value6, result4->m78, 0xa8);
    value6->m8e = 0;
    value16 = apArg1;
    if (apArg1->m88 != 0)
    {
        value9 = apArg2->m8;
        if (apArg2->m8 == 0)
        {
            value9 = apArg2->m0->m80;
        }
        result6 = (Object6*)(hkbBehaviorGraph_getNodeClone(value9, apArg1->m88));
        if (result6->m50 != 0)
        {
            result7 = hkStringPtr_ctor_void(&tmp);
            value12 = apArg2->m8 ? apArg2->m8 : (Object8*)apArg2->m0->m80;
            if (value12->m1ae != 0)
            {
                result8 = result6->vf13(apArg2->m0, &tmp);
                if (result8 == 0)
                {
                    goto L_106;
                }
            }
            result9 = result6->vf25(apArg2, value6);
            L_106: ;
            result10 = hkStringPtr_dtor(&tmp);
        }
        value16 = result6;
    }
}
}   // namespace ns_hkbModifierGenerator_updateSync

// @f4 0x141eefea0
namespace ns_hkbModifierGenerator_computePartitionInfo {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    void* m88; // +0x88
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Object6* m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x50];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
};

struct Object5
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26(void*, Object5*);
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

struct Object7
{
    Object8* m0; // +0x0
    Object9* m8; // +0x8
};

struct Object8
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object9
{
    uint8_t pad0[0x1ae];
    unsigned char m1ae; // +0x1ae
};

void* hkStringPtr_ctor_void(void*, Object*, void*, void*);
void* hkStringPtr_dtor(void*);

void hkbModifierGenerator_computePartitionInfo(Object2* apArg1, Object* apArg2, Object7* apArg3)
{
    __int64 tmp;
    Object5* sub;
    Object4* value2;
    void* value9;
    Object6* value3;
    void* result;
    Object9* value5;
    unsigned char result2;
    void* result3;
    void* result4;
    sub = (Object5*)&apArg1->m50;
    value2 = apArg2->m0->m8;
    sub->m0 = apArg2->m0->m8->m50;
    sub->m4 = value2->m54;
    sub->m8 = value2->m58;
    sub->mc = value2->m5c;
    sub->m10 = value2->m60;
    sub->m14 = value2->m64;
    sub->m18 = value2->m68;
    sub->m1c = value2->m6c;
    sub->m20 = value2->m70;
    sub->m24 = value2->m74;
    if (apArg1->m88 != 0)
    {
        value9 = apArg2->m0->m20;
        if (apArg2->m0->m20->m50 != 0)
        {
            value3 = apArg2->m0->m20;
            result = hkStringPtr_ctor_void(&tmp, apArg2, apArg3, value2);
            value5 = apArg3->m8;
            if (apArg3->m8 == 0)
            {
                value5 = (Object9*)apArg3->m0->m80;
            }
            if (value5->m1ae != 0)
            {
                result2 = value3->vf13(apArg3->m0, &tmp);
                if (result2 == 0)
                {
                    goto L_c6;
                }
            }
            result3 = value3->vf26(apArg3, sub);
            L_c6: ;
            result4 = hkStringPtr_dtor(&tmp);
            value9 = value3;
        }
    }
}
}   // namespace ns_hkbModifierGenerator_computePartitionInfo

// @f4 0x141eeff90
namespace ns_hkbModifierGenerator_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbModifierGenerator_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbModifierGenerator_canRecycleOutput

// @f4 0x141eeffa0
namespace ns_hkbModifierGenerator_setModifier {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbModifier : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* mod);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141eeffa0
void hkbModifierGenerator::setModifier(hkbModifier* mod)
{
    m_modifier = mod;
}
}   // namespace ns_hkbModifierGenerator_setModifier

// @f4 0x141ef0030
namespace ns_hkbModifierGenerator_setGenerator {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbGenerator : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setGenerator(hkbGenerator* gen);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    hkRefPtr<hkbGenerator> m_generator;
};

// src: PC_PDB_2019 0x141ef0030
void hkbModifierGenerator::setGenerator(hkbGenerator* gen)
{
    m_generator = gen;
}
}   // namespace ns_hkbModifierGenerator_setGenerator

// @f4 0x141ef00c0
namespace ns_hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* object);
extern "C" void hkbGeneratorPartitionInfo_ctor_void(void* object);
extern "C" void* hkbGenerator_vftable;   // hkbGenerator vtable
extern "C" void* hkbModifierGenerator_vftable;   // hkbModifierGenerator vtable

class hkbModifierGenerator {
public:
    hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

    void* m_vtable;         // +0x00
    char m_pad1[0x30 - 8];  // +0x08 .. +0x2f
    unsigned __int64 m_flags; // +0x30
    char m_pad2[0x43 - 0x38]; // +0x38 .. +0x42
    unsigned char m_type;   // +0x43
    char m_pad3[0x50 - 0x44]; // +0x44 .. +0x4f
    char m_partitionInfo[8]; // +0x50
};

// src: PC_PDB_2019 0x141ef00c0
hkbModifierGenerator::hkbModifierGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this);
    m_vtable = &hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(m_partitionInfo);
    m_vtable = &hkbModifierGenerator_vftable;
    if (flag.m_finishing)
        m_type = 6;
    m_flags |= 1;
}
}   // namespace ns_hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef01b0
namespace ns_hkbModifierGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbModifierGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbModifierGenerator_operator_new

// @f4 0x141ef01e0
namespace ns_hkbModifierGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbModifierGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbModifierGenerator_operator_delete

// @f4 0x141ef0230
namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbModifier {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ef0230
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbModifier

// @f4 0x141ef02c0
namespace ns_hkbModifierGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbModifierGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifierGenerator_scalar_deleting_dtor
