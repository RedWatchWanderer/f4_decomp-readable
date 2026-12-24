// Included ahead of every file for the Windows target.
#pragma once
#pragma init_seg(".f4i$m")   // keeps each global's initializer a function of its own, as the original compiler does; Clang puts them all into one otherwise
