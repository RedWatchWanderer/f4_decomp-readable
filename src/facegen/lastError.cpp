// Functions of facegen/lastError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292da50
namespace ns_futSetLastError {
enum FutErrorCodeE : int { FUT_ERROR_NONE = 0 };
extern int lastError_lastError;
extern char lastError_txt_0;
void fr2Assert_char_int(const char* file, int line);
void FreeDefaultAlignedAllocation(void* block);
// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE err, std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt)
{
    {
        if (lastError_lastError == 0)
        {
            uint64_t n = *(uint64_t*)((uint8_t*)&txt + 0x10);
            lastError_lastError = err;
            if ((uint32_t)n >= 0x100)
                fr2Assert_char_int("lastError.cpp", 0x44);
            uint32_t len = (uint32_t)n < 0x100 ? (uint32_t)n : 0xff;
            const char* src = *(uint64_t*)((uint8_t*)&txt + 0x18) >= 0x10 ? *(const char**)&txt : (const char*)&txt;
            memcpy(&lastError_txt_0, src, len);
            (&lastError_txt_0)[len] = 0;
        }
    }
}
}   // namespace ns_futSetLastError

// @f4 0x14292db10
namespace ns_futGetLastError {
enum FutErrorCodeE
{
    FUT_ERROR_NONE = 0
};

struct FutErrorC
{
    FutErrorCodeE code;
    char text[1];
};

extern FutErrorC lastError_lastError;

// src: PC_PDB_2019 0x14292db10
FutErrorCodeE futGetLastError(std::string& txt)
{
    txt.assign(lastError_lastError.text);
    return lastError_lastError.code;
}
}   // namespace ns_futGetLastError

// @f4 0x14292db60
namespace ns_futGetLastErrorMessage {
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(void* message, const char* text, size_t length);
void std_basic_string_char_std_char_traits_char_std_allocator_char_append_char_u_int64(void* message, const char* text, size_t length);

extern const char string_859[];  // " : "
extern int lastError_lastError;          // lastError.code
extern char lastError_txt_0[];       // lastError.txt

bool futGetLastErrorMessage(std::string& txt)  // src: PC_PDB_2019 0x14292db60
{
    switch (lastError_lastError)
    {
    case 0:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "No errors", 9);
        break;
    case 1:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File corrupt", 12);
        break;
    case 2:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File of incorrect type", 22);
        break;
    case 3:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File not found", 14);
        break;
    case 4:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File not readable", 17);
        break;
    case 5:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File not writeable", 18);
        break;
    case 6:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File write error", 16);
        break;
    case 7:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "File seek error", 15);
        break;
    case 8:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "OpenGL initialization error", 27);
        break;
    case 9:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "Cannot load incompatible model", 30);
        break;
    case 10:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "Out of memory", 13);
        break;
    case 11:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "Error", 5);
        break;
    case 12:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "Dimension of the image is not power of 2", 40);
        break;
    default:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(&txt, "Undocumented error", 18);
        break;
    }

    if (lastError_lastError == 0)
        return true;

    size_t iLen = (size_t)-1;
    size_t iEnd = strlen(lastError_txt_0);
    if (iEnd != 0)
    {
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_char_u_int64(&txt, string_859, 3);
        if (lastError_txt_0[0] == 0)
        {
            iLen = 0;
        }
        else
        {
            iLen = strlen(lastError_txt_0);
        }
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_char_u_int64(&txt, lastError_txt_0, iLen);
    }
    return false;
}
}   // namespace ns_futGetLastErrorMessage

// @f4 0x14292dd50
namespace ns_futPrintLastError {
// The C++ library's string as far as this unit uses it (VS2012 layout).  src: PC_PDB_2019 (class name)
namespace std {
    template <class Elem>
    struct char_traits;
    template <class T>
    class allocator;

    template <class Elem, class Traits, class Alloc>
    class basic_string {
    public:
        enum {
            _BUF_SIZE = 16
        };

        basic_string() { _Tidy(); }
        ~basic_string() { _Tidy(true); }

        void _Tidy(bool _Built = false)
        {
            if (_Built && _BUF_SIZE <= _Myres) {
                ::operator delete(_Bx._Ptr);
            }
            _Myres = _BUF_SIZE - 1;
            _Mysize = 0;
            _Bx._Buf[0] = Elem();
        }

        union {
            Elem _Buf[_BUF_SIZE];
            Elem* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;
    };
}

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

// src: PC_PDB_2019 (function names)
bool futGetLastErrorMessage(String& arMessage);

// fr2Assert (bound in the shared symbol map)
void fr2Error(const char* apSystem, int aiLine, const char* apMessage);

// src: PC_PDB_2019 0x14292dd50
void futPrintLastError()
{
    String txt;
    futGetLastErrorMessage(txt);
    fr2Error("FUT System", 0, "Error");
}
}   // namespace ns_futPrintLastError

// @f4 0x14292ddc0
namespace ns_futAssertLastError {
void FreeDefaultAlignedAllocation(void* ptr);

namespace std
{
	template<class _Elem> struct char_traits;
	template<class _Ty> class allocator;
	template<class _Elem, class _Traits, class _Alloc> class basic_string;
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

extern int lastError_lastError;

bool futGetLastErrorMessage(std::string& a1);
void fr2Error(const char* a1, int a2, const char* a3);

struct LocalString
{
	char buf[16];
	size_t size;
	size_t capacity;

	LocalString()
	{
		capacity = 15;
		size = 0;
		buf[0] = 0;
	}

	~LocalString()
	{
		if (capacity >= 0x10)
		{
			FreeDefaultAlignedAllocation(*(void**)&buf[0]);
		}
	}
};

// src: PC_PDB_2019 0x14292ddc0
void futAssertLastError()
{
	if (lastError_lastError != 0)
	{
		{
			LocalString str;
			futGetLastErrorMessage(*(std::string*)&str);
			fr2Error("FUT System", 0, "Error");
		}
		exit(-1);
	}
}
}   // namespace ns_futAssertLastError

// @f4 0x142c0be50
namespace ns_atexit_std_Error_objects_int_Generic_object_lastError {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_lastError()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_lastError

// @f4 0x142c0be60
namespace ns_atexit_std_Error_objects_int_Iostream_object_lastError {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_lastError()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_lastError

// @f4 0x142c0be70
namespace ns_atexit_std_Error_objects_int_System_object_lastError {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_lastError()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_lastError
