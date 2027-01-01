// Functions of bnet/bnet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>

// @f4 0x1425ac5f0
namespace ns_bnet_CountryStringToEnum {
namespace bnet {
enum LoggerSeverity { kDebug, kInfo, kWarn, kError, kFatal };
class BdkMemoryLogT;
struct Logger {
    template <class T> static void Log(LoggerSeverity sev, const char* fmt, ...);
};
}

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char bnet_CountryStringToEnum_data[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_StringUtil_ToUpper(const char* s);
int bnet_Search(void* ctx, const char* s);

struct DynamicBuffer {
    char* m_first;
    char* m_last;
    char* m_end;

    DynamicBuffer()
        : m_first(0)
        , m_last(0)
        , m_end(0)
    {
    }

    ~DynamicBuffer()
    {
        if (m_first)
            bnet_impl_detail_ToValue_ctor_helper(m_first);
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(m_end - m_first);
    }

    void Clear()
    {
        m_last = m_first;
    }
};

struct FixedString {
    DynamicBuffer m_heap;
    size_t m_length;
    char m_buf[0x30];

    FixedString(const char* s)
        : m_length(0)
    {
        m_buf[0] = 0;
        m_heap.Clear();
        if (!s) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kFatal, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        } else {
            Append(s, bnet_impl_StringUtil_CodePointLength_char(s));
        }
    }

    void Append(const char* s, size_t len);

    const char* CStr() const
    {
        if (m_heap.Capacity() != 0)
            return m_heap.m_first;
        return m_buf;
    }
};

// Constructs a temporary fixed string, passes it to the callback, and submits it to the global context.
int bnet_CountryStringToEnum(const char* apText)
{
    FixedString kValue(apText);
    bnet_impl_StringUtil_ToUpper(kValue.CStr());
    return bnet_Search(bnet_CountryStringToEnum_data, kValue.CStr());
}
}   // namespace ns_bnet_CountryStringToEnum

// @f4 0x14263da00
namespace ns_bnet_BuildUrl_ArrayView {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
namespace _detail
{
class UgcFilterInfo
{
public:
    uint8_t unk0000[0x1258];
};

class UgcAuthorFilterInfo
{
public:
    uint8_t unk00[0x60];
};

class UgcPageFilterInfo
{
public:
    int sort;
    int order;
    int page;
    int numberResults;
};
}

class UgcBrowseInfo : public _detail::UgcFilterInfo, public _detail::UgcAuthorFilterInfo, public _detail::UgcPageFilterInfo
{
};
}

// Text joined from the ids; it frees its heap block.
struct IdListText
{
    void* first;
    uint8_t unk08[0x228];
    ~IdListText()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
};

// bnet::ArrayView<bnet::VCCS::Fulfillment::EntitlementId>
struct EntitlementIdView
{
    const void* first;
    const void* last;
    EntitlementIdView(const EntitlementIdView& other) : first(other.first), last(other.last) {}
    // The ids as one text.
    IdListText bnet_BuildUrl_helper() const;
};

// bnet::UgcUtil::GenerateBrowseUrl
Url bnet_UgcUtil_GenerateBrowseUrl(const char* basePath, const bnet::_detail::UgcPageFilterInfo* pageFilter,
                  const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter);
void bnet_Url_AppendQuery_QueryArray(Url* url, const char* key, const IdListText& value);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopListFile
{
// src: PDB 1.10.155 0x14263da00
Url BuildUrl(EntitlementIdView entitlementIds, const UgcBrowseInfo& info)
{
    Url url = bnet_UgcUtil_GenerateBrowseUrl("/ugc-workshop/list", &info, &info, &info);
    EntitlementIdView ids(entitlementIds);
    IdListText text = ids.bnet_BuildUrl_helper();
    bnet_Url_AppendQuery_QueryArray(&url, "entitlement_ids", text);
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_ArrayView
