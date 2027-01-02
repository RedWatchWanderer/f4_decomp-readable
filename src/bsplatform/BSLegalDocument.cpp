// Functions of bsplatform/BSLegalDocument in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "enums/BSPlatform_BSLegalDocument_DocumentType.h"
#include "layout/std_unique_ptr_char_0.h"

// @f4 0x14256c220  bsplatform/BSLegalDocument.cpp:36
namespace ns_BSPlatform_BSLegalDocument_ctor {
// src: PC_PDB_2019 0x14256c220 (BSPlatform::BSLegalDocument::BSLegalDocument, BSPlatform/BSLegalDocument.cpp)
// Default legal document: no id (-1), type 5 (unset), empty name/type/URL strings and no body.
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
    BSStringT() : pString(0), sLen(0), sMaxLen(0) { Set(""); }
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
            LEGAL_OTHER = 5
        };

        BSLegalDocument();
        int iDocumentId;                                                    // 00
        DocumentType eType;                                                 // 04
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;     // 08
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;     // 18
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;      // 28
        std::unique_ptr<char[]> upBody;                                     // 38
    };

    BSLegalDocument::BSLegalDocument() : iDocumentId(-1), eType(LEGAL_OTHER)
    {
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor

// @f4 0x14256c2b0  bsplatform/BSLegalDocument.cpp:50
namespace ns_BSPlatform_BSLegalDocument_ctor_bnet {
namespace bnet
{
    class LegalDocument;
}


template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The owning pointer of the document's body.
struct std_unique_ptr_char_0
{
    std_unique_ptr_char_0() : _Myptr(nullptr) {}
    ~std_unique_ptr_char_0();

    char* _Myptr;
};

namespace BSPlatform
{
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
            LEGAL_OTHER = 5
        };

        BSLegalDocument(const bnet::LegalDocument& arLegalDocument);
        void SetDocument(const bnet::LegalDocument& arLegalDocument);

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        std_unique_ptr_char_0 upBody;
    };
}


template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    pString = 0;
    *(uint32_t*)&sLen = 0;
    Set("", 0);
}

// src: PC_PDB_2019 0x14256c2b0
BSPlatform::BSLegalDocument::BSLegalDocument(const bnet::LegalDocument& arLegalDocument)
    : iDocumentId(-1),
      eType(LEGAL_OTHER),
      sInternalName(),
      sInternalType(),
      sInternalURL(),
      upBody()
{
    SetDocument(arLegalDocument);
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_bnet

// @f4 0x14256c360  bsplatform/BSLegalDocument.cpp:65
namespace ns_BSPlatform_BSLegalDocument_ctor_2 {
// src: PC_PDB_2019 0x14256c360

struct BSStringT;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* apThis, const char* apText, size_t auiLen);
void BSTObjectArena_dtor_part(BSStringT* apThis);

struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT(const BSStringT& arOther) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, arOther.pString ? arOther.pString : "", 0);
    }
    ~BSStringT() { BSTObjectArena_dtor_part(this); }
};

// The owning pointer of the document's body.
struct std_unique_ptr_char_0 {
    char* _Myptr;

