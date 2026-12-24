// Functions of bnet/SessionValidateConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "Setting.h"
#include <chrono>

// @f4 0x1426c5510
namespace ns_bnet_SessionValidateConverter_CreateValidateSessionData {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_14(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // Appends text (FixedString::Append).
    void bnet_impl_detail_FixedString_Append_14(const char* apText, size_t auiLength);
    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

namespace _detail {

template <class T, int Capacity, int A, int B, class Allocator> class FixedString;

}  // namespace _detail

typedef _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > ShortString;

}  // namespace _impl

struct StringRef;

}  // namespace bnet

// Parses a \u escape at the text into the string; returns how many characters it used.
size_t bnet_impl_StringUtil_UTF16toUTF8_4(const char* apText, int aiLength, bnet::_impl::ShortString* apString);
// The character an escape letter stands for.
char bnet_JsonSubString_GetSpecialChar(char acLetter);

namespace bnet {
namespace _impl {
namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    FixedString(FixedString& arOther);
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const T* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    friend void UnescapeInto(const StringRef& arView, ShortString& arString);

private:
    void Append(const T* apText, size_t auiLength);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > NameString;

}  // namespace _impl
}  // namespace bnet

// An id string.  src: f4decomp_symbols.json (its move constructor)
struct FixedString_1426a90a0 {
    FixedString_1426a90a0(FixedString_1426a90a0& arOther);
    FixedString_1426a90a0(FixedString_1426a90a0&& arOther);
    ~FixedString_1426a90a0()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

namespace bnet {

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into an id string.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(FixedString_1426a90a0* apString) const;
    // Copies into a name string.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(_impl::NameString* apString) const;
    // The text as a name string.
    _impl::NameString bnet_JsonSubString_str_8() const;
    // The text as a short string.
    _impl::ShortString bnet_JsonSubString_str_9() const;
    // The text as an id string.
    FixedString_1426a90a0 bnet_JsonSubString_str_10() const;

    const char* pText;
    size_t uiLength;
};

namespace _impl {
namespace _detail {

// Unescapes the text into the string (UnescapeString for this string type).
__forceinline void UnescapeInto(const StringRef& arView, ShortString& arString)
{
    const char* pText = arView.pText;
    const char* pEnd = arView.pText + arView.uiLength;
    bool bEscaped = false;
    for (; pText != pEnd; ++pText) {
        char cChar;
        if (bEscaped) {
            if (*pText == 'u') {
                pText += bnet_impl_StringUtil_UTF16toUTF8_4(pText - 1, 6, &arString) - 2;
                bEscaped = false;
                continue;
            }
            bEscaped = false;
            cChar = bnet_JsonSubString_GetSpecialChar(*pText);
        } else if (*pText == '\\') {
            bEscaped = true;
            continue;
        } else {
            cChar = *pText;
        }
        arString.Append(&cChar, 1);
    }
}

}  // namespace _detail
}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named object child.
    ErrorCode GetNode(const char* apName, const ElementNode** appNode) const;
    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
};

typedef _impl::TextBuffer<0x200> ErrorText;

}  // namespace bnet

// A point in time, in ticks.
class Unknown_Time {
public:
    int64_t Ticks() const { return m_iTicks; }

private:
    int64_t m_iTicks;
};

// Reads times from the reply, reporting a missing one.
struct Unknown_ConvertTime {
    // Reads the named seconds-from-now child as a time; zero when it is missing.
    Unknown_Time bnet_SessionValidateConverter_CreateValidateSessionData_helper(const char* apName) const;

    const bnet::ElementNode* pNode;
    bnet::ErrorText* pErrorText;
};

// An external account: name, platform, id and secondary id.  src: layout from the code
class Unknown_ExternalAccount {
public:
    // Builds the account from its strings (the constructor).
    static Unknown_ExternalAccount bnet_SessionExternalAccountInfo_ctor(bnet::_impl::NameString aName, bnet::_impl::ShortString aPlatform,
        FixedString_1426a90a0 aId, FixedString_1426a90a0 aSecondaryId);
    __forceinline ~Unknown_ExternalAccount() { bnet_SessionExternalAccountInfo_dtor(); }

    // Copies the account (operator=).
    void bnet_SessionExternalAccountInfo_operator_assign(const Unknown_ExternalAccount& arOther);
    // Destroys the strings.
    void bnet_SessionExternalAccountInfo_dtor();

private:
    char acData[0x130];
};

// Reads the named time's ticks.
__forceinline int64_t GetTicks(const Unknown_ConvertTime& arConvert, const char* apName)
{
    Unknown_Time kTime = arConvert.bnet_SessionValidateConverter_CreateValidateSessionData_helper(apName);
    return kTime.Ticks();
}

