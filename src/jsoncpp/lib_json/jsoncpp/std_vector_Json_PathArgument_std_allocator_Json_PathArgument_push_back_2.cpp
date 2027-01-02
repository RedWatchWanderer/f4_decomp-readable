#include "f4_common.h"
#include <string>
#include <vector>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

namespace Json {
    // src: PC_PDB_2019 (class layout)
    class PathArgument {
    public:
        enum Kind {
            kindNone = 0,
            kindIndex,
            kindKey
        };

        String key_;
        unsigned int index_;
        Kind kind_;
    };
}

// src: PC_PDB_2019 0x14149b060
template void std::vector<Json::PathArgument>::push_back(const Json::PathArgument&);
