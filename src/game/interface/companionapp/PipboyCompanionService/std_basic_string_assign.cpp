#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include <string>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x1409fe220
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign<std::basic_string<char, std::char_traits<char>, std::allocator<char> >::iterator>(std::basic_string<char, std::char_traits<char>, std::allocator<char> >::iterator, std::basic_string<char, std::char_traits<char>, std::allocator<char> >::iterator);
