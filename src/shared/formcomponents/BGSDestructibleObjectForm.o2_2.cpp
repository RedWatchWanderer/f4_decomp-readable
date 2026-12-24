// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x14013f040
namespace ns_BGSDestructibleObjectForm_RemoveData {
struct MemoryManager;
struct OwnedRecord;

struct RecordOwner
{
    const void* dispatch;
    OwnedRecord* record;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void DestructibleObjectData_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeRecordMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BGSDestructibleObjectForm_RemoveData(RecordOwner* owner)
{
    OwnedRecord* record = owner->record;
    if (record)
    {
        DestructibleObjectData_dtor(record);
        FreeRecordMemory(record);
    }
    owner->record = 0;
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveData

// @f4 0x14013f0e0
namespace ns_NiTMapBase_SetAt_BGSDestructibleObjectForm {
struct Key {
    uint32_t id;
    Key(const Key& other) : id(other.id) {}
};

struct Node {
    Node* next;
    Key key;
    uint32_t value;
};

struct HashMapBase {
    virtual void Vfunc0();
    virtual uint32_t Hash(Key key);
    virtual bool Equals(Key a, Key b);
    virtual void ConstructNode(Node* node, Key key, uint32_t value);
    virtual void Vfunc4();
    virtual Node* AllocateNode();

    void Insert(const Key* key, uint32_t value);

    char pad[8];
    Node** buckets;
    uint32_t count;
};

void HashMapBase::Insert(const Key* key, uint32_t value)
{
    uint32_t hash = Hash(*key);
    Node* node = buckets[hash];
    while (node) {
        if (Equals(*key, node->key)) {
            node->value = value;
            return;
        }
        node = node->next;
    }
    Node* fresh = AllocateNode();
    ConstructNode(fresh, *key, value);
    fresh->next = buckets[hash];
    buckets[hash] = fresh;
    ++count;
}
}   // namespace ns_NiTMapBase_SetAt_BGSDestructibleObjectForm

// @f4 0x14013f240
namespace ns_NiTMapBase_SetValue_BGSDestructibleObjectForm {
// A 32-bit id (copied by its own constructor).
struct NiTMapBase_SetValue_BGSDestructibleObjectForm_Id
{
    NiTMapBase_SetValue_BGSDestructibleObjectForm_Id& operator=(const NiTMapBase_SetValue_BGSDestructibleObjectForm_Id& o) { value = o.value; return *this; }
    uint32_t value;
};

struct NiTMapBase_SetValue_BGSDestructibleObjectForm_Pair
{
    uint64_t unk00;
    NiTMapBase_SetValue_BGSDestructibleObjectForm_Id first; // 0x08
    uint32_t second; // 0x0c
};

// Reasoned: a setter that does not use its own state.
struct NiTMapBase_SetValue_BGSDestructibleObjectForm_Writer
{
    void NiTMapBase_SetValue_BGSDestructibleObjectForm(NiTMapBase_SetValue_BGSDestructibleObjectForm_Pair* pair, const NiTMapBase_SetValue_BGSDestructibleObjectForm_Id& first, uint32_t second);
};

void NiTMapBase_SetValue_BGSDestructibleObjectForm_Writer::NiTMapBase_SetValue_BGSDestructibleObjectForm(NiTMapBase_SetValue_BGSDestructibleObjectForm_Pair* pair, const NiTMapBase_SetValue_BGSDestructibleObjectForm_Id& first, uint32_t second)
{
    pair->first = first;
    pair->second = second;
}
}   // namespace ns_NiTMapBase_SetValue_BGSDestructibleObjectForm

// @f4 0x14013f250
namespace ns_Explosion_SetWeaponSource {
struct Object;

struct Object
{
    uint8_t pad0[0x5b0];
    unsigned char m8; // +0x8
};

void BGSObjectInstance_operator_assign(void*);

void Explosion_SetWeaponSource(Object* apArg1)
{
    BGSObjectInstance_operator_assign(&apArg1->m8);
}
}   // namespace ns_Explosion_SetWeaponSource

// @f4 0x14013f260
#pragma push_macro("NDEBUG")
namespace ns_NiMatrix3_Transpose_void {
#define NDEBUG

extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    explicit NiMatrix3(const DirectX::XMMATRIX& input)
    {
        _mm_store_ps(m_pEntry[0].m_pt, input.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, input.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, input.r[2]);
    }
    NiMatrix3 Transpose() const;
};

// src: PC_PDB_2019 0x14013f260
NiMatrix3 NiMatrix3::Transpose() const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    return NiMatrix3(DirectX::XMMATRIX(
        _mm_shuffle_ps(lowXY, lowZW, 0x88),
        _mm_shuffle_ps(lowXY, lowZW, 0xdd),
        _mm_shuffle_ps(highXY, highZW, 0x88),
        identity));
}
}   // namespace ns_NiMatrix3_Transpose_void
#pragma pop_macro("NDEBUG")

// @f4 0x14013f2c0
namespace ns_NiMatrix3_Transpose_NiMatrix3 {
extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    NiMatrix3& Transpose(NiMatrix3& arTrans) const;
};

// src: PC_PDB_2019 0x14013f2c0
NiMatrix3& NiMatrix3::Transpose(NiMatrix3& arTrans) const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    _mm_store_ps(arTrans.m_pEntry[0].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0x88));
    _mm_store_ps(arTrans.m_pEntry[1].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0xdd));
    _mm_store_ps(arTrans.m_pEntry[2].m_pt, _mm_shuffle_ps(highXY, highZW, 0x88));
    return arTrans;
}
}   // namespace ns_NiMatrix3_Transpose_NiMatrix3
