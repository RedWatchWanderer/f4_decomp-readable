// Functions of bnet/UserConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <vector>
#include <stddef.h>

// @f4 0x1426c6340
namespace ns_bnet_UserConverter_CreateBeamUserData {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void bnet_impl_detail_FixedString_Append_14(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_14(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// Decoded token bytes: a heap vector with inline room.
struct Unknown_Bytes {
    ~Unknown_Bytes()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiBuffer[0x450 / 8];
};

// The access token of an account.
class Unknown_Token {
public:
    ~Unknown_Token()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x460];
};

// The token, built by the SDK's out-of-line constructor.
class Unknown_TokenTemp_bnet_AccessToken_ctor : public Unknown_Token {
public:
    Unknown_TokenTemp_bnet_AccessToken_ctor(const Unknown_Bytes& arBytes, int aiKind);
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the text.
    Unknown_Bytes bnet_JsonSubString_str_6() const;
    // Copies into the account id.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(void* apId) const;
    // Copies into a short text.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x50>* apText) const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
    // Finds the named object child.
    ErrorCode bnet_ElementNode_GetNode(const char* apName, const ElementNode** appChild) const;
};

// A signed-in account.
class Unknown_Account {
public:
    // Takes the access token.
    void bnet_AccessToken_operator_assign(const Unknown_Token& arToken);

    char acHeader[0x478];
    char acId[0x48];                    // 478
    _impl::TextBuffer<0x50> kUsername;  // 4c0
};

// An owned object and its deleter, before a UniquePtr takes them.
template <class T> class UniquePtr;

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_pObject(0), m_pDeleter(0) {}
    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData(T* apObject);
};

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;
typedef bnet::UniquePtr<bnet::Unknown_Account> Unknown_AccountPtr;

// The reply's field names and their "... not found in Json" messages.
extern const char string_2915[];
extern const char string_2916[];
extern const char string_2937[];
extern const char string_2938[];
extern const char string_557[];
extern const char string_3097[];
extern const char string_2935[];
extern const char string_3098[];

// Makes a new account.
bnet::Unknown_Account* bnet_impl_Memory_New_bnet_BeamUserData();

// Reads a sign-in reply: the access token and the account's id and username.
// src: reasoned from the code (bnet SDK sign-in reply parser)
Unknown_AccountPtr bnet_UserConverter_CreateBeamUserData(const bnet::ElementNode* apRoot, int aiKind, bnet::BNetError* apError,
    Unknown_ErrorText* apErrorText)
{
    *apError = bnet::BNET_OK;
    bnet::StringRef kToken;
    if (apRoot->GetString(string_2915, &kToken) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = string_2916;
        return Unknown_AccountPtr();
    }
    const bnet::ElementNode* pAccount;
    if (apRoot->bnet_ElementNode_GetNode(string_2937, &pAccount) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = string_2938;
        return Unknown_AccountPtr();
    }
    bnet::StringRef kId;
    if (pAccount->GetString(string_557, &kId) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = string_3097;
        return Unknown_AccountPtr();
    }
    bnet::StringRef kUsername;
    if (pAccount->GetString(string_2935, &kUsername) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = string_3098;
        return Unknown_AccountPtr();
    }
    bnet::Unknown_TokenTemp_bnet_AccessToken_ctor kAccessToken(kToken.bnet_JsonSubString_str_6(), aiKind);
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData<bnet::Unknown_Account> spAccount(bnet_impl_Memory_New_bnet_BeamUserData());
    bnet::Unknown_Account* pAccountInfo = spAccount.m_pObject;
    kId.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(pAccountInfo->acId);
    kUsername.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(&pAccountInfo->kUsername);
    pAccountInfo->bnet_AccessToken_operator_assign(kAccessToken);
    return static_cast<Unknown_AccountPtr&&>(spAccount);
}
}   // namespace ns_bnet_UserConverter_CreateBeamUserData

