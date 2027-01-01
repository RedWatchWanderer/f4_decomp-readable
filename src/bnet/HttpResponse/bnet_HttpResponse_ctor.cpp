#include "shared/bnet_http_response.h"

// src: PC_PDB_2019 0x142681c50
bnet::HttpResponse::HttpResponse(const char* apResponse, const unsigned char* apData, size_t auiSize,
    const CustomArrayAllocator<ElementNode>& arAllocator)
    : m_statusCategory(5)
    , m_statusCode(0)
    , m_code(-1)
    , m_dataMap(apData, auiSize, arAllocator)
    , m_rawData(apData)
    , m_rawDataSize(auiSize)
{
    ParseResponseString(apResponse);
}
