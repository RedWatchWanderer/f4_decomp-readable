#include "shared/bnet_types.h"

namespace bnet {
namespace EntitlementsType {
enum class Status;

// What every entry of the entitlement service has.
class Data
{
private:
    Status m_status;                                                                  // 0x0
    int m_id;                                                                         // 0x4
    _impl::FixedString<50, true, false, _impl::StdAllocator<char> > m_name;           // 0x8
};

class Publisher : public Data
{
};

class Entitlement : public Data
{
public:
    ~Entitlement();

private:
    void* unk060[0x8e];
};

// What a player owns: the entitlement, the account and the dates.
class BaseMapping
{
public:
    ~BaseMapping();

private:
    Status m_status;                                                                  // 0x000
    Publisher m_publisher;                                                            // 0x008
    Entitlement m_item;                                                               // 0x068
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_buid;            // 0x538
    int m_mappingId;                                                                  // 0x580
    _impl::FixedString<33, true, true, _impl::StdAllocator<char> > m_creationDate;    // 0x588
    _impl::FixedString<33, true, true, _impl::StdAllocator<char> > m_modifyDate;      // 0x5d0
    unsigned char m_annotation[0x110];                                                // 0x618, a text that never uses the heap
};
}
}

// The original leaves this one to the compiler.
// src: PC_PDB_2019 0x142672d70
bnet::EntitlementsType::BaseMapping::~BaseMapping() {}
