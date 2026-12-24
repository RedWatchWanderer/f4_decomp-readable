// Functions of Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141abe660
namespace ns_hkTrackerLayoutCalculator_calcBasicAlignment {
class hkTrackerTypeTreeNode
{
public:
	enum Type {};
};

class hkTrackerLayoutCalculator
{
public:
	static unsigned __int64 calcBasicAlignment(hkTrackerTypeTreeNode::Type type);
};

// src: PC_PDB_2019 0x141abe660
unsigned __int64 hkTrackerLayoutCalculator::calcBasicAlignment(hkTrackerTypeTreeNode::Type type)
{
	switch (type) {
	case 4:
	case 8:
	case 14:
		return 1;
	case 5:
	case 9:
		return 2;
	case 6:
	case 10:
	case 12:
		return 4;
	case 1:
	case 2:
	case 7:
	case 11:
	case 13:
		return 8;
	default:
		return 0;
	}
}
}   // namespace ns_hkTrackerLayoutCalculator_calcBasicAlignment

// @f4 0x141abe6e0
namespace ns_hkTrackerLayoutCalculator_calcBasicSize {
// src: PC_PDB_2019 0x141abe6e0

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_UNKNOWN = 0,
        TYPE_POINTER = 1,
        TYPE_REFERENCE = 2,
        TYPE_NAMED = 3,
        TYPE_INT8 = 4,
        TYPE_INT16 = 5,
        TYPE_INT32 = 6,
        TYPE_INT64 = 7,
        TYPE_UINT8 = 8,
        TYPE_UINT16 = 9,
        TYPE_UINT32 = 10,
        TYPE_UINT64 = 11,
        TYPE_FLOAT32 = 12,
        TYPE_FLOAT64 = 13,
        TYPE_BOOL = 14
    };
};

class hkTrackerLayoutCalculator {
public:
    static unsigned __int64 calcBasicSize(hkTrackerTypeTreeNode::Type type);
};

unsigned __int64 hkTrackerLayoutCalculator::calcBasicSize(hkTrackerTypeTreeNode::Type type)
{
    switch (type) {
    case hkTrackerTypeTreeNode::TYPE_INT8:
    case hkTrackerTypeTreeNode::TYPE_UINT8:
    case hkTrackerTypeTreeNode::TYPE_BOOL:
        return 1;
    case hkTrackerTypeTreeNode::TYPE_INT16:
    case hkTrackerTypeTreeNode::TYPE_UINT16:
        return 2;
    case hkTrackerTypeTreeNode::TYPE_INT32:
    case hkTrackerTypeTreeNode::TYPE_UINT32:
    case hkTrackerTypeTreeNode::TYPE_FLOAT32:
        return 4;
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
    case hkTrackerTypeTreeNode::TYPE_INT64:
    case hkTrackerTypeTreeNode::TYPE_UINT64:
    case hkTrackerTypeTreeNode::TYPE_FLOAT64:
        return 8;
    default:
        return 0;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcBasicSize

// @f4 0x141abea40
namespace ns_hkTrackerLayoutCalculator_calcTypeSizeFromMember {
class hkTrackerTypeTreeNode;
class hkTrackerTypeTreeCache;

class hkMemoryTracker {
public:
    struct Member {
        unsigned short m_flags;
        unsigned short m_size;
        unsigned int m_pad;
        const char* m_typeName;
        char m_rest[0x10];
    };

    struct TypeDefinition {
        char m_head[0x13];
        unsigned char m_type;
        char m_pad[4];
        const Member* m_members;
        char m_gap[0x8];
        unsigned short m_numMembers;
    };

    static hkMemoryTracker& __cdecl getInstance() throw();

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual hk_size_t getAllTypeDefinitions(const TypeDefinition** out) throw();
};

class hkTrackerTypeTreeParser {
public:
    static const hkTrackerTypeTreeNode* __cdecl parseType(const char* name, hkTrackerTypeTreeCache& cache) throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw();

    char m_pad[0x20];
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    char m_rest[0x28];
};

// src: PC_PDB_2019 0x141abea40
unsigned __int64 hkTrackerLayoutCalculator::_calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw()
{
    hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
    int numTypes = (int)tracker.getAllTypeDefinitions(0);
    hkArray<const hkMemoryTracker::TypeDefinition*, hkContainerHeapAllocator> types;
    types.setSize(numTypes);
    tracker.getAllTypeDefinitions(types.begin());

    for (int i = 0; i < types.getSize(); ++i) {
        const hkMemoryTracker::TypeDefinition* def = types[i];
        if (def->m_type == 1) {
            for (int j = 0; j < def->m_numMembers; ++j) {
                const hkMemoryTracker::Member& member = def->m_members[j];
                const hkTrackerTypeTreeNode* memberType =
                    hkTrackerTypeTreeParser::parseType(member.m_typeName, *m_typeCache);
                if (type == memberType)
                    return member.m_size;
            }
        }
    }
    return 0;
}
}   // namespace ns_hkTrackerLayoutCalculator_calcTypeSizeFromMember

// @f4 0x141abebc0
namespace ns_hkTrackerLayoutCalculator_calcMemberNames_hkTrackerLayoutCalculator_2 {
// src: PC_PDB_2019 0x141abebc0
// hkTrackerLayoutCalculator::_calcMemberNames

struct hkContainerHeapAllocator { char m_reserved; };

template <typename T, typename A>
class hkArray { char m_data[16]; };

class hkTrackerTypeTreeNode
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE,
        TYPE_END
    };
    Type m_type;                              // 0
    char m_pad0[4];                           // 4
    const char* m_name;                       // 8
    int m_nameLength;                         // 16
    char m_pad1[4];                           // 20
    int m_dimension;                          // 24
    char m_pad2[4];                           // 28
    const hkTrackerTypeTreeNode* m_contains;  // 32
    const hkTrackerTypeTreeNode* m_next;      // 40
};

class hkTrackerTypeLayout;

class hkStringBuf
{
public:
    char* m_data;                             // 0
    int m_length;                             // 8
    int m_capacity;                           // 12
    char m_inline[128];                       // 16

    void appendPrintf(const char* fmt, ...);
    void chompEnd(int n);
    void append(const char* s, int n);
};

class hkTrackerTypeLayout
{
public:
    struct Member
    {
        const hkTrackerTypeTreeNode* m_type;  // 0
        unsigned short m_offset;              // 8
        unsigned short m_size;                // 10
        const char* m_name;                   // 16
        int m_flags;                          // 20
        char m_pad[4];                        // 24
    };
    char m_base[16];                          // 0: hkReferencedObject
    const hkTrackerTypeTreeNode* m_type;      // 16
    Member* m_members;                        // 24
    int m_membersCount;                       // 32
    char m_rest[100];
};

class hkTrackerLayoutCalculator
{
public:
    const hkTrackerTypeLayout* getLayout(const hkTrackerTypeTreeNode* t);
    unsigned long long calcTypeSize(const hkTrackerTypeTreeNode* t);

protected:
    void _calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                          hkArray<char, hkContainerHeapAllocator>& buffer,
                          hkArray<int, hkContainerHeapAllocator>& namesOffset);
};

