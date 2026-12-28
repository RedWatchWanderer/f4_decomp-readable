// Functions of Havok/common/base/reflection/hkClass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>
#include <emmintrin.h>
#include "shared/hkObj.h"

// @f4 0x1414ff350
namespace ns_hkClass_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};

Object* hkClass_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, void*, unsigned int auiArg5, unsigned __int64 auiArg6, unsigned int auiArg7, unsigned __int64 auiArg8, unsigned int auiArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, unsigned int auiArg12, unsigned int auiArg13)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg5;
	apThis->u10 = (unsigned int)auiArg3;
	apThis->u18 = auiArg6;
	apThis->u20 = (unsigned int)auiArg7;
	apThis->u28 = auiArg8;
	apThis->u30 = (unsigned int)auiArg9;
	apThis->u38 = auiArg10;
	apThis->u40 = auiArg11;
	apThis->u48 = (unsigned int)auiArg12;
	apThis->u4c = (unsigned int)auiArg13;
	return apThis;
}
}   // namespace ns_hkClass_ctor

// @f4 0x1414ff3b0
namespace ns_hkClass_getName {
__int64 hkClass_getName(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkClass_getName

// @f4 0x1414ff3c0
namespace ns_hkClass_equals {
class hkClass;
const char* hkClass_getName(const hkClass* descriptor);
int hkString_strCmp(const char* left, const char* right);

class hkClass
{
public:
    bool equals(const hkClass* other) const;
};

bool hkClass::equals(const hkClass* other) const
{
    if (!other)
        return false;
    return (this == other ||
        hkString_strCmp(hkClass_getName(this), hkClass_getName(other)) == 0) ? 1 : 0;
}
}   // namespace ns_hkClass_equals

// @f4 0x1414ff420
namespace ns_hkClass_getParent {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* hkClass_getParent(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_hkClass_getParent

// @f4 0x1414ff430
namespace ns_hkClass_getParent_2 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* hkClass_getParent_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_hkClass_getParent_2

// @f4 0x1414ff440
namespace ns_hkClass_getInheritanceDepth {
struct Node
{
    void* pad00;
    Node* next;   // 0x08
};

int hkClass_getInheritanceDepth(Node* node)
{
    int count = 0;
    while (node)
    {
        node = node->next;
        ++count;
    }
    return count;
}
}   // namespace ns_hkClass_getInheritanceDepth

// @f4 0x1414ff470
namespace ns_hkClass_isSuperClass {
extern "C" void* hkClass_getName(void* self);
extern "C" int hkString_strCmp(void* a, void* b);
extern "C" void* hkClass_getParent(void* self);

extern "C" uint8_t* hkClass_isSuperClass(void* a, uint8_t* out, void* b)
{
    void* rbx = b;
    if (rbx != nullptr) {
        do {
            void* rdi = hkClass_getName(a);
            void* rax = hkClass_getName(rbx);
            if (hkString_strCmp(rax, rdi) == 0) {
                *out = 1;
                return out;
            }
            rbx = hkClass_getParent(rbx);
        } while (rbx != nullptr);
    }
    *out = 0;
    return out;
}
}   // namespace ns_hkClass_isSuperClass

// @f4 0x1414ff500
namespace ns_hkClass_getNumInterfaces {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x14
struct Node {
    void* unk00;            // 00
    Node* next;   // 08
    int unk10;              // 10
    int count;              // 14
};

// src: reasoned; sums the +0x14 counts of the node and every node after it. Name unknown.
int hkClass_getNumInterfaces(const Node* node)
{
    const Node* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace ns_hkClass_getNumInterfaces

// @f4 0x1414ff530
namespace ns_hkClass_getDeclaredInterface {
// src: reasoned; a stub that reports no value.
int hkClass_getDeclaredInterface()
{
    return 0;
}
}   // namespace ns_hkClass_getDeclaredInterface

// @f4 0x1414ff540
namespace ns_hkClass_getNumDeclaredInterfaces {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int hkClass_getNumDeclaredInterfaces(const UnknownRecord* record)
{
    return record->unk14;
}
}   // namespace ns_hkClass_getNumDeclaredInterfaces

// @f4 0x1414ff550
namespace ns_hkClass_getEnum {
// hkClass::getEnum - look up an enum by its index in the class hierarchy.
// Enum indices run from the most derived class down the parent chain, so the index is
// reduced by each class' declared-enum count until it lands inside one class' table.
// src: PC_PDB_2019 0x1414ff550

class hkClassEnum {
public:
    const char* m_name;
    const void* m_items;
    int m_numItems;
    void* m_attributes;
    unsigned int m_flags;
};

class hkClassMember;
class hkCustomAttributes;

class hkClass {
public:
    const char* m_name;
    const hkClass* m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
    const void* m_defaults;
    const hkCustomAttributes* m_attributes;
    unsigned int m_flags;
    int m_describedVersion;

    int getNumEnums() const;
    const hkClassEnum& getEnum(int enumIndex) const;
};

const hkClassEnum& hkClass::getEnum(int enumIndex) const {
    const hkClass* pClass = this;
    int iRemaining = enumIndex - getNumEnums();
    while (pClass != NULL) {
        iRemaining += pClass->m_numDeclaredEnums;
        if (iRemaining >= 0) {
            return pClass->m_declaredEnums[iRemaining];
        }
        pClass = pClass->m_parent;
    }
    return m_declaredEnums[0];
}
}   // namespace ns_hkClass_getEnum

// @f4 0x1414ff5c0
namespace ns_hkClass_getEnumByName {
extern "C" int hkClass_getNumEnums(void* self);
extern "C" void* hkClass_getEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getEnumByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumEnums(self) > 0) {
        do {
            void* elem = hkClass_getEnum(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumEnums(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getEnumByName

// @f4 0x1414ff640
namespace ns_hkClass_getNumEnums {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x20
struct Node {
    void* unk00;            // 00
    Node* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    int count;              // 20
};

// src: reasoned; sums the +0x20 counts of the node and every node after it. Name unknown.
int hkClass_getNumEnums(const Node* node)
{
    const Node* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace ns_hkClass_getNumEnums

// @f4 0x1414ff670
namespace ns_hkClass_getDeclaredEnum {
// src: reasoned; a 40-byte element
struct Element {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x18
struct Table {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    Element* elements;  // 18
};

// src: reasoned; address of element i. Name unknown.
Element* hkClass_getDeclaredEnum(const Table* table, int i)
{
    return &table->elements[i];
}
}   // namespace ns_hkClass_getDeclaredEnum

// @f4 0x1414ff690
namespace ns_hkClass_getDeclaredEnumByName {
extern "C" int hkClass_getNumDeclaredEnums(void* self);
extern "C" void* hkClass_getDeclaredEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredEnumByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumDeclaredEnums(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredEnum(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredEnums(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getDeclaredEnumByName

// @f4 0x1414ff710
namespace ns_hkClass_getNumDeclaredEnums {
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
    int unk20;
};
int hkClass_getNumDeclaredEnums(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace ns_hkClass_getNumDeclaredEnums

// @f4 0x1414ff720
namespace ns_hkClass_getMember {
extern "C" int hkClass_getNumMembers(void* self);

struct Cls {
    uint8_t unk00[8];
    Cls* unk08;
    uint8_t unk10[0x18];
    void* unk28;
    uint8_t unk30[0x8];
    int unk38;
};

extern "C" void* hkClass_getMember(Cls* self, int index)
{
    Cls* node = self;
    int diff = index - hkClass_getNumMembers(self);
    if (node != nullptr) {
        do {
            diff += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(node) + 0x30);
            if (diff >= 0) {
                return static_cast<uint8_t*>(node->unk28) + static_cast<int64_t>(diff) * 40;
            }
            node = node->unk08;
        } while (node != nullptr);
    }
    return self->unk28;
}
}   // namespace ns_hkClass_getMember

// @f4 0x1414ff790
namespace ns_hkClass_getMember_2 {
void hkClass_getMember();

void hkClass_getMember_2(void)
{
    hkClass_getMember();
    return;
}
}   // namespace ns_hkClass_getMember_2

// @f4 0x1414ff7a0
namespace ns_hkClass_getMemberByName {
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getMemberByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumMembers(self) > 0) {
        do {
            void* elem = hkClass_getMember(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumMembers(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getMemberByName

// @f4 0x1414ff820
namespace ns_hkClass_getMemberIndexByName {
// Stand-in for the owning list and one of its 40-byte string entries. The entry's
// name pointer is the only field this lookup reads.
struct NameList;
struct NameListEntry {
    const char* name;
};

extern "C" int hkClass_getNumMembers(NameList* list);
extern "C" NameListEntry* hkClass_getMember(NameList* list, int index);
extern "C" int hkString_strCmp(const char* a, const char* b);

// Returns the first index whose entry name equals `name`, or -1 when none matches.
int hkClass_getMemberIndexByName(NameList* list, const char* name)
{
    int index = 0;
    int count = hkClass_getNumMembers(list);
    if (count > 0) {
        do {
            NameListEntry* entry = hkClass_getMember(list, index);
            if (hkString_strCmp(entry->name, name) == 0)
                return index;
            ++index;
            count = hkClass_getNumMembers(list);
        } while (index < count);
    }
    return -1;
}
}   // namespace ns_hkClass_getMemberIndexByName

// @f4 0x1414ff8a0
namespace ns_hkClass_getMemberIndexByNameCaseInsensitive {
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, uint32_t index);
extern "C" int hkString_strCasecmp(void* a, void* b);

extern "C" int hkClass_getMemberIndexByNameCaseInsensitive(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getMember(self, (uint32_t)i);
            if (hkString_strCasecmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumMembers(self));
    }
    return -1;
}
}   // namespace ns_hkClass_getMemberIndexByNameCaseInsensitive

// @f4 0x1414ff920
namespace ns_hkClass_getNumMembers {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x30
struct Node {
    void* unk00;            // 00
    Node* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    int count;              // 30
};

// src: reasoned; sums the +0x30 counts of the node and every node after it. Name unknown.
int hkClass_getNumMembers(const Node* node)
{
    const Node* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace ns_hkClass_getNumMembers

// @f4 0x1414ff950
namespace ns_hkClass_getDeclaredMember {
// src: reasoned; a 40-byte element
struct Element {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x28
struct Table {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    void* unk18;                  // 18
    void* unk20;                  // 20
    Element* elements;  // 28
};

// src: reasoned; address of element i. Name unknown.
Element* hkClass_getDeclaredMember(const Table* table, int i)
{
    return &table->elements[i];
}
}   // namespace ns_hkClass_getDeclaredMember

// @f4 0x1414ff970
namespace ns_hkClass_getDeclaredMemberByName {
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredMemberByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumDeclaredMembers(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredMembers(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getDeclaredMemberByName

// @f4 0x1414ff9f0
namespace ns_hkClass_getDeclaredMemberIndexByName {
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, uint32_t index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" int hkClass_getDeclaredMemberIndexByName(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumDeclaredMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, (uint32_t)i);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumDeclaredMembers(self));
    }
    return -1;
}
}   // namespace ns_hkClass_getDeclaredMemberIndexByName

// @f4 0x1414ffa70
namespace ns_hkClass_getNumDeclaredMembers {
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
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int hkClass_getNumDeclaredMembers(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_hkClass_getNumDeclaredMembers

// @f4 0x1414ffa80
namespace ns_hkClass_getObjectSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int hkClass_getObjectSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace ns_hkClass_getObjectSize

// @f4 0x1414ffa90
namespace ns_hkClass_setObjectSize {
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Sets the 32-bit field at offset 0x10.
void hkClass_setObjectSize(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_hkClass_setObjectSize

// @f4 0x1414ffaa0
namespace ns_hkClass_hasVtable {
extern "C" void* hkClass_getParent(void* self);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint8_t* hkClass_hasVtable(Node* self, uint8_t* out)
{
    Node* node = reinterpret_cast<Node*>(hkClass_getParent(self));
    if (node != nullptr) {
        do {
            self = node;
            node = reinterpret_cast<Node*>(hkClass_getParent(node));
        } while (node != nullptr);
    }
    *out = (self->unk14 != 0) ? 1 : 0;
    return out;
}
}   // namespace ns_hkClass_hasVtable

// @f4 0x1414ffaf0
namespace ns_hkClass_hasDefault {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkClass_retrieveMember(void*, void*, int, void*, void*);

unsigned int hkClass_hasDefault(void* apThis, int memberIndex)
{
    __int64 tmp;
    unsigned char tmp2[12];
    int tmp3;
    return ((hkClass_retrieveMember(apThis, &tmp3, memberIndex, tmp2, &tmp))->m0 == 0);
}
}   // namespace ns_hkClass_hasDefault

// @f4 0x1414ffb30
namespace ns_hkClass_hasDeclaredDefault {
struct Owner
{
    char pad00[0x38];
    uint32_t* values;       // 0x38

    int hkClass_hasDeclaredDefault(int index);
};

int Owner::hkClass_hasDeclaredDefault(int index)
{
    if (values)
    {
        uint32_t v = values[index];
        if (((v + 0x80000000) & 0x80000000) != 0 || v == 0xfffffffe)
            return 1;
    }
    return 0;
}
}   // namespace ns_hkClass_hasDeclaredDefault

// @f4 0x1414ffb60
namespace ns_hkClass_getDefault_hkStreamWriter {
class Sink
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void Put(void* object, uint32_t value);     // 0x28
};

void hkClass_retrieveMember(void* self, int* result, uint32_t arg, void** first, void** second);
uint32_t hkClassMember_getSizeInBytes(void* object);

int* hkClass_getDefault_hkStreamWriter(void* self, int* result, uint32_t arg, Sink* sink)
{
    void* first = 0;
    void* second = 0;
    hkClass_retrieveMember(self, result, arg, &first, &second);
    if (*result == 0)
        sink->Put(first, hkClassMember_getSizeInBytes(second));
    return result;
}
}   // namespace ns_hkClass_getDefault_hkStreamWriter

// @f4 0x1414ffbd0
namespace ns_hkClass_getDefault {
struct MemberDescriptor;
struct MemberTable;

enum LookupStatus
{
    MemberFound,
    MemberMissing
};

LookupStatus* hkClass_retrieveMember(MemberTable* table, LookupStatus* status, int32_t index,
                          const char** name, const MemberDescriptor** descriptor);

const char* hkClass_getDefault(MemberTable* table, int32_t index)
{
    LookupStatus status;
    const char* name = 0;
    const MemberDescriptor* descriptor;
    hkClass_retrieveMember(table, &status, index, &name, &descriptor);
    return status == MemberFound ? name : 0;
}
}   // namespace ns_hkClass_getDefault

// @f4 0x1414ffc20
namespace ns_hkClass_getDeclaredDefault_hkStreamWriter {
extern const uint8_t s_defaultClassBuffer[];

// Field description, 0x28 bytes each.
struct FieldInfo
{
    uint8_t data[0x28];
};

uint32_t hkClassMember_getSizeInBytes(FieldInfo* field);

// Receives field values; slot 5 takes the value's data and its size.
struct FieldVisitor
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void VisitField(const void* data, uint32_t size);
};

// Outcome of an operation: 0 on success.
struct OpResult
{
    int code;

    explicit OpResult(int code) : code(code) {}
};

struct FieldBlock
{
    uint8_t pad00[0x28];
    FieldInfo* fields;   // 0x28
    uint8_t pad30[8];
    int32_t* offsets;    // 0x38: per-field byte offsets from this table; -2 means default value

    OpResult hkClass_getDeclaredDefault_hkStreamWriter(int index, FieldVisitor* visitor);
};

// Hands one field's data to the visitor; fails when the field has no stored value.
OpResult FieldBlock::hkClass_getDeclaredDefault_hkStreamWriter(int index, FieldVisitor* visitor)
{
    if (offsets)
    {
        int32_t offset = offsets[index];
        if (offset >= 0 || offset == -2)
        {
            const void* data = offset == -2 ? (const void*)s_defaultClassBuffer : (const uint8_t*)offsets + offset;
            visitor->VisitField(data, hkClassMember_getSizeInBytes(&fields[index]));
            return OpResult(0);
        }
    }
    return OpResult(1);
}
}   // namespace ns_hkClass_getDeclaredDefault_hkStreamWriter

// @f4 0x1414ffcd0
namespace ns_hkClass_getDefault_hkTypedUnion {
struct Node {
    uint8_t unk00[0x18];
    uint8_t type;
};

union OutputValue {
    uint64_t handle;
    uint32_t number;
};

struct Output {
    uint32_t type;
    uint8_t unk04[0x0c];
    OutputValue value;
    uint64_t result;
};

struct Object {
    uint8_t unk00[0x10];
    uint16_t size;
};

extern "C" void hkClass_retrieveMember(void* context, int* status, void* source, uint64_t* outValue, Node** outObject);
extern "C" uint64_t hkClassMember_getClass(Node* node);
extern "C" uint64_t hkClassMember_getEnumClass(Node* node);
extern "C" uint32_t hkClassMember_getEnumValue(Node* node, uint64_t value);
extern "C" Object* hkClassMember_getClassMemberTypeProperties(uint32_t code);
extern "C" void hkString_memCpy(void* out, uint64_t value, int32_t size);

int* hkClass_getDefault_hkTypedUnion(void* context, int* status, void* source, Output* out)
{
    uint64_t value = 0;
    Node* objectOut = 0;
    int error = 0;

    hkClass_retrieveMember(context, status, source, &value, &objectOut);

    if (*status != error)
        return status;

    Node* object = objectOut;
    uint8_t kind = object->type;
    if (kind == 0x14) {
        uint64_t result = hkClassMember_getClass(object);
        out->type = 0x14;
        out->value.handle = value;
        out->result = result;
    } else if (kind == 0x18) {
        uint64_t stored = hkClassMember_getEnumClass(object);
        uint32_t number = hkClassMember_getEnumValue(object, value);
        out->type = 0x18;
        out->value.number = number;
        out->result = stored;
    } else {
        uint32_t code = kind;
        Object* entry = hkClassMember_getClassMemberTypeProperties(code);
        if (entry->size <= 0x40) {
            out->type = code;
            hkString_memCpy(&out->value, value, (int16_t)entry->size);
        } else {
            error = 1;
        }
        *status = error;
    }

    return status;
}
}   // namespace ns_hkClass_getDefault_hkTypedUnion

// @f4 0x1414ffdb0
namespace ns_hkClass_getDeclaredDefault {
struct LookupTable38 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t* entries;
};

extern uint8_t s_defaultClassBuffer;

void* hkClass_getDeclaredDefault(LookupTable38* table, int index) {
    if (table->entries != 0) {
        int value = table->entries[index];
        if (value >= 0 || value == -2) {
            if (value == -2)
                return &s_defaultClassBuffer;
            return reinterpret_cast<char*>(table->entries) + value;
        }
    }
    return 0;
}
}   // namespace ns_hkClass_getDeclaredDefault

// @f4 0x1414ffdf0
namespace ns_hkClass_getDeclaredDefault_hkTypedUnion {
// src: PC_PDB_2019 0x1414ffdf0
// Havok/Common/Base/Reflection/hkClass.cpp (hkClass.obj)

extern "C" const char s_defaultClassBuffer[];   // s_defaultClassBuffer

const hkClassEnum& hkClassMember_getEnumClass(const hkClassMember* member);                   // hkClassMember::getEnumType
int hkClassMember_getEnumValue(const hkClassMember* member, const void* memberAddress);         // hkClassMember::getEnumValue
void hkString_memCpy(void* dst, const void* src, int nbytes);                       // hkString::memCpy

class hkTypedUnion
{
	public:
		struct ObjectVariant
		{
			void* m_object;
			const hkClass* m_class;
		};
		struct EnumVariant
		{
			int m_value;
			const hkClassEnum* m_enum;
		};
		union Storage
		{
			hkUint8 m_simple[64];
			ObjectVariant m_variant;
			EnumVariant m_enumVariant;
			hkQuadReal m_align;
		};

		inline hkResult setSimple(hkClassMember::Type type, const void* data);
		inline void setObject(void* object, const hkClass* klass);
		inline void setEnum(int value, const hkClassEnum* klass);

	private:
		hkEnum<hkClassMember::Type, hkInt32> m_type;
		Storage m_elem;
};

__forceinline hkResult hkTypedUnion::setSimple(hkClassMember::Type type, const void* data)
{
	const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(type);
	if( hkUint16(props.m_size) <= sizeof(m_elem.m_simple) )
	{
		m_type = type;
		hkString_memCpy( m_elem.m_simple, data, props.m_size );
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

inline void hkTypedUnion::setObject(void* object, const hkClass* klass)
{
	m_type = hkClassMember::TYPE_POINTER;
	m_elem.m_variant.m_object = object;
	m_elem.m_variant.m_class = klass;
}

inline void hkTypedUnion::setEnum(int value, const hkClassEnum* klass)
{
	m_type = hkClassMember::TYPE_ENUM;
	m_elem.m_enumVariant.m_value = value;
	m_elem.m_enumVariant.m_enum = klass;
}

class hkClass
{
	public:
		const hkClassMember& getDeclaredMember(int i) const { return m_declaredMembers[i]; }
		hkBool32 hasDeclaredDefault(int declaredIndex) const;
		const void* getDeclaredDefault(int declaredIndex) const;
		hkResult getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const;

	protected:
		const char* m_name;
		const hkClass* m_parent;
		int m_objectSize;
		int m_numImplementedInterfaces;
		const class hkClassEnum* m_declaredEnums;
		int m_numDeclaredEnums;
		const class hkClassMember* m_declaredMembers;
		int m_numDeclaredMembers;
		const void* m_defaults;
		const hkCustomAttributes* m_attributes;
		hkUint32 m_flags;
		int m_describedVersion;
};

inline hkBool32 hkClass::hasDeclaredDefault(int declaredIndex) const
{
	if( m_defaults )
	{
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		return offset >= 0 || offset == hkClassMember::HK_CLASS_ZERO_DEFAULT;
	}
	return false;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const
{
	if( hasDeclaredDefault(declaredIndex) )
	{
		hkResult result = HK_SUCCESS;
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		const void* defaultPtr = offset == hkClassMember::HK_CLASS_ZERO_DEFAULT
			? static_cast<const void*>(s_defaultClassBuffer)
			: static_cast<const void*>(static_cast<const char*>(m_defaults) + offset);
		const hkClassMember& mem = getDeclaredMember(declaredIndex);
		if( mem.getType() == hkClassMember::TYPE_POINTER )
		{
			value.setObject( *static_cast<void* const*>(defaultPtr), mem.getClass() );
		}
		else if( mem.getType() == hkClassMember::TYPE_ENUM || mem.getType() == hkClassMember::TYPE_FLAGS )
		{
			const hkClassEnum& e = hkClassMember_getEnumClass(&mem);
			value.setEnum( hkClassMember_getEnumValue(&mem, defaultPtr), &e );
		}
		else
		{
			result = value.setSimple( mem.getType(), defaultPtr );
		}
		return result;
	}
	return HK_FAILURE;
}
}   // namespace ns_hkClass_getDeclaredDefault_hkTypedUnion

// @f4 0x1414fff60
namespace ns_hkClass_getSignature {
extern "C" void* hkCrc32StreamWriter_vftable;
extern "C" void hkClass_writeSignature(void* self, void* state);
extern "C" void* hkClass_getParent(void* self);

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct State {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint32_t hkClass_getSignature(Cls* self, uint32_t flags)
{
    uint8_t recurse = static_cast<uint8_t>(~flags) & 1;
    State state;
    state.unk08 = 0xffff0001U;
    state.unk10 = 0xffffffffU;
    state.vtable = &hkCrc32StreamWriter_vftable;
    if (self != nullptr) {
        do {
            hkClass_writeSignature(self, &state);
            if (recurse == 0) {
                break;
            }
            self = static_cast<Cls*>(hkClass_getParent(self));
        } while (self != nullptr);
    }
    return ~state.unk10;
}
}   // namespace ns_hkClass_getSignature

// @f4 0x1414fffe0
namespace ns_hkClass_getDescribedVersion {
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
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int hkClass_getDescribedVersion(const UnknownRecord* record)
{
    return record->unk4c;
}
}   // namespace ns_hkClass_getDescribedVersion

// @f4 0x141500280
namespace ns_hkClass_getAttribute {
struct Part;
#ifdef __clang__
const void* hkCustomAttributes_getAttribute(Part*, const char*)
    __asm__("?hkCustomAttributes_getAttribute@ns_hkClass_getAttribute@@YAHPEAUPart@1@@Z");
#else
int hkCustomAttributes_getAttribute(Part* part);
#endif

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

#ifdef __clang__
    const void* hkClass_getAttribute(const char* name)
        __asm__("?hkClass_getAttribute@Owner@ns_hkClass_getAttribute@@QEAAHXZ");
#else
    int hkClass_getAttribute();
#endif
};

#ifdef __clang__
const void* Owner::hkClass_getAttribute(const char* name)
{
    return part ? hkCustomAttributes_getAttribute(part, name) : nullptr;
}
#else
// Hands the part on when there is one.
int Owner::hkClass_getAttribute()
{
    if (part)
        return hkCustomAttributes_getAttribute(part);
    return 0;
}
#endif
}   // namespace ns_hkClass_getAttribute

// @f4 0x1415002a0
namespace ns_hkClass_getFlags {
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
    uint8_t unk48;
};

void* hkClass_getFlags(UnkObject* self) {
    return &self->unk48;
}
}   // namespace ns_hkClass_getFlags

// @f4 0x1415002b0
namespace ns_hkClass_getFlags_2 {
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
    uint8_t unk48;
};

void* hkClass_getFlags_2(UnkObject* self) {
    return &self->unk48;
}
}   // namespace ns_hkClass_getFlags_2

// @f4 0x1415002c0
#pragma push_macro("HK_CLASS_ZERO_DEFAULT")
namespace ns_hkClass_retrieveMember {
// src: Havok SDK (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

#define HK_CLASS_ZERO_DEFAULT -2

extern const char s_defaultClassBuffer[];   // hkClass zero-default storage

class hkClassEnum;
class hkCustomAttributes;

// src: PC_PDB_2019 (hkClassMember, 40 bytes)
class hkClassMember
{
public:
    const char* m_name;                    // 00
    const class hkClass* m_class;          // 08
    const hkClassEnum* m_enum;             // 10
    unsigned char m_type;                  // 18
    unsigned char m_subtype;               // 19
    short m_cArraySize;                    // 1a
    unsigned short m_flags;                // 1c
    unsigned short m_offset;               // 1e
    const hkCustomAttributes* m_attributes;   // 20
};

// src: PC_PDB_2019 (hkClass, 80 bytes)
class hkClass
{
public:
    int getNumMembers() const;
    hkResult retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const;

    const char* m_name;                       // 00
    const hkClass* m_parent;                  // 08
    int m_objectSize;                         // 10
    int m_numImplementedInterfaces;           // 14
    const hkClassEnum* m_declaredEnums;       // 18
    int m_numDeclaredEnums;                   // 20
    const hkClassMember* m_declaredMembers;   // 28
    int m_numDeclaredMembers;                 // 30
    const void* m_defaults;                   // 38
    const hkCustomAttributes* m_attributes;   // 40
    unsigned int m_flags;                     // 48
    int m_describedVersion;                   // 4c
};

static inline const void* getDefaultPtr(const void* defaults, int offset)
{
    if (offset == HK_CLASS_ZERO_DEFAULT)
        return s_defaultClassBuffer;
    return static_cast<const char*>(defaults) + offset;
}

// src: PC_PDB_2019 0x1415002c0
hkResult hkClass::retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const
{
    int localIndex = memberIndex - getNumMembers();
    const hkClass* c = this;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults)
            {
                int defaultOffset = static_cast<const int*>(c->m_defaults)[localIndex];
                if (defaultOffset >= 0 || defaultOffset == HK_CLASS_ZERO_DEFAULT)
                {
                    defaultOut = getDefaultPtr(c->m_defaults, defaultOffset);
                    memberOut = &c->m_declaredMembers[localIndex];
                    return HK_SUCCESS;
                }
            }
            return HK_FAILURE;
        }
        c = c->m_parent;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkClass_retrieveMember
#pragma pop_macro("HK_CLASS_ZERO_DEFAULT")

// @f4 0x1415003e0
namespace ns_hkCrc32StreamWriter_operator_delete {
struct ScriptReference;

struct ScriptDispatcher
{
    virtual ~ScriptDispatcher();
    virtual void Reset();
    virtual void Resolve(ScriptReference* reference, uint32_t index);
};

struct ThreadScriptState
{
    uint64_t executionState[11];
    ScriptDispatcher* dispatcher;
};

struct ScriptReference
{
    void* type;
    uint16_t flags;
    uint16_t index;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

void hkCrc32StreamWriter_operator_delete(ScriptReference* reference, uintptr_t fallbackIndex)
{
    const uint16_t index = reference->index;
    if (index != UINT16_MAX)
        fallbackIndex = index;

    ThreadScriptState* thread = static_cast<ThreadScriptState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    thread->dispatcher->Resolve(reference, static_cast<uint32_t>(fallbackIndex));
}
}   // namespace ns_hkCrc32StreamWriter_operator_delete

// @f4 0x141500450
namespace ns_hkCrcStreamWriter_unsigned_int_3988292384_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkCrcStreamWriterUnsignedInt3988292384; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkCrcStreamWriterUnsignedInt3988292384(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkCrcStreamWriter_unsigned_int_3988292384_scalar_deleting_dtor

// @f4 0x1415004b0
namespace ns_hkCrc32StreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkCrc32StreamWriter_scalar_deleting_dtor

// @f4 0x1415005a0
namespace ns_hkCustomAttributes_getAttribute {
struct Entry {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryArray {
    Entry* items;
    int32_t count;
};

int hkString_strCmp(uint64_t key, void* context);

Entry* hkCustomAttributes_getAttribute(EntryArray* array, void* context)
{
    int index = 0;
    if (array->count > 0)
    {
        do
        {
            uint64_t itemOffset = (uint64_t)index * sizeof(Entry);
            char* itemBase = (char*)array->items;
            if (hkString_strCmp(*(uint64_t*)(itemBase + itemOffset), context) == 0)
                return (Entry*)((char*)&array->items[index] + 8);
            ++index;
        } while (index < array->count);
    }
    return 0;
}
}   // namespace ns_hkCustomAttributes_getAttribute

// @f4 0x141500680
namespace ns_hkTypedUnion_setEnum {
// src: reasoned layout: a tagged value (kind 0x18 holds a 32-bit value)
struct Tagged {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    int value;           // 10
    unsigned int unk14;  // 14
    void* extra;         // 18
};

// src: reasoned; sets kind 0x18 with a 32-bit value and the extra pointer. Name unknown.
void hkTypedUnion_setEnum(Tagged* tagged, int value, void* extra)
{
    tagged->kind = 0x18;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace ns_hkTypedUnion_setEnum

// @f4 0x141500690
namespace ns_hkTypedUnion_setObject {
// src: reasoned layout: a tagged value (kind 0x14 holds a 64-bit value)
struct Tagged {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    void* value;         // 10
    void* extra;         // 18
};

// src: reasoned; sets kind 0x14 with a pointer-sized value and the extra pointer. Name unknown.
void hkTypedUnion_setObject(Tagged* tagged, void* value, void* extra)
{
    tagged->kind = 0x14;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace ns_hkTypedUnion_setObject

// @f4 0x1415006a0
namespace ns_hkTypedUnion_setSimple {
// Havok 2014 class-member support types (hkClass.obj).

enum hkResultEnum  // src: PDB 1.10.155
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult  // src: PDB 1.10.155
{
    hkResultEnum m_enum;
};

// Storage large enough for the widest class member type (16 ints = 64 bytes).
union hkTypedUnionStorage  // src: PDB 1.10.155
{
    bool m_bool;
    char m_char;
    int m_int32;
    unsigned int m_uint32;
    __int64 m_int64;
    unsigned __int64 m_uint64;
    float m_float;
    float m_float4[4];
    float m_float12[12];
    float m_float16[16];
    int m_maxSize[16];
};

struct hkTypedUnion  // src: PDB 1.10.155
{
    hkResult* setSimple(hkResult* result, const void* orig, int type);

    int m_type;
    __declspec(align(16)) hkTypedUnionStorage m_elem;
};

struct hkClassMemberTypeProperties  // src: PDB 1.10.155
{
    unsigned char m_type;
    char m_pad[7];
    const char* m_name;
    __int16 m_size;
    __int16 m_align;
};

hkClassMemberTypeProperties* hkClassMember_getClassMemberTypeProperties(int type);  // hkClassMember::getClassMemberTypeProperties  // src: PDB 1.10.155
void* hkString_memCpy(void* dst, const void* src, int size);  // hkString::memCpy  // src: PDB 1.10.155

// hkTypedUnion::setSimple
hkResult* hkTypedUnion::setSimple(hkResult* result, const void* orig, int type)
{
    const hkClassMemberTypeProperties* properties = hkClassMember_getClassMemberTypeProperties(type);

    if (properties->m_size <= 0x40u)
    {
        m_type = type;
        hkString_memCpy(&m_elem, orig, properties->m_size);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace ns_hkTypedUnion_setSimple
