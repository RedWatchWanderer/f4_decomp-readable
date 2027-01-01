// hkbInternal::hks::state_type
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    namespace hks
    {
        enum state_type
        {
            ALL = 256,
            LETTERS,
            CONTROL,
            DIGITS,
            LOWERCASE_LETTERS,
            PUNCTUATION,
            SPACE,
            UPPERCASE_LETTERS,
            ALPHANUMERIC,
            HEXADECIMAL,
            ZERO,
            NLETTERS,
            NCONTROL,
            NDIGITS,
            NLOWERCASE_LETTERS,
            NPUNCTUATION,
            NSPACE,
            NUPPERCASE_LETTERS,
            NALPHANUMERIC,
            NHEXADECIMAL,
            K_NZERO,
            RANGE,
            BALANCE,
            MATCH,
            START,
            STAR,
            PLUS,
            MINUS,
            QMARK,
            CAPTURE,
            CAPTURE_START,
            CAPTURE_END,
        };
    }
}