    std_unique_ptr_char_0() : _Myptr(0) {}
    ~std_unique_ptr_char_0();
    void Reset(char* apNew) {
        if (apNew != _Myptr) {
            ::operator delete[](_Myptr);
            _Myptr = apNew;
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
    std_unique_ptr_char_0 upBody;
};
}

BSPlatform::BSLegalDocument::BSLegalDocument(const BSLegalDocument& rhs)
    : iDocumentId(rhs.iDocumentId), eType(rhs.eType), sInternalName(rhs.sInternalName),
      sInternalType(rhs.sInternalType), sInternalURL(rhs.sInternalURL), upBody()
{
    if (rhs.upBody._Myptr && rhs.upBody._Myptr[0]) {
        size_t length = strlen(rhs.upBody._Myptr) + 1;
        char* pNew = (char*)::operator new[](length);
        upBody.Reset(pNew);
        strcpy_s(upBody._Myptr, length, rhs.upBody._Myptr);
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_ctor_2

// @f4 0x14256c470  bsplatform/BSLegalDocument.cpp:81
namespace ns_BSPlatform_BSLegalDocument_operator_assign {
// src: PC_PDB_2019 0x14256c470


template <typename T, int N, typename Pol>
class BSStringT
{
public:
    bool Set(const T* text, size_t length);
    const T* Get() const { return m_pData ? m_pData : ""; }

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
        LEGAL_TERMS_OF_SERVICE = 0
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
}   // namespace ns_BSPlatform_BSLegalDocument_operator_assign

// @f4 0x14256c5a0  bsplatform/BSLegalDocument.cpp:118
namespace BSPlatform
{
struct BSLegalDocument
{
    char pad0[0x8];
    uint64_t sInternalName_pString; // +0x8
    unsigned short sInternalName_sLen; // +0x10
    char pad12[0x6];
    uint64_t sInternalType_pString; // +0x18
    unsigned short sInternalType_sLen; // +0x20
    char pad22[0x6];
    uint64_t sInternalURL_pString; // +0x28
    unsigned short sInternalURL_sLen; // +0x30
    char pad32[0x6];
    uint64_t upBody__Myptr; // +0x38
};
}

uint32_t * BSPlatform_BSLegalDocument_ctor_3(uint32_t *self,uint32_t *rhs)
{
  BSPlatform::BSLegalDocument* pThis = reinterpret_cast<BSPlatform::BSLegalDocument*>(self);
  *self = *rhs;
  self[1] = rhs[1];
  pThis->sInternalName_pString = 0;
  pThis->sInternalName_sLen = *(uint16_t *)(rhs + 4);
  *(uint16_t *)((int64_t)self + 0x12) = *(uint16_t *)((int64_t)rhs + 0x12);
  uint64_t value1 = *(uint64_t *)(rhs + 2);
  *(uint64_t *)(rhs + 2) = 0;
  pThis->sInternalName_pString = value1;
  rhs[4] = 0;
  pThis->sInternalType_pString = 0;
  pThis->sInternalType_sLen = *(uint16_t *)(rhs + 8);
  *(uint16_t *)((int64_t)self + 0x22) = *(uint16_t *)((int64_t)rhs + 0x22);
  value1 = *(uint64_t *)(rhs + 6);
  *(uint64_t *)(rhs + 6) = 0;
  pThis->sInternalType_pString = value1;
  rhs[8] = 0;
  pThis->sInternalURL_pString = 0;
  pThis->sInternalURL_sLen = *(uint16_t *)(rhs + 0xc);
  *(uint16_t *)((int64_t)self + 0x32) = *(uint16_t *)((int64_t)rhs + 0x32);
  value1 = *(uint64_t *)(rhs + 10);
  *(uint64_t *)(rhs + 10) = 0;
  pThis->sInternalURL_pString = value1;
  rhs[0xc] = 0;
  value1 = *(uint64_t *)(rhs + 0xe);
  *(uint64_t *)(rhs + 0xe) = 0;
  pThis->upBody__Myptr = value1;
  return self;
}

// @f4 0x14256c630  bsplatform/BSLegalDocument.cpp:126
namespace ns_BSPlatform_BSLegalDocument_operator_assign_2 {
struct Object;
struct BSPlatform_BSLegalDocument;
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

struct BSPlatform_BSLegalDocument
{
    int iDocumentId; // +0x0
    int eType; // +0x4
    void* sInternalName_pString; // +0x8
    unsigned short sInternalName_sLen; // +0x10
    unsigned short sInternalName_sMaxLen; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short sInternalType_sLen; // +0x20
    unsigned short sInternalType_sMaxLen; // +0x22
    uint8_t pad24[0x4];
    void* sInternalURL_pString; // +0x28
    unsigned short sInternalURL_sLen; // +0x30
    unsigned short sInternalURL_sMaxLen; // +0x32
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

void* BSPlatform_BSLegalDocument_operator_assign(BSPlatform_BSLegalDocument* rhs, Object* apArg1)
{
    if (rhs != (void*)apArg1)
    {
        rhs->iDocumentId = apArg1->m0;
        rhs->eType = apArg1->m4;
        void* value = apArg1->m8;
        apArg1->m8 = rhs->sInternalName_pString;
        rhs->sInternalName_pString = value;
        int value3 = (&apArg1->m10)[0];
        (&apArg1->m10)[0] = (&rhs->sInternalName_sLen)[0];
        (&rhs->sInternalName_sLen)[0] = value3;
        int value5 = apArg1->m12;
        apArg1->m12 = rhs->sInternalName_sMaxLen;
        rhs->sInternalName_sMaxLen = value5;
        void* value7 = (&apArg1->m18)[0];
        (&apArg1->m18)[0] = (&rhs->m18)[0];
        (&rhs->m18)[0] = value7;
        int value9 = apArg1->m20;
        apArg1->m20 = rhs->sInternalType_sLen;
        rhs->sInternalType_sLen = value9;
        int value11 = (&apArg1->m22)[0];
        (&apArg1->m22)[0] = (&rhs->sInternalType_sMaxLen)[0];
        (&rhs->sInternalType_sMaxLen)[0] = value11;
        void* value13 = apArg1->m28;
        apArg1->m28 = rhs->sInternalURL_pString;
        rhs->sInternalURL_pString = value13;
        int value15 = (&apArg1->m30)[0];
        (&apArg1->m30)[0] = (&rhs->sInternalURL_sLen)[0];
        (&rhs->sInternalURL_sLen)[0] = value15;
        int value17 = apArg1->m32;
        apArg1->m32 = rhs->sInternalURL_sMaxLen;
        rhs->sInternalURL_sMaxLen = value17;
        if ((void*)&rhs->m38 != (void*)&apArg1->m38)
        {
            Object3* sub = (Object3*)&apArg1->m38;
            void* value20 = sub->m0;
            sub->m0 = 0;
            Object4* sub2 = (Object4*)&rhs->m38;
            if (value20 != sub2->m0)
            {
                operator_delete_array(sub2->m0, sub, value);
                sub2->m0 = value20;
            }
        }
    }
    return rhs;
}
}   // namespace ns_BSPlatform_BSLegalDocument_operator_assign_2

// @f4 0x14256c740  bsplatform/BSLegalDocument.cpp:147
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
    const char* m_dynamicBuffer__Myfirst;
    unsigned __int64 m_dynamicBuffer__Mylast;
    const char* m_dynamicBuffer__Myend;
    unsigned __int64 m_length;
    char m_buffer[70];
    const char* c_str() const { return m_dynamicBuffer__Myend == m_dynamicBuffer__Myfirst ? m_buffer : m_dynamicBuffer__Myfirst; }
};
struct FixedString32 {
    const char* m_dynamicBuffer__Myfirst;
    unsigned __int64 m_dynamicBuffer__Mylast;
    const char* m_dynamicBuffer__Myend;
    unsigned __int64 m_length;
    char m_buffer[32];
    const char* c_str() const { return m_dynamicBuffer__Myend == m_dynamicBuffer__Myfirst ? m_buffer : m_dynamicBuffer__Myfirst; }
};
struct FixedString40 {
    const char* m_dynamicBuffer__Myfirst;
    unsigned __int64 m_dynamicBuffer__Mylast;
    const char* m_dynamicBuffer__Myend;
    unsigned __int64 m_length;
    char m_buffer[40];
    const char* c_str() const { return m_dynamicBuffer__Myend == m_dynamicBuffer__Myfirst ? m_buffer : m_dynamicBuffer__Myfirst; }
};
struct LegalDocumentContent {
    unsigned __int64 m_buffer_m_pool;
    const char* m_buffer_m_buffer;
};
class LegalDocument {
public:
    int m_id;
    FixedString70 m_url;
    FixedString32 m_type;
    FixedString40 m_name;
    LegalDocumentContent* m_docContent;
    unsigned __int64 m_docContent_m_deleter;
    bool m_contentDownloaded;
};
}

namespace BSPlatform {
class BSLegalDocument {
public:
    void SetDocument(const bnet::LegalDocument& arLegalDocument);
    enum DocumentType { LEGAL_TERMS_OF_SERVICE };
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
        const bnet::LegalDocumentContent* pcontent = arLegalDocument.m_docContent;
        if (pcontent && pcontent->m_buffer_m_buffer && pcontent->m_buffer_m_buffer[0]) {
            size_t length = strlen(pcontent->m_buffer_m_buffer) + 1;
            char* pNew = (char*)::operator new[](length);
            if (pNew != upBody) {
                ::operator delete[](upBody);
                upBody = pNew;
            }
            strcpy_s(upBody, length, pcontent->m_buffer_m_buffer);
        }
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_SetDocument

// @f4 0x14256c870  bsplatform/BSLegalDocument.cpp:176
namespace ns_BSPlatform_BSLegalDocument_Clear {
// Two reference-counted words, the pair that forms an engine string.  src: reasoned name
struct String16 {
    uint64_t pString;    // 0x00
    uint64_t second;   // 0x08
};

// The object this reset runs on.  src: reasoned name
struct BSPlatform_BSLegalDocument {
    int32_t iDocumentId;   // 0x00
    int32_t eType;   // 0x04
    String16 sInternalName; // 0x08
    String16 sInternalType; // 0x18
    String16 sInternalURL; // 0x28
    void* upBody;   // 0x38
};

extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* string, const char* text, void* allocator);
extern "C" void operator_delete_array(void* object);

// Clears the object back to its default state.  src: reasoned name
void ResetTarget_Reset(BSPlatform_BSLegalDocument* target)
{
    target->iDocumentId = -1;
    target->eType = 5;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->sInternalName, "", 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->sInternalType, "", 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&target->sInternalURL, "", 0);
    if (target->upBody != 0) {
        operator_delete_array(target->upBody);
        target->upBody = 0;
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_Clear

// @f4 0x14256c8f0  bsplatform/BSLegalDocument.cpp:193
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);


extern "C" int BSPlatform_BSLegalDocument_GetDocumentType(const char* self, const char* apTypeString)
{
    int edocumentType = BSPlatform::BSLegalDocument_DocumentType::LEGAL_OTHER;
    if (apTypeString != nullptr && apTypeString[0] != '\0') {
        if (_stricmp(apTypeString, "ToS") == 0) {
            return BSPlatform::BSLegalDocument_DocumentType::LEGAL_TERMS_OF_SERVICE;
        }
        if (_stricmp(apTypeString, "CoC") == 0) {
            return BSPlatform::BSLegalDocument_DocumentType::LEGAL_CODE_OF_CONDUCT;
        }
        if (_stricmp(apTypeString, "PP") == 0) {
            return BSPlatform::BSLegalDocument_DocumentType::LEGAL_PRIVACY_POLICY;
        }
        if (_stricmp(apTypeString, "EULA") == 0) {
            return BSPlatform::BSLegalDocument_DocumentType::LEGAL_EULA;
        }
        if (_stricmp(apTypeString, "BETA") == 0) {
            edocumentType = BSPlatform::BSLegalDocument_DocumentType::LEGAL_BETA;
        }
    }
    return edocumentType;
}

// @f4 0x14256ca60  VC/Memory:1517
void operator_delete_array(void* object);

// Moves the object the source holder owns into the target holder: the source is cleared, and the target's old object
// is released with operator_delete_array unless it is the same one. Returns the target.
void** std_unique_ptr_char_0_std_default_delete_char_0_operator_assign(layout::std_unique_ptr_char_0* target, void** source)
{
    if (reinterpret_cast<void**>(target) != source) {
        void* moved = *source;
        *source = 0;
        if (moved != target->_Myptr) {
            operator_delete_array(target->_Myptr);
            target->_Myptr = reinterpret_cast<char*>(moved);
        }
    }
    return reinterpret_cast<void**>(target);
}

// @f4 0x14256cbf0  VC/Memory:1540
void operator_delete_array(void* object);

// Releases the object the holder points to with operator_delete_array and clears the holder.
void std_unique_ptr_char_0_std_default_delete_char_0_reset_nullptr_t(void** holder)
{
    if (*holder) {
        operator_delete_array(*holder);
        *holder = 0;
    }
}

// @f4 0x14256cc20  VC/Memory:1584
void operator_delete_array(void* object);

// Replaces the object the holder points to: releases the old one with operator_delete_array unless it is the same one.
void std_unique_ptr_char_0_std_default_delete_char_0_reset_BSLegalDocument(layout::std_unique_ptr_char_0* holder, void* object)
{
    if (object != holder->_Myptr) {
        operator_delete_array(holder->_Myptr);
        holder->_Myptr = reinterpret_cast<char*>(object);
    }
}

// @f4 0x142b40dc0  bscore/bscoremath.h:46
extern float DEG_1_BSLegalDocument;
extern float DEG_10_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_10_BSLegalDocument()
{
    DEG_10_BSLegalDocument = DEG_1_BSLegalDocument * 10.0f;
}

// @f4 0x142b40de0  bscore/bscoremath.h:53
extern float DEG_1_BSLegalDocument;
extern float DEG_120_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_120_BSLegalDocument()
{
    DEG_120_BSLegalDocument = DEG_1_BSLegalDocument * 120.0f;
}

// @f4 0x142b40e00  bscore/bscoremath.h:54
extern float DEG_1_BSLegalDocument;
extern float DEG_135_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_135_BSLegalDocument()
{
    DEG_135_BSLegalDocument = DEG_1_BSLegalDocument * 135.0f;
}

// @f4 0x142b40e20  bscore/bscoremath.h:55
extern float DEG_1_BSLegalDocument;
extern float DEG_150_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_150_BSLegalDocument()
{
    DEG_150_BSLegalDocument = DEG_1_BSLegalDocument * 150.0f;
}

// @f4 0x142b40e40  bscore/bscoremath.h:47
extern float DEG_1_BSLegalDocument;
extern float DEG_15_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_15_BSLegalDocument()
{
    DEG_15_BSLegalDocument = DEG_1_BSLegalDocument * 15.0f;
}

// @f4 0x142b40e60  bscore/bscoremath.h:56
extern float DEG_1_BSLegalDocument;
extern float DEG_180_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_180_BSLegalDocument()
{
    DEG_180_BSLegalDocument = DEG_1_BSLegalDocument * 180.0f;
}

// @f4 0x142b40e80  bscore/bscoremath.h:44
extern "C" float DEG_TO_RAD_BSLegalDocument;
extern "C" float DEG_1_BSLegalDocument;

void init_DEG_1_BSLegalDocument()
{
    float val = DEG_TO_RAD_BSLegalDocument;
    DEG_1_BSLegalDocument = val;
}

// @f4 0x142b40ea0  bscore/bscoremath.h:57
extern float DEG_1_BSLegalDocument;
extern float DEG_270_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_270_BSLegalDocument()
{
    DEG_270_BSLegalDocument = DEG_1_BSLegalDocument * 270.0f;
}

// @f4 0x142b40ec0  bscore/bscoremath.h:48
extern float DEG_1_BSLegalDocument;
extern float DEG_30_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_30_BSLegalDocument()
{
    DEG_30_BSLegalDocument = DEG_1_BSLegalDocument * 30.0f;
}

// @f4 0x142b40ee0  bscore/bscoremath.h:58
extern float DEG_1_BSLegalDocument;
extern float DEG_360_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_360_BSLegalDocument()
{
    DEG_360_BSLegalDocument = DEG_1_BSLegalDocument * 360.0f;
}

// @f4 0x142b40f00  bscore/bscoremath.h:49
extern float DEG_1_BSLegalDocument;
extern float DEG_45_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_45_BSLegalDocument()
{
    DEG_45_BSLegalDocument = DEG_1_BSLegalDocument * 45.0f;
}

// @f4 0x142b40f20  bscore/bscoremath.h:45
extern float DEG_1_BSLegalDocument;
extern float DEG_5_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_5_BSLegalDocument()
{
    DEG_5_BSLegalDocument = DEG_1_BSLegalDocument * 5.0f;
}

// @f4 0x142b40f40  bscore/bscoremath.h:50
extern float DEG_1_BSLegalDocument;
extern float DEG_60_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_60_BSLegalDocument()
{
    DEG_60_BSLegalDocument = DEG_1_BSLegalDocument * 60.0f;
}

// @f4 0x142b40f60  bscore/bscoremath.h:51
extern float DEG_1_BSLegalDocument;
extern float DEG_75_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_75_BSLegalDocument()
{
    DEG_75_BSLegalDocument = DEG_1_BSLegalDocument * 75.0f;
}

// @f4 0x142b40f80  bscore/bscoremath.h:52
extern float DEG_1_BSLegalDocument;
extern float DEG_90_BSLegalDocument;

// Derives one global setting from another at startup.
void init_DEG_90_BSLegalDocument()
{
    DEG_90_BSLegalDocument = DEG_1_BSLegalDocument * 90.0f;
}