extern "C" {
    void concatMemberName(const char* name, int index, hkStringBuf* baseName);
    void addName_hkTrackerLayoutCalculator(hkStringBuf* baseName, hkArray<char, hkContainerHeapAllocator>* buffer,
                       hkArray<int, hkContainerHeapAllocator>* namesOffset);
}

void hkTrackerLayoutCalculator::_calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                                                 hkArray<char, hkContainerHeapAllocator>& buffer,
                                                 hkArray<int, hkContainerHeapAllocator>& namesOffset)
{
    if (type == 0)
    {
        addName_hkTrackerLayoutCalculator(&baseName, &buffer, &namesOffset);
        return;
    }

    switch (type->m_type)
    {
    case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE:
    case hkTrackerTypeTreeNode::TYPE_NAMED:
    case hkTrackerTypeTreeNode::TYPE_CLASS:
        {
            const hkTrackerTypeLayout* layout = getLayout(type);
            if (layout)
            {
                for (int i = 0; i < layout->m_membersCount; ++i)
                {
                    const hkTrackerTypeLayout::Member& member = layout->m_members[i];
                    const int oldLength = baseName.m_length;
                    concatMemberName(member.m_name, i, &baseName);
                    _calcMemberNames(member.m_type, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
        addName_hkTrackerLayoutCalculator(&baseName, &buffer, &namesOffset);
        break;
    case hkTrackerTypeTreeNode::TYPE_ARRAY:
        {
            const int dimension = type->m_dimension;
            const hkTrackerTypeTreeNode* contained = type->m_contains;
            if (calcTypeSize(contained) >= 8)
            {
                for (int i = 0; i < dimension; ++i)
                {
                    const int oldLength = baseName.m_length;
                    baseName.append("[", -1);
                    baseName.appendPrintf("%i", i);
                    baseName.append("]", -1);
                    _calcMemberNames(contained, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    default:
        break;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcMemberNames_hkTrackerLayoutCalculator_2

// @f4 0x141abedd0
namespace ns_concatMemberName {
extern char string_3;
extern char string_1895;

void hkStringBuf_append(void* str, const char* text, int length);
void hkStringBuf_appendPrintf(void* str, const char* format, int value);
int hkString_strLen(const char* str);

void concatMemberName(void* str, int value, void* source)
{
    int length = *reinterpret_cast<int*>(reinterpret_cast<char*>(source) + 8) - 1;
    if (length > 0)
        hkStringBuf_append(source, &string_3, -1);

    const char* text = static_cast<const char*>(str);
    if (text != 0)
    {
        int textLength = hkString_strLen(text);
        const char* end = text + textLength - 1;
        while (end >= text && *end != ':')
            --end;
        hkStringBuf_append(source, end + 1, -1);
    }
    else
    {
        hkStringBuf_appendPrintf(source, &string_1895, value);
    }
}
}   // namespace ns_concatMemberName

// @f4 0x141abee80
namespace ns_addName {
// hkString's byte copy (dst, src, n) at 0x1416550a0 (the symbol map names that address memSet).
void hkString_memCpy(void* apDst, const void* apSrc, int aiBytes);

// src: inferred 0x141abee80 (hkTrackerLayoutCalculator.cpp, no symbol): appends a NUL-terminated name to a string
// pool and records its start offset.
void addName_hkTrackerLayoutCalculator(const hkArray<char, hkContainerHeapAllocator>& arName, hkArray<char, hkContainerHeapAllocator>& arPool,
                   hkArray<int, hkContainerHeapAllocator>& arOffsets)
{
    arOffsets.pushBack(arPool.getSize());
    const int iSize = arName.getSize();
    char* pDst = arPool.expandBy(iSize);
    hkString_memCpy(pDst, arName.begin(), arName.getSize() - 1);
    arPool[arPool.getSize() - 1] = 0;
}
}   // namespace ns_addName
