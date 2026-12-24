// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x1405c2740
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_lambda_7ea81543_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const char string_407[];
struct VertexBlend;
struct NoOpPreviousValueFunctor {};
extern const NiPoint3 NiPoint3_UNIT_ALL;
extern char BSTScatterTableKernel_deadbeef_79;
extern const char* BSFixedString_QString(const BSFixedString*);
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned&, uint64_t, unsigned);
extern void lambda_ded00be0_operator_call(VertexBlend*, const BSFixedString&, const NiPoint3*);
extern void* AllocateDefaultAlignedBytes(size_t);

struct VertexEntry {
    BSFixedString key;
    const NiPoint3* value;
    VertexEntry* next;
};
template <class Entry> struct ScatterKernel {
    unsigned state, capacity, freeCount, freeOffset;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
struct VertexMap {
    void* traits;
    ScatterKernel<VertexEntry> kernel;
    __forceinline bool Get(const BSFixedString& key, const NiPoint3*& value) const {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        VertexEntry* found = 0;
        if (kernel.entries) {
            VertexEntry* entry = kernel.entries + (hash & (kernel.capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != kernel.sentinel);
            }
        }
        const bool valid = found != 0;
        if (valid)
            value = found->value;
        return valid;
    }
};
struct PositionEntry {
    BSFixedString key;
    NiPoint3 value;
    PositionEntry* next;
};
struct PositionKernel : ScatterKernel<PositionEntry> {
    void SetAt(const BSFixedString& key, const NiPoint3& position);
};
extern bool BSTScatterTableKernel_SetAt_TESObjectARMA(PositionKernel*, PositionEntry*, unsigned, const BSFixedString&, const NiPoint3&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_TESObjectARMA(PositionKernel*);
__forceinline void PositionKernel::SetAt(const BSFixedString& key, const NiPoint3& position) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<uint64_t>(key.pData), 0);
    const unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_TESObjectARMA(this, entries, hash, key, position, handler))
        BSTScatterTableBase_Rehash_TESObjectARMA(this);
}

struct PositionMap {
    void* traits;
    PositionKernel kernel;
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PositionMap() {
        kernel.capacity = 0;
        kernel.freeCount = 0;
        kernel.freeOffset = 0;
        kernel.sentinel = reinterpret_cast<PositionEntry*>(&BSTScatterTableKernel_deadbeef_79);
        kernel.entries = 0;
    }

};
struct lambda_7ea81543200614987cce10756ce56dcb {
    VertexMap*& vertices;
    VertexBlend& blend;
    NiPoint3& position;
    PositionMap*& positions;
    unsigned operator()(NiAVObject* apObj) const;
};

// src: PC_PDB_2019 0x1405c2740
unsigned lambda_7ea81543200614987cce10756ce56dcb::operator()(NiAVObject* apObj) const {
    if (apObj) {
        const char* cname = BSFixedString_QString(&apObj->m_kName);
        if (cname) {
            size_t length = strlen(cname);
            if (length > 5 && !_stricmp(cname + length - 5, string_407)) {
                BSFixedString name;
                BSFixedString_ctor_char(&name, cname);
                const NiPoint3* value;
                if (vertices->Get(name, value)) {
                    lambda_ded00be0_operator_call(&blend, name, value);
                    if (position != NiPoint3_UNIT_ALL) {
                        if (!positions)
                            positions = new PositionMap;
                        positions->kernel.SetAt(name, position);
                    }
                }
                BSFixedString_dtor(&name);
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_7ea81543_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
