// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141482280
namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char padding[0x10];
        };

        Value(const Value& other);
        ~Value();
        char padding[0x28];
    };
}

struct std_pair_Json_Value_CZString_Json_Value_ctor
{
    Json::Value::CZString first;
    Json::Value second;

    std_pair_Json_Value_CZString_Json_Value_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal);
};

std_pair_Json_Value_CZString_Json_Value_ctor::std_pair_Json_Value_CZString_Json_Value_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal)
    : first(val1), second(val2)
{
}
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp

// @f4 0x1414825f0
namespace ns_std_operator_cast_char_std_char_traits_char_int64 {
struct Fn
{
    void (*m_pfn)(void* a1, void* a2);  // 0x00
    void* m_pArg;                        // 0x08
};

void* std_operator_cast_char_std_char_traits_char_int64(void* self, Fn* fn)
{
    void* p;
    if (self == NULL)
        p = self;
    else
        p = (char*)self + *(int*)(*(char**)self + 4);
    fn->m_pfn(p, fn->m_pArg);
    return self;
}
}   // namespace ns_std_operator_cast_char_std_char_traits_char_int64

// @f4 0x141482850
namespace ns_std_operator_eq_jsoncpp_2 {
struct PathNode;

struct PathHolder {
    PathNode* node;
};

bool std_Equal_jsoncpp(PathNode* node, PathHolder* holder, PathNode* other);

struct PathKey {
    PathHolder* holder;
    uint64_t id;
};

// Whether two keys refer to the same node and id.
bool std_operator_eq_jsoncpp(const PathKey* key, const PathKey* other) {
    if (key->id == other->id) {
        PathHolder* otherHolder = other->holder;
        PathHolder* holder = key->holder;
        if (std_Equal_jsoncpp(holder->node, holder, otherHolder->node)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_std_operator_eq_jsoncpp_2

// @f4 0x141482a10
namespace ns_std_operator_Json_Value_CZString_const_Json_Value {
struct Key { char pad[0x10]; char second[8]; };

bool Json_Value_CZString_operator_lt(const Key* a, const Key* b);
bool Json_Value_operator_lt(const void* a, const void* b);

bool std_operator_Json_Value_CZString_const_Json_Value(const Key* a, const Key* b)
{
    if (Json_Value_CZString_operator_lt(a, b) || (!Json_Value_CZString_operator_lt(b, a) && Json_Value_operator_lt(a->second, b->second)))
        return true;
    return false;
}
}   // namespace ns_std_operator_Json_Value_CZString_const_Json_Value

// @f4 0x141482a70
namespace ns_std_operator_char_std_char_traits_char_std_allocator_char {
int std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string_char_char_traits_char_allocator_char(void* a, void* b);

// src: reasoned; true when std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string_char_char_traits_char_allocator_char returns a negative value (a less-than comparison). Name unknown.
bool std_operator_char_std_char_traits_char_std_allocator_char(void* a, void* b)
{
    return std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string_char_char_traits_char_allocator_char(a, b) < 0;
}
}   // namespace ns_std_operator_char_std_char_traits_char_std_allocator_char

// @f4 0x141482b70
namespace ns_std_Allocate_Json_Value_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_Value_jsoncpp(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_Value_jsoncpp

// @f4 0x141482bb0
namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_OurReader_ErrorInfo_jsoncpp(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp

// @f4 0x141482bf0
namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_Reader_ErrorInfo_jsoncpp(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp

// @f4 0x141482c30
namespace ns_std_Allocate_Json_Value_jsoncpp_2 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    void* data;
};

Element* std_Allocate_Json_Value_jsoncpp_2(size_t count)
{
    Element* result = 0;
    if (count != 0)
    {
        if (count <= 0x1fffffffffffffffULL)
            result = (Element*)AllocateDefaultAlignedBytes(count * sizeof(Element));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_Json_Value_jsoncpp_2

// @f4 0x141482c70
namespace ns_std_Allocate_Json_PathArgument_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_PathArgument_jsoncpp(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_PathArgument_jsoncpp

// @f4 0x141482cb0
namespace ns_std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

extern "C" void* operator_new(size_t bytes);

// std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void: allocates an array of 0x58-byte records from the engine's
// aligned-byte allocator.  src: reasoned name
void* std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void(size_t count)
{
    void* block = nullptr;
    if (count == 0)
        ;
    else if (count > (size_t)-1 / 0x58 || (block = operator_new(count * 0x58)) == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void

// @f4 0x141482cf0
namespace ns_std_Allocate_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_jsoncpp(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_jsoncpp

// @f4 0x141482d30
namespace ns_std_Allocate_Json_OurReader_StructuredError {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_OurReader_StructuredError(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_StructuredError

// @f4 0x141482d70
namespace ns_std_Allocate_Json_Reader_StructuredError {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    char data[0x30];
};

Element* std_Allocate_Json_Reader_StructuredError(size_t count)
{
    Element* result = 0;
    if (count != 0)
    {
        if (count <= 0x555555555555555ULL)
            result = (Element*)AllocateDefaultAlignedBytes(count * sizeof(Element));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_Json_Reader_StructuredError

// @f4 0x141482db0
namespace ns_std_Allocate_std_Container_proxy {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_std_Container_proxy(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_std_Container_proxy

// @f4 0x141482df0
namespace ns_std_Allocate_u_int64_basic_string_char_char_traits_char_allocator_char {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_u_int64_basic_string_char_char_traits_char_allocator_char(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_u_int64_basic_string_char_char_traits_char_allocator_char

// @f4 0x141482e30
namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2

// @f4 0x141482e70
namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2

// @f4 0x141482eb0
namespace ns_std_Allocate_Json_PathArgument_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_PathArgument_jsoncpp_2(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < count || (p = operator_new(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_PathArgument_jsoncpp_2

// @f4 0x142adf680
namespace ns_init_std_Error_objects_int_Generic_object_jsoncpp {
void atexit_std_Error_objects_int_Generic_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_jsoncpp);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_jsoncpp

// @f4 0x142adf690
namespace ns_init_std_Error_objects_int_Iostream_object_jsoncpp {
void atexit_std_Error_objects_int_Iostream_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_jsoncpp);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_jsoncpp

// @f4 0x142adf6a0
namespace ns_init_std_Error_objects_int_System_object_jsoncpp {
void atexit_std_Error_objects_int_System_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_jsoncpp);
}
}   // namespace ns_init_std_Error_objects_int_System_object_jsoncpp

// @f4 0x142adf6b0
namespace ns_init_std_num_put_id_jsoncpp {
extern void* std_num_put_id;

void init_std_num_put_id_jsoncpp()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_jsoncpp

// @f4 0x142adf6c0
namespace ns_init_std_num_put_id_jsoncpp_2 {
extern void* std_num_put_id_2;

void init_std_num_put_id_jsoncpp_2()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_jsoncpp_2

// @f4 0x142adf6d0
namespace ns_init_Json_Value_null {
extern uint64_t Json_kNullRef;
extern uint64_t Json_Value_null;

void init_Json_Value_null()
{
    Json_Value_null = Json_kNullRef;
}
}   // namespace ns_init_Json_Value_null

// @f4 0x142adf6e0
namespace ns_init_Json_Value_nullRef {
extern uint64_t Json_Value_null;
extern uint64_t Json_Value_nullRef;

void init_Json_Value_nullRef()
{
    Json_Value_nullRef = Json_Value_null;
}
}   // namespace ns_init_Json_Value_nullRef
