// Functions of bsplatform/BSLegalDocument in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256c220
namespace ns_BSPlatform_BSLegalDocument_ctor_void {
// src: PC_PDB_2019 0x14256c220 (BSPlatform::BSLegalDocument::BSLegalDocument, BSPlatform/BSLegalDocument.cpp)
// Default legal document: no id (-1), type 5 (unset), empty name/type/URL strings and no body.

extern const char string_2[];  // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol: the characters live on the heap)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) { Set(string_2); }
    ~BSStringT();

    bool Set(const T* apString, size_t auiLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0A
};

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSLegalDocument)
    class BSLegalDocument
    {
    public:
        // src: PC_PDB_2019 (BSPlatform::BSLegalDocument::DocumentType); 5 is the "no type yet" value
        enum DocumentType
        {
            DT_NONE = 5
        };

        BSLegalDocument();

        int iDocumentId;                                                    // 00
        DocumentType eType;                                                 // 04
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;     // 08
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;     // 18
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;      // 28
        std::unique_ptr<char[]> upBody;                                     // 38
    };

    BSLegalDocument::BSLegalDocument() : iDocumentId(-1), eType(DT_NONE)
    {
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_void

// @f4 0x14256c2b0
namespace ns_BSPlatform_BSLegalDocument_ctor_bnet_LegalDocument {
namespace bnet
{
    class LegalDocument;
}

class DynamicMemoryManagementPol;

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

// The owning pointer of the document's body.
struct BodyPtr
{
    BodyPtr() : m_data(nullptr) {}
    ~BodyPtr();

    char* m_data;
};

namespace BSPlatform
{
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
            kDocType_Unknown = 5
        };

        BSLegalDocument(const bnet::LegalDocument& arLegalDocument);
        void SetDocument(const bnet::LegalDocument& arLegalDocument);

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        BodyPtr upBody;
    };
}

extern const char string_2;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&string_2, 0);
}

// src: PC_PDB_2019 0x14256c2b0
BSPlatform::BSLegalDocument::BSLegalDocument(const bnet::LegalDocument& arLegalDocument)
    : iDocumentId(-1),
      eType(kDocType_Unknown),
      sInternalName(),
      sInternalType(),
      sInternalURL(),
      upBody()
{
    SetDocument(arLegalDocument);
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_bnet_LegalDocument

// @f4 0x14256c360
namespace ns_BSPlatform_BSLegalDocument_ctor_BSLegalDocument {
// src: PC_PDB_2019 0x14256c360
extern const char string_2[];

struct BSStringT;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* apThis, const char* apText, size_t auiLen);
void BSTObjectArena_dtor_part(BSStringT* apThis);

struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT(const BSStringT& arOther) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, arOther.pString ? arOther.pString : string_2, 0);
    }
    ~BSStringT() { BSTObjectArena_dtor_part(this); }
};

// The owning pointer of the document's body.
struct BodyPtr {
    char* pText;

    BodyPtr() : pText(0) {}
    ~BodyPtr();
    void Reset(char* apNew) {
        if (apNew != pText) {
            ::operator delete[](pText);
            pText = apNew;
        }
    }
};

namespace BSPlatform {
class BSLegalDocument {
public:
    BSLegalDocument(const BSLegalDocument& rhs);
    int iDocumentId;
    int eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    BodyPtr upBody;
};
}

