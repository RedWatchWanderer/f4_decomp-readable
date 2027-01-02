#include "f4_common.h"
#include <string>
#include <vector>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

namespace Json {
    // src: PC_PDB_2019 (class name)
    class Reader {
    public:
        // src: PC_PDB_2019 (struct layout)
        struct StructuredError {
            unsigned __int64 offset_start;
            unsigned __int64 offset_limit;
            String message;
        };
    };
}

// src: PC_PDB_2019 0x14149ac40
template void std::vector<Json::Reader::StructuredError>::push_back(const Json::Reader::StructuredError&);
