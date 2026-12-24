// Functions of Havok/common/serialize/typemanager/hkTypeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141935b30
namespace ns_hkTypeManager_Type_findTerminal {
struct hkTypeManager
{
    enum SubType : int
    {
        SUB_TYPE_INVALID = 0x0,
        SUB_TYPE_VOID = 0x1,
        SUB_TYPE_BYTE = 0x2,
        SUB_TYPE_REAL = 0x3,
        SUB_TYPE_INT = 0x4,
        SUB_TYPE_CSTRING = 0x5,
        SUB_TYPE_CLASS = 0x6,
        SUB_TYPE_POINTER = 0x7,
        SUB_TYPE_ARRAY = 0x8,
        SUB_TYPE_TUPLE = 0x9,
        SUB_TYPE_COUNT_OF = 0xA,
    };

    struct Type
    {
        SubType m_subType;  // offset 0
        Type* m_parent;     // offset 8
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // offset 16

        Type* findTerminal();
    };
};

// Returns the last type in the parent chain (the terminal ancestor).
hkTypeManager::Type* hkTypeManager::Type::findTerminal()  // src: PC_PDB_2019 0x141935b30
{
    Type* terminal = this;
    for (Type* parent = m_parent; parent != nullptr; parent = parent->m_parent)
        terminal = parent;
    return terminal;
}
}   // namespace ns_hkTypeManager_Type_findTerminal

// @f4 0x141935b60
namespace ns_hkTypeManager_Type_getTupleSize {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    int m10; // +0x10
};


int hkTypeManager_Type_getTupleSize(Object* apArg1)
{
    if (apArg1->m0 == 9)
    {
        return apArg1->m10;
    }
    return -1;
}
}   // namespace ns_hkTypeManager_Type_getTupleSize

// @f4 0x141935b80
namespace ns_hkTypeManager_Type_getTypeName {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
};


void* hkTypeManager_Type_getTypeName(Object* apArg1)
{
    if (apArg1->m0 == 6)
    {
        return apArg1->m10;
    }
    return 0;
}
}   // namespace ns_hkTypeManager_Type_getTypeName

// @f4 0x141935ba0
namespace ns_hkTypeManager_Type_calcHash_void {
int hkTypeManager_Type_calcHash_hkTypeManager_Type();

int hkTypeManager_Type_calcHash_void()
{
    int result = hkTypeManager_Type_calcHash_hkTypeManager_Type();
    return (result == -1 ? 0x7af1f32a : result);
}
}   // namespace ns_hkTypeManager_Type_calcHash_void

// @f4 0x141935bc0
namespace ns_hkTypeManager_Type_asText_hkOstream {
void hkTypeManager_Type_asText_hkTypeManager_Type_hkOstream();

void hkTypeManager_Type_asText_hkOstream(void)
{
    hkTypeManager_Type_asText_hkTypeManager_Type_hkOstream();
    return;
}
}   // namespace ns_hkTypeManager_Type_asText_hkOstream

// @f4 0x141935cb0
namespace ns_hkTypeManager_Type_isEqual_hkTypeManager_Type {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void hkTypeManager_Type_isEqual_hkTypeManager_Type_hkTypeManager_Type(void*, void*, void*);

void* hkTypeManager_Type_isEqual_hkTypeManager_Type(void* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg3 == apArg1)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    hkTypeManager_Type_isEqual_hkTypeManager_Type_hkTypeManager_Type(apArg2, apArg1, apArg3);
    return apArg2;
}
}   // namespace ns_hkTypeManager_Type_isEqual_hkTypeManager_Type

// @f4 0x141935cf0
namespace ns_hkTypeManager_Type_asText_hkTypeManager_Type_hkOstream {
struct StringBuilder;

StringBuilder* hkOstream_operator_shl_hkOStream_2(StringBuilder* builder, const char* text);
StringBuilder* hkOstream_operator_shl_int(StringBuilder* builder, uint32_t value);

extern char string_11[];
extern char string_9[];
extern char string_7[];
extern char string_256[];
extern char string_1360[];
extern char string_1361[];

struct TypeNode {
    int32_t type;
    uint32_t unk04;
    TypeNode* next;
    uint32_t value;
};

const char* hkTypeManager_Type_getTypeName(TypeNode* node);

void hkTypeManager_Type_asText_hkTypeManager_Type_hkOstream(TypeNode* node, StringBuilder* builder)
{
    if (!node)
        return;

    do {
        switch (node->type) {
        case 0:
            hkOstream_operator_shl_hkOStream_2(builder, string_11);
            break;
        case 1:
            hkOstream_operator_shl_hkOStream_2(builder, "void");
            break;
        case 2:
            hkOstream_operator_shl_hkOStream_2(builder, "byte");
            break;
        case 3:
            hkOstream_operator_shl_hkOStream_2(builder, "real");
            break;
        case 4:
            hkOstream_operator_shl_hkOStream_2(builder, string_9);
            break;
        case 5:
            hkOstream_operator_shl_hkOStream_2(builder, "cstring");
            break;
        case 6: {
            const char* name = hkTypeManager_Type_getTypeName(node);
            if (name) {
                name = hkTypeManager_Type_getTypeName(node);
                hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkOStream_2(builder, "class "), name);
            } else {
                hkOstream_operator_shl_hkOStream_2(builder, "homogeneous/variant class");
            }
            break;
        }
        case 7:
            hkOstream_operator_shl_hkOStream_2(builder, string_7);
            break;
        case 8:
            hkOstream_operator_shl_hkOStream_2(builder, string_256);
            break;
        case 9:
            hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(builder, string_1360), node->value), string_1361);
            break;
        }
        node = node->next;
    } while (node);
}
}   // namespace ns_hkTypeManager_Type_asText_hkTypeManager_Type_hkOstream

