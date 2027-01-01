// Functions of lib/NiAnimation/NiAnimationPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142af0d60  VC/xlocmon:232
namespace ns_init_std_num_put_id_char_NiAnimationPCH {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Original: dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id'. Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code.
extern std::locale::id std_num_put_id_char;

void init_std_num_put_id_char_NiAnimationPCH()
{
    new (&std_num_put_id_char) std::locale::id(0);
}
}   // namespace ns_init_std_num_put_id_char_NiAnimationPCH

// @f4 0x142af0d70  VC/xlocmon:232
namespace ns_init_std_num_put_id_wchar_t_NiAnimationPCH {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Original: dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wch...'. Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code.
extern std::locale::id std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_NiAnimationPCH()
{
    new (&std_num_put_id_wchar_t) std::locale::id(0);
}
}   // namespace ns_init_std_num_put_id_wchar_t_NiAnimationPCH