BSPlatform::BSLegalDocument::BSLegalDocument(const BSLegalDocument& rhs)
    : iDocumentId(rhs.iDocumentId), eType(rhs.eType), sInternalName(rhs.sInternalName),
      sInternalType(rhs.sInternalType), sInternalURL(rhs.sInternalURL), upBody()
{
    if (rhs.upBody.pText && rhs.upBody.pText[0]) {
        size_t uiSize = strlen(rhs.upBody.pText) + 1;
        char* pNew = (char*)::operator new[](uiSize);
        upBody.Reset(pNew);
        strcpy_s(upBody.pText, uiSize, rhs.upBody.pText);
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_BSLegalDocument

// @f4 0x14256c470
namespace ns_BSPlatform_BSLegalDocument_operator_assign_BSLegalDocument {
// src: PC_PDB_2019 0x14256c470

extern char string_2;

class DynamicMemoryManagementPol
{
};

template <typename T, int N, typename Pol>
class BSStringT
{
public:
    bool Set(const T* text, size_t length);
    const T* Get() const { return m_pData ? m_pData : &string_2; }

private:
    T* m_pData;
    uint32_t m_uiLength;
    uint32_t m_uiCapacity;
};

namespace BSPlatform
{
class BSLegalDocument
{
public:
    enum DocumentType
    {
        kDocumentTypeNone = 0
    };

    BSLegalDocument& operator=(const BSLegalDocument& rhs);

private:
    int iDocumentId;
    DocumentType eType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
    std::unique_ptr<char[]> upBody;
};

BSLegalDocument& BSLegalDocument::operator=(const BSLegalDocument& rhs)
{
    if (this != &rhs)
    {
        iDocumentId = rhs.iDocumentId;
        eType = rhs.eType;
        BSStringT<char, -1, DynamicMemoryManagementPol>* pName = &sInternalName;
        pName->Set(rhs.sInternalName.Get(), 0);
        sInternalType.Set(rhs.sInternalType.Get(), 0);
        sInternalURL.Set(rhs.sInternalURL.Get(), 0);
        if (rhs.upBody && *rhs.upBody.get())
        {
            size_t length = strlen(rhs.upBody.get()) + 1;
            upBody.reset(new char[length]);
            strcpy_s(upBody.get(), length, rhs.upBody.get());
        }
        else
        {
            upBody.reset();
        }
    }
    return *this;
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSLegalDocument_operator_assign_BSLegalDocument

// @f4 0x14256c5a0
namespace ns_BSPlatform_BSLegalDocument_ctor_BSLegalDocument_2 {
uint32_t * BSPlatform_BSLegalDocument_ctor_BSLegalDocument_2(uint32_t *argument1,uint32_t *argument2)

{

  uint64_t value1;

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  *(uint64_t *)(argument1 + 2) = 0;

  *(uint16_t *)(argument1 + 4) = *(uint16_t *)(argument2 + 4);

  *(uint16_t *)((int64_t)argument1 + 0x12) = *(uint16_t *)((int64_t)argument2 + 0x12);

  value1 = *(uint64_t *)(argument2 + 2);

  *(uint64_t *)(argument2 + 2) = 0;

  *(uint64_t *)(argument1 + 2) = value1;

  argument2[4] = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint16_t *)(argument1 + 8) = *(uint16_t *)(argument2 + 8);

  *(uint16_t *)((int64_t)argument1 + 0x22) = *(uint16_t *)((int64_t)argument2 + 0x22);

  value1 = *(uint64_t *)(argument2 + 6);

  *(uint64_t *)(argument2 + 6) = 0;

  *(uint64_t *)(argument1 + 6) = value1;

  argument2[8] = 0;

  *(uint64_t *)(argument1 + 10) = 0;

  *(uint16_t *)(argument1 + 0xc) = *(uint16_t *)(argument2 + 0xc);

  *(uint16_t *)((int64_t)argument1 + 0x32) = *(uint16_t *)((int64_t)argument2 + 0x32);

  value1 = *(uint64_t *)(argument2 + 10);

  *(uint64_t *)(argument2 + 10) = 0;

  *(uint64_t *)(argument1 + 10) = value1;

  argument2[0xc] = 0;

  value1 = *(uint64_t *)(argument2 + 0xe);

  *(uint64_t *)(argument2 + 0xe) = 0;

  *(uint64_t *)(argument1 + 0xe) = value1;

  return argument1;

}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_BSLegalDocument_2

// @f4 0x14256c630
namespace ns_BSPlatform_BSLegalDocument_operator_assign_BSLegalDocument_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

void* operator_delete_array(void*, Object3*, void*);

void* BSPlatform_BSLegalDocument_operator_assign(Object2* rhs, Object* apArg1)
{
    if ((void*)rhs != (void*)apArg1)
    {
        rhs->m0 = apArg1->m0;
        rhs->m4 = apArg1->m4;
        void* value = apArg1->m8;
        apArg1->m8 = rhs->m8;
        rhs->m8 = value;
        int value3 = (&apArg1->m10)[0];
        (&apArg1->m10)[0] = (&rhs->m10)[0];
        (&rhs->m10)[0] = value3;
        int value5 = apArg1->m12;
        apArg1->m12 = rhs->m12;
        rhs->m12 = value5;
        void* value7 = (&apArg1->m18)[0];
        (&apArg1->m18)[0] = (&rhs->m18)[0];
        (&rhs->m18)[0] = value7;
        int value9 = apArg1->m20;
        apArg1->m20 = rhs->m20;
        rhs->m20 = value9;
        int value11 = (&apArg1->m22)[0];
        (&apArg1->m22)[0] = (&rhs->m22)[0];
        (&rhs->m22)[0] = value11;
        void* value13 = apArg1->m28;
        apArg1->m28 = rhs->m28;
        rhs->m28 = value13;
        int value15 = (&apArg1->m30)[0];
        (&apArg1->m30)[0] = (&rhs->m30)[0];
        (&rhs->m30)[0] = value15;
        int value17 = apArg1->m32;
        apArg1->m32 = rhs->m32;
        rhs->m32 = value17;
        if ((void*)&rhs->m38 != (void*)&apArg1->m38)
        {
            Object3* sub = (Object3*)&apArg1->m38;
            void* value20 = sub->m0;
            sub->m0 = 0;
            Object4* sub2 = (Object4*)&rhs->m38;
            if ((void*)value20 != (void*)sub2->m0)
            {
                operator_delete_array(sub2->m0, sub, value);
                sub2->m0 = value20;
            }
        }
    }
    return rhs;
}
}   // namespace ns_BSPlatform_BSLegalDocument_operator_assign_BSLegalDocument_2

// @f4 0x14256c740
namespace ns_BSPlatform_BSLegalDocument_SetDocument {
// src: PC_PDB_2019 0x14256c740
struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* apThis, const char* apText, size_t auiLen);

namespace bnet {
struct FixedString70 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[70];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString32 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[32];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString40 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[40];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct LegalDocumentContent {
    unsigned __int64 unk00;
    const char* pText;
};
class LegalDocument {
public:
    int m_id;
    FixedString70 m_url;
    FixedString32 m_type;
    FixedString40 m_name;
    LegalDocumentContent* m_docContent;
    unsigned __int64 unk100;
    bool m_contentDownloaded;
};
}

namespace BSPlatform {
class BSLegalDocument {
public:
    void SetDocument(const bnet::LegalDocument& arLegalDocument);
    enum DocumentType { DOCUMENT_TYPE_NONE };
    void Clear();
    int iDocumentId;
    DocumentType eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    char* upBody;
private:
    DocumentType GetDocumentType(const char* apType) const;
};
}

void BSPlatform::BSLegalDocument::SetDocument(const bnet::LegalDocument& arLegalDocument)
{
    Clear();
    iDocumentId = arLegalDocument.m_id;
    eType = GetDocumentType(arLegalDocument.m_type.c_str());
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sInternalName, arLegalDocument.m_name.c_str(), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sInternalType, arLegalDocument.m_type.c_str(), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sInternalURL, arLegalDocument.m_url.c_str(), 0);
    if (arLegalDocument.m_contentDownloaded) {
        const bnet::LegalDocumentContent* pContent = arLegalDocument.m_docContent;
        if (pContent && pContent->pText && pContent->pText[0]) {
            size_t uiSize = strlen(pContent->pText) + 1;
            char* pNew = (char*)::operator new[](uiSize);
            if (pNew != upBody) {
                ::operator delete[](upBody);
                upBody = pNew;
            }
            strcpy_s(upBody, uiSize, pContent->pText);
        }
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_SetDocument

// @f4 0x14256c870
namespace ns_BSPlatform_BSLegalDocument_Clear {
// Two reference-counted words, the pair that forms an engine string.  src: reasoned name
struct String16 {
    uint64_t first;    // 0x00
    uint64_t second;   // 0x08
};

// The object this reset runs on.  src: reasoned name
struct ResetTarget {
    int32_t field00;   // 0x00
    int32_t field04;   // 0x04
    String16 string08; // 0x08
    String16 string18; // 0x18
    String16 string28; // 0x28
    void* pointer38;   // 0x38
};

extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* string, const char* text, void* allocator);
extern "C" void operator_delete_array(void* object);

// Clears the object back to its default state.  src: reasoned name
void ResetTarget_Reset(ResetTarget* target)
{
    target->field00 = -1;
    target->field04 = 5;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->string08, "", 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->string18, "", 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->string28, "", 0);
    if (target->pointer38 != 0) {
        operator_delete_array(target->pointer38);
        target->pointer38 = 0;
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_Clear

// @f4 0x14256c8f0
namespace ns_BSPlatform_BSLegalDocument_GetDocumentType {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" const char string_2692[];
extern "C" const char string_2693[];
extern "C" const char string_2694[];
extern "C" const char string_2695[];
extern "C" const char string_2696[];

extern "C" int BSPlatform_BSLegalDocument_GetDocumentType(const char* self, const char* name)
{
    int result = 5;
    if (name != nullptr && name[0] != '\0') {
        if (_stricmp(name, string_2692) == 0) {
            return 0;
        }
        if (_stricmp(name, string_2693) == 0) {
            return 1;
        }
        if (_stricmp(name, string_2694) == 0) {
            return 2;
        }
        if (_stricmp(name, string_2695) == 0) {
            return 3;
        }
        if (_stricmp(name, string_2696) == 0) {
            result = 4;
        }
    }
    return result;
}
}   // namespace ns_BSPlatform_BSLegalDocument_GetDocumentType

// @f4 0x14256ca60
namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_operator_assign {
void operator_delete_array(void* object);

// Moves the object the source holder owns into the target holder: the source is cleared, and the target's old object
// is released with operator_delete_array unless it is the same one. Returns the target.
void** std_unique_ptr_char_0_std_default_delete_char_0_operator_assign(void** target, void** source)
{
    if (target != source) {
        void* moved = *source;
        *source = 0;
        if (moved != *target) {
            operator_delete_array(*target);
            *target = moved;
        }
    }
    return target;
}
}   // namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_operator_assign

// @f4 0x14256cbf0
namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_reset_nullptr_t {
void operator_delete_array(void* object);

// Releases the object the holder points to with operator_delete_array and clears the holder.
void std_unique_ptr_char_0_std_default_delete_char_0_reset_nullptr_t(void** holder)
{
    if (*holder) {
        operator_delete_array(*holder);
        *holder = 0;
    }
}
}   // namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_reset_nullptr_t

// @f4 0x14256cc20
namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_reset_char {
void operator_delete_array(void* object);

// Replaces the object the holder points to: releases the old one with operator_delete_array unless it is the same one.
void std_unique_ptr_char_0_std_default_delete_char_0_reset_char(void** holder, void* object)
{
    if (object != *holder) {
        operator_delete_array(*holder);
        *holder = object;
    }
}
}   // namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_reset_char