// @f4 0x1426c65f0
namespace ns_bnet_UserConverter_CreateExternalAccountInfo {
struct EscapedStringView
{
    const char* data;
    size_t length;
    EscapedStringView() : data(nullptr), length(0)
    {
    }
};
void UnescapeString(const EscapedStringView* view, void* output);
extern const char string_3099[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
namespace bnet
{
class ElementNode
{
public:
    int GetString(const char* key, EscapedStringView& view) const;
};
enum BNetError : uint64_t
{
    Success = 0,
    MissingAccountId = 0x2000000000005,
    InvalidCountry = 0x2000000000006
};
enum Country
{
    UnknownCountry = 237
};
template <class T, int Tag>
class Optional
{
public:
    void Set(T value)
    {
        if (m_hasData)
        {
            m_data = value;
        }
        else
        {
            ::new (static_cast<void*>(&m_data)) T(value);
            m_hasData = true;
        }
    }
private:
    union
    {
        T m_data;
    };
    bool m_hasData;
};
namespace _impl
{
template <class T>
class StdAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };
    T* allocate(size_t count);
    void deallocate(T* block, size_t)
    {
        bnet_impl_detail_ToValue_ctor_helper(block);
    }
};
namespace _detail
{
template <class Char, unsigned Capacity, unsigned Alignment, unsigned Flags, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_inline[0] = '\0';
        m_dynamicBuffer.clear();
    }
    void PushBack(Char value)
    {
        Append(&value, 1);
    }
    const Char* c_str() const
    {
        return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_inline;
    }
private:
    void Append(const Char* text, size_t count);
    std::vector<Char, Allocator> m_dynamicBuffer;
    size_t m_length;
    Char m_inline[Capacity];
};
}
template <unsigned Capacity, unsigned Alignment, unsigned Flags, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Alignment, Flags, Allocator>
{
};
typedef FixedString<32, 1, 1, StdAllocator<char> > AccountField;
typedef FixedString<64, 1, 1, StdAllocator<char> > CountryField;
typedef FixedString<512, 0, 0, StdAllocator<char> > ErrorMessage;
}
class ExternalAccountInfo
{
public:
    _impl::AccountField m_username;
    _impl::AccountField m_externalId;
    _impl::AccountField m_secondaryId;
    _impl::AccountField m_email;
    Optional<Country, 1> m_country;
};
class UserConverter
{
public:
    static void CreateExternalAccountInfo(const ElementNode& node, ExternalAccountInfo& info,
                                          BNetError& error, _impl::ErrorMessage& message);
};
}
ptrdiff_t bnet_impl_StringUtil_UTF16toUTF8_2(const char* escape, int length, bnet::_impl::CountryField* output);
char bnet_JsonSubString_GetSpecialChar(unsigned char code);
bnet::Country bnet_CountryStringToEnum(const char* country);
void bnet_impl_detail_FixedString_format_8(bnet::_impl::ErrorMessage* message, const char* format, ...);
inline void UnescapeString(const EscapedStringView& view, bnet::_impl::CountryField& country)
{
    const char* end = view.data + view.length;
    bool escaped = false;
    if (view.data != end)
    {
        for (const char* current = view.data; current != end; ++current)
        {
            char value;
            if (escaped)
            {
                const unsigned char code = *current;
                if (code == 'u')
                {
                    const ptrdiff_t consumed = bnet_impl_StringUtil_UTF16toUTF8_2(current - 1, 6, &country);
                    current += consumed - 2;
                    escaped = false;
                    continue;
                }
                escaped = false;
                value = bnet_JsonSubString_GetSpecialChar(code);
            }
            else
            {
                value = *current;
                if (value == '\\')
                {
                    escaped = true;
                    continue;
                }
            }
            country.PushBack(value);
        }
        __nop();
    }
}
// src: STRING "CreateExternalAccountInfo"
struct NodeReader
{
    const bnet::ElementNode* pNode;
    NodeReader(const bnet::ElementNode& aNode) : pNode(&aNode) {}
    int Find(const char* key, EscapedStringView& view) const { return pNode->GetString(key, view); }
};
void bnet::UserConverter::CreateExternalAccountInfo(const ElementNode& node, ExternalAccountInfo& info,
                                                  BNetError& error, _impl::ErrorMessage& message)
{
    // Q14: Both paths set the result after the country buffer has been released.
    NodeReader reader(node);
    BNetError result;
    EscapedStringView view;
    if (reader.Find("external_account_id", view) == 0)
    {
        UnescapeString(&view, &info.m_externalId);
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_username", view) == 0)
            UnescapeString(&view, &info.m_username);
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_email", view) == 0)
            UnescapeString(&view, &info.m_email);
        _impl::AccountField& secondaryField = info.m_secondaryId;
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_secondary_id", view) == 0)
            UnescapeString(&view, &secondaryField);
        {
            _impl::CountryField country;
            view.data = nullptr;
        view.length = 0;
            if (reader.Find("external_country", view) == 0)
            {
                UnescapeString(view, country);
                const Country countryCode = bnet_CountryStringToEnum(country.c_str());
                if (countryCode == UnknownCountry)
                {
                    error = InvalidCountry;
                    bnet_impl_detail_FixedString_format_8(&message, string_3099, country.c_str());
                }
                else
                {
                    info.m_country.Set(countryCode);
                }
            }
        }
        result = Success;
    }
    else
    {
        bnet_impl_detail_FixedString_format_8(&message, "%s: \"%s\" not found in JSON",
                     "CreateExternalAccountInfo", "external_account_id");
        result = MissingAccountId;
    }
    error = result;
}
static_assert(sizeof(EscapedStringView) == 16, "escaped text");
static_assert(sizeof(bnet::_impl::CountryField) == 96, "country buffer");
static_assert(sizeof(bnet::_impl::AccountField) == 64, "account field");
static_assert(offsetof(bnet::ExternalAccountInfo, m_username) == 0, "user");
static_assert(offsetof(bnet::ExternalAccountInfo, m_externalId) == 0x40, "identifier");
static_assert(offsetof(bnet::ExternalAccountInfo, m_secondaryId) == 0x80, "secondary");
static_assert(offsetof(bnet::ExternalAccountInfo, m_email) == 0xc0, "email");
static_assert(offsetof(bnet::ExternalAccountInfo, m_country) == 0x100, "country");
static_assert(sizeof(bnet::Optional<bnet::Country, 1>) == 8, "optional country");
}   // namespace ns_bnet_UserConverter_CreateExternalAccountInfo
