// Functions of bnet/ExternalServiceRetrieveAccountRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <new>
#include "shared/CbBase.h"

// @f4 0x142665120
namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

size_t bnet_impl_StringUtil_CodePointLength_char(const char*);

namespace bnet
{
class BdkMemoryLogT;
enum LoggerSeverity { kWarning = 4 };
struct Logger
{
    template<class LogType>
    static void Log(LoggerSeverity severity, const char* source, ...);
};

namespace _impl
{
struct JsonBuilder
{
    void AddSeparator();
};
}

struct SchemeString
{
    void* storage;
    size_t length;
    char text[0x200];

    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* source, size_t count);

    void Assign(const char* source)
    {
        length = 0;
        text[0] = '\0';
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(source, bnet_impl_StringUtil_CodePointLength_char(source));
    }
};

struct ExternalIdProvider
{
    unsigned char accountFields[0x248];
    SchemeString scheme;
};
}

template<size_t Capacity>
struct FixedString
{
    char* data;
    char* write;
    char* end;
    size_t capacity;
    char buffer[Capacity];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~FixedString()
    {
        if (data)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

class __declspec(align(16)) DynFixedString
{
public:
    union
    {
        struct { char* data; char* write; };
        __m128i pointers;
    };
    char* end;
    size_t capacity;
    char buffer[0xfb0];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~DynFixedString()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper(data);
            pointers = _mm_setzero_si128();
            end = 0;
        }
    }
};

DynFixedString BuildSecondaryIdsPath(int scheme);

typedef FixedString<0x710> EscapedId;
EscapedId bnet_impl_detail_ToValue_ctor_char(const char* id);

struct JsonWriter : bnet::_impl::JsonBuilder
{
    void BeginObject();

    unsigned char state[0x1070];
};

void bnet_impl_JsonBuilder_ArrayBegin_char(JsonWriter*, const char*);
void bnet_impl_detail_FixedString_Append_4096_uint64(JsonWriter*, const char*, size_t);
void bnet_impl_JsonBuilder_ArrayEnd(JsonWriter*);
void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter*);



namespace bnet
{
struct ExternalIds
{
    const char* const* items;
    size_t count;
};

class HttpResponseInfo;
class ExternalIdAccountInfo;
template<class T, class Info> class Callback;
template<class T> class UniquePtr;

namespace _impl
{
template<class T> class StdAllocator;
template<class T, int Capacity, bool Grow, class Allocator> class FixedVector;
}

template<class Completion>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int options, const CbBase& callback, bool deferred);
    virtual ~HttpRequest();

    unsigned char httpState[0x215d0];
    JsonWriter writer;
    ExternalIdProvider* response;
    unsigned char callbackState[0x10];
    uint64_t flags;
};

typedef HttpRequest<Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4, true,
    _impl::StdAllocator<ExternalIdAccountInfo> > >, HttpResponseInfo> > RetrieveAccountHttpRequest;

void bnet_BaseHttpRequest_AddBNETorBEAMKey(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddFingerprint(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddUserToken_char(RetrieveAccountHttpRequest*, const char*, bool);
void bnet_BaseHttpRequest_AddContentType(RetrieveAccountHttpRequest*, const char*);

inline void AppendEscapedId(JsonWriter& json, const EscapedId& escaped)
{
    const char* text = escaped.CStr();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = bnet_impl_StringUtil_CodePointLength_char(text);
        bnet_impl_detail_FixedString_Append_4096_uint64(&json, text, length);
    }
}

struct ExternalServiceRetrieveAccountRequest : RetrieveAccountHttpRequest
{
    ExternalServiceRetrieveAccountRequest(const void* context, const char* authorization, int scheme,
                                          const ExternalIds& ids, const CbBase& callback);
    virtual ~ExternalServiceRetrieveAccountRequest();
};

// src: RTTI and request path
ExternalServiceRetrieveAccountRequest::ExternalServiceRetrieveAccountRequest(
    const void* context, const char* authorization, int scheme,
    const ExternalIds& ids, const CbBase& callback)
    : RetrieveAccountHttpRequest(1, context, BuildSecondaryIdsPath(scheme).CStr(), 1, callback, false)
{
    if (!*authorization)
    {
        flags = 0x1000000000002ULL;
        ExternalIdProvider* provider = response;
        if (provider->scheme.length == 0)
            provider->scheme.Assign("Missing Session Id. Supply a user authenticated on Session");
    }

    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_char(this, authorization, false);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    JsonWriter& json = writer;
    json.BeginObject();
    bnet_impl_JsonBuilder_ArrayBegin_char(&json, "external_id");
    const char* const* current = ids.items;
    const char* const* end = current + ids.count;
    for (; current != end; ++current)
    {
        const char* id = *current;
        json.AddSeparator();
        AppendEscapedId(json, bnet_impl_detail_ToValue_ctor_char(id));
    }
    bnet_impl_JsonBuilder_ArrayEnd(&json);
    bnet_impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ctor
