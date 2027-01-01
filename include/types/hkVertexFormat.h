// hkVertexFormat: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 12 x function: operator new, delete or conversion, 3 x member as padding.
#pragma once
#include "f4_common.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkStringBuf;

struct hkVertexFormat
{
public:
    struct Element;
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8 = 1,
        TYPE_UINT8 = 2,
        TYPE_INT16 = 3,
        TYPE_UINT16 = 4,
        TYPE_INT32 = 5,
        TYPE_UINT32 = 6,
        TYPE_UINT8_DWORD = 7,
        TYPE_ARGB32 = 8,
        TYPE_FLOAT16 = 9,
        TYPE_FLOAT32 = 10,
        TYPE_VECTOR4 = 11,
        TYPE_LAST = 12,
    };
    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_POSITION = 1,
        USAGE_NORMAL = 2,
        USAGE_COLOR = 3,
        USAGE_TANGENT = 4,
        USAGE_BINORMAL = 5,
        USAGE_BLEND_MATRIX_INDEX = 6,
        USAGE_BLEND_WEIGHTS = 7,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED = 8,
        USAGE_TEX_COORD = 9,
        USAGE_POINT_SIZE = 10,
        USAGE_USER = 11,
        USAGE_LAST = 12,
    };
    enum HintFlags
    {
        FLAG_READ = 1,
        FLAG_WRITE = 2,
        FLAG_DYNAMIC = 4,
        FLAG_NOT_SHARED = 8,
    };
    enum SharingType
    {
        SHARING_ALL_SHARED = 0,
        SHARING_ALL_NOT_SHARED = 1,
        SHARING_MIXTURE = 2,
    };
    struct Element
    {
    public:
        static const hkClass & staticClass();
        bool operator==(const hkVertexFormat::Element &) const;
        bool operator!=(const hkVertexFormat::Element &) const;
        void set(hkVertexFormat::ComponentUsage, hkVertexFormat::ComponentType, int, int, int);
        int calculateAlignedSize() const;
        int calculateSize() const;
        void getText(hkStringBuf &) const;
        static const hkInternalClassMember Members[0];
        char pad000[0x1];   // hkEnum<enum hkVertexFormat::ComponentType,unsigned char> m_dataType
        unsigned char m_numValues;   // 0x1
        char pad002[0x1];   // hkEnum<enum hkVertexFormat::ComponentUsage,unsigned char> m_usage
        unsigned char m_subUsage;   // 0x3
        char pad004[0x1];   // hkFlags<enum hkVertexFormat::HintFlags,unsigned char> m_flags
        unsigned char m_pad[3];   // 0x5
    };   // size 0x8
    static const hkClass & staticClass();
    hkVertexFormat(const hkVertexFormat &);
    hkVertexFormat();
    hkVertexFormat(hkFinishLoadedObjectFlag);
    bool operator==(const hkVertexFormat &) const;
    bool operator!=(const hkVertexFormat &) const;
    void set(const hkVertexFormat &);
    void operator=(const hkVertexFormat &);
    void clear();
    void makeCanonicalOrder();
    bool isCanonicalOrder() const;
    int findElementIndex(hkVertexFormat::ComponentUsage, int) const;
    int findNextSubUsage(hkVertexFormat::ComponentUsage) const;
    void addElement(const hkVertexFormat::Element &);
    void addElement(hkVertexFormat::ComponentUsage, hkVertexFormat::ComponentType, int, int);
    hkVertexFormat::SharingType calculateSharingType() const;
    static const hkInternalClassMember Members[0];
    static const char * const s_typeText[0];
    static const char * const s_usageText[0];
    static const unsigned char s_dataTypeToSize[0];
    hkVertexFormat::Element m_elements[32];   // 0x0
    int m_numElements;   // 0x100
};   // size 0x104

static_assert(sizeof(hkVertexFormat) == 0x104, "sizeof(hkVertexFormat)");
static_assert(offsetof(hkVertexFormat, m_numElements) == 0x100, "offsetof(hkVertexFormat, m_numElements)");