// A validated session.  src: layout from the code
struct Unknown_Session {
    FixedString_1426a90a0 kToken;                   // 000
    FixedString_1426a90a0 kMasterAccountId;         // 048
    bnet::_impl::NameString kUsername;              // 090
    bnet::_impl::NameString kApplicationId;         // 0f0
    char acUnk150[0x18];                            // 150
    int iLanguage;                                  // 168
    int iScope;                                     // 16c
    Unknown_ExternalAccount kExternal;            // 170
};

// Formats into the error text.
void bnet_impl_detail_FixedString_format_8(bnet::ErrorText* apText, const char* apFormat, ...);
// The scope flags of a scope string.
int bnet_SessionType_AccountScopeStringToEnum(const char* apScope);
// The language code of a language name.
int bnet_LanguageStringToEnum(const char* apLanguage);

// The field names, the caller's name, the "not found" formats.
extern const char string_3084[];
extern const char string_3085[];
extern const char string_3092[];
extern const char string_3088[];
extern const char string_3091[];
extern const char string_3093[];
extern const char string_3090[];
extern const char string_560[];
extern const char string_3086[];
extern const char string_3087[];
extern const char string_3094[];
extern const char string_3095[];
extern const char string_2935[];
extern const char string_2967[];
extern const char string_3089[];
extern const char string_557[];
extern const char string_1717[];
extern const char string_3096[];

// Reads a validated session: token, names, scope, language, the external account and the times.
// src: reasoned from the code (bnet SDK ConvertValidateSession, named by its own error text)
void bnet_SessionValidateConverter_CreateValidateSessionData(const bnet::ElementNode* apNode, Unknown_Session* apSession, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    {
        bnet::StringRef kValue;
        if (apNode->GetString(string_557, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(&apSession->kToken);
            kValue.clear();
            if (apNode->GetString(string_2935, &kValue) == bnet::ElementNode::kOK) {
                kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(&apSession->kUsername);
                kValue.clear();
                if (apNode->GetString(string_3085, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(&apSession->kApplicationId);
                } else {
                    bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_3085);
                    *apError = 0x0002000000000005ull;
                    return;
                }
            } else {
                bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_2935);
                *apError = 0x0002000000000005ull;
                return;
            }
        } else {
            bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_557);
            *apError = 0x0002000000000005ull;
            return;
        }
        kValue.clear();
        if (apNode->GetString(string_3086, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(&apSession->kMasterAccountId);
        } else {
            bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_3086);
            *apError = 0x0002000000000005ull;
        }
        {
            bnet::_impl::ShortString kScope;
            kValue.clear();
            if (apNode->GetString(string_3087, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kScope);
                apSession->iScope = bnet_SessionType_AccountScopeStringToEnum(kScope.c_str());
            } else {
                bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_3087);
                *apError = 0x0002000000000005ull;
                return;
            }
        }
        {
            bnet::_impl::ShortString kLanguage;
            kValue.clear();
            if (apNode->GetString(string_560, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kLanguage);
            } else {
                bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, string_3084, string_560);
                *apError = 0x0002000000000005ull;
            }
            apSession->iLanguage = bnet_LanguageStringToEnum(kLanguage.c_str());
        }
    }
    {
        const bnet::ElementNode* pExternal;
        if (apNode->GetNode(string_3088, &pExternal) != bnet::ElementNode::kOK) {
            *apError = 0x0002000000000005ull;
            *apErrorText = string_3089;
        }
        bnet::StringRef kUsername;
        pExternal->GetString(string_3090, &kUsername);
        bnet::StringRef kPlatform;
        pExternal->GetString(string_3091, &kPlatform);
        bnet::StringRef kAccountId;
        pExternal->GetString(string_3092, &kAccountId);
        bnet::StringRef kSecondaryId;
        pExternal->GetString(string_3093, &kSecondaryId);
        Unknown_ExternalAccount kAccount = Unknown_ExternalAccount::bnet_SessionExternalAccountInfo_ctor(
            kUsername.bnet_JsonSubString_str_8(), kPlatform.bnet_JsonSubString_str_9(), kAccountId.bnet_JsonSubString_str_10(), kSecondaryId.bnet_JsonSubString_str_10());
        apSession->kExternal.bnet_SessionExternalAccountInfo_operator_assign(kAccount);
        {
            Unknown_ConvertTime kConvertTime = { apNode, apErrorText };
            int64_t iExpire = GetTicks(kConvertTime, string_3094);
            if (iExpire == 0) {
                *apError = 0x0002000000000005ull;
            } else if (GetTicks(kConvertTime, string_1717) == 0) {
                *apError = 0x0002000000000005ull;
            } else {
                int64_t iRefresh = GetTicks(kConvertTime, string_3095);
                if (iRefresh == 0) {
                    *apError = 0x0002000000000005ull;
                } else if (iExpire < iRefresh) {
                    *apErrorText = string_3096;
                    *apError = 0x0002000000000006ull;
                } else {
                    *apError = 0;
                }
            }
        }
    }
}
}   // namespace ns_bnet_SessionValidateConverter_CreateValidateSessionData
