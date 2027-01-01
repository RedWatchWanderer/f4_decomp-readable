#pragma once
// A server's answer: status, headers, body (src: PC_PDB_2019: types of the members, methods).
#include "shared/bnet_http_request.h"
#include "shared/bnet_json.h"

namespace bnet {
// The values of a JSON text by their keys.
class DataMap
{
public:
    DataMap(const unsigned char* apData, size_t auiSize, const CustomArrayAllocator<ElementNode>& arAllocator);

private:
    static const size_t JSON_SIZE = 6000;    // value from the type of the member

    _impl::FixedString<JSON_SIZE, true, false, _impl::StdAllocator<char> > m_json;    // 0x0000, names guessed
    ElementNode m_root;                                                               // 0x1790
    bool m_initialized;                                                               // 0x17d8
};

class HttpResponse
{
public:
    HttpResponse(const char* apResponse, const unsigned char* apData, size_t auiSize, const CustomArrayAllocator<ElementNode>& arAllocator);

    int GetStatusCode() const { return m_statusCode; }
    int GetCode() const;
    bool HasError() const;
    const ElementNode& GetData() const;

private:
    typedef HttpHeader<BasicSubString<char>, BasicSubString<char> > Header;

    void ParseResponseString(const char* apResponse);

    // The names of the members are guessed.
    int m_statusCategory;                                                                      // 0x0000, 0 - 4: the status 1xx - 5xx, 5: none
    int m_statusCode;                                                                          // 0x0004
    BasicSubString<char> m_reason;                                                             // 0x0008
    int m_code;                                                                                // 0x0018
    _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_parseError;            // 0x0020
    _impl::FixedVector<Header, 32, true, _impl::StdAllocator<Header> > m_headers;              // 0x0230
    DataMap m_dataMap;                                                                         // 0x0650
    const unsigned char* m_rawData;                                                            // 0x1e30
    size_t m_rawDataSize;                                                                      // 0x1e38
};
}   // namespace bnet