// @f4 0x141935e60
namespace ns_hkTypeManager_Type_getTypePath {
struct EntryArray;

struct PtrArray {
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ListNode {
    uint64_t unk00;
    ListNode* next;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray*, uint32_t);

void hkTypeManager_Type_getTypePath(ListNode* node, PtrArray* array)
{
    array->unk08 = 0;
    while (node != 0) {
        if (array->unk08 == (array->unk0c & 0x3fffffff))
            hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(&hkContainerHeapAllocator_s_alloc), reinterpret_cast<EntryArray*>(array), 8);

        array->data[(int64_t)(int32_t)array->unk08] = node;
        array->unk08++;
        node = node->next;
    }
}
}   // namespace ns_hkTypeManager_Type_getTypePath

// @f4 0x141935ed0
namespace ns_hkTypeManager_Type_calcHash_hkTypeManager_Type {
struct ChainNode {
    uint32_t unk00;
    uint32_t unk04;
    ChainNode* next;
    uint32_t unk10;
};

uint32_t hkTypeManager_Type_calcHash_hkTypeManager_Type(ChainNode* node)
{
    uint32_t hash = 0;
    do
    {
        hash = _rotl(hash, 1);
        uint32_t kind = node->unk00;
        hash ^= kind * 0x9e3779b1u;
        switch (kind)
        {
        case 6:
            hash ^= (uint32_t)(uintptr_t)node;
            break;
        case 9:
            hash ^= node->unk10;
            break;
        }
        node = node->next;
    } while (node != 0);
    return hash;
}
}   // namespace ns_hkTypeManager_Type_calcHash_hkTypeManager_Type

// @f4 0x141935f20
namespace ns_hkTypeManager_Type_equals {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkTypeManager_Type_equals(Object* apArg1, Object3* apArg2, Object2* apArg3)
{
    if (apArg1->m0 == apArg3->m0 && (void*)apArg1->m8 == (void*)apArg3->m8)
    {
        if (apArg1->m0 != 6)
        {
            if (apArg1->m0 != 9)
            {
                apArg2->m0 = 1;
                return apArg2;
            }
            apArg2->m0 = (apArg1->m10 == apArg3->m10);
            return apArg2;
        }
        apArg2->m0 = ((void*)(*(void**)&apArg1->m10) == (void*)(*(void**)&apArg3->m10));
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkTypeManager_Type_equals

// @f4 0x141935f80
namespace ns_hkTypeManager_Type_isEqual_hkTypeManager_Type_hkTypeManager_Type {
// hkTypeManager::Type::_isEqual
// src: PC_PDB_2019 0x141935f80

class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type {
        SubType m_subType;  // 00
        Type* m_parent;     // 08

    protected:
        static hkBool __cdecl _isEqual(const Type* a, const Type* b);
    };
};

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

hkBool hkTypeManager::Type::_isEqual(const Type* a, const Type* b)
{
    while (a && b) {
        if (a->m_subType != b->m_subType) {
            return false;
        }
        switch (a->m_subType) {
        case SUB_TYPE_CLASS: {
            const char* nameA = hkTypeManager_Type_getTypeName(a);
            const char* nameB = hkTypeManager_Type_getTypeName(b);
            if (nameA == 0 || nameB == 0) {
                return true;
            }
            if (hkString::strCmp(nameA, nameB) != 0) {
                return false;
            }
            break;
        }
        case SUB_TYPE_TUPLE: {
            if (hkTypeManager_Type_getTupleSize(a) != hkTypeManager_Type_getTupleSize(b)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
        a = a->m_parent;
        b = b->m_parent;
    }
    return a == 0 && b == 0;
}
}   // namespace ns_hkTypeManager_Type_isEqual_hkTypeManager_Type_hkTypeManager_Type
