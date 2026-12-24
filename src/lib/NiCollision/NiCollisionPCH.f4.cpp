// Functions of lib/NiCollision/NiCollisionPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142af0490
namespace ns_init_std_num_put_id_NiCollisionPCH {
namespace std {
namespace locale {
class id {
public:
    __declspec(dllimport) explicit id(unsigned __int64 _Id);
};
} // namespace locale
} // namespace std

extern std::locale::id std_num_put_id;

inline void* operator new(size_t, void* where)
{
    return where;
}

inline void operator delete(void*, void* where)
{
}

void init_std_num_put_id_NiCollisionPCH()
{
    new ((void*)&std_num_put_id) std::locale::id(0);
}
}   // namespace ns_init_std_num_put_id_NiCollisionPCH

// @f4 0x142af04a0
namespace ns_init_std_num_put_id_NiCollisionPCH_2 {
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

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id std_num_put_id_2;

void init_std_num_put_id_NiCollisionPCH_2()
{
    new (&std_num_put_id_2) std::locale::id(0);
}
}   // namespace ns_init_std_num_put_id_NiCollisionPCH_2
