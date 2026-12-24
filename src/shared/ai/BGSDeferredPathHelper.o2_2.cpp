// Functions of shared/ai/BGSDeferredPathHelper in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x14000d6f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSDeferredPathHelper {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14000d6f0
namespace BSModelDB {
    struct DBTraits {
        // The load arguments occupy 16 bytes and require no destruction.
        typedef std::aligned_storage<16, 8>::type ArgsType;
    };
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <>
    struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
        struct CArgs {
            BSModelDB::DBTraits::ArgsType UserArgs;
            BSFixedString NameText;

            ~CArgs();
        };
    };

    // src: PC_PDB_2019 0x14000d6f0
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs::~CArgs()
    {
    }
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSDeferredPathHelper
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
