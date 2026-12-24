// Functions of Havok/common/scenedata/attributes/hkxAttributeGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141a99730
namespace ns_hkxAttributeGroup_getFloatValue {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(const class hkStringPtr& s);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const;
    hkxAttribute* findFloatAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99730
hkResult hkxAttributeGroup::getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const
{
    const hkxAttribute* attribute = findFloatAttributeByName(name);
    if (attribute)
    {
        floatOut = attribute->m_value->m_vec[0];
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x8e);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getFloatValue

// @f4 0x141a99830
namespace ns_hkxAttributeGroup_getVectorValue {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(const class hkStringPtr& s);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const;
    hkxAttribute* findVectorAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99830
hkResult hkxAttributeGroup::getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const
{
    const hkxAttribute* attribute = findVectorAttributeByName(name);
    if (attribute)
    {
        vectorOut.m_quad = _mm_loadu_ps(attribute->m_value->m_vec);
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x9f);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getVectorValue
