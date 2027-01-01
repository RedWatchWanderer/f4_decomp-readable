// hkXmlLexAnalyzer::Token
// src: PC_PDB_2019
#pragma once

namespace hkXmlLexAnalyzer_Token
{
    enum Token
    {
        TOKEN_START_BLOCK,
        TOKEN_START_QBLOCK,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_COMMENT,
        TOKEN_EOF,
        TOKEN_END_BLOCK,
        TOKEN_END_QBLOCK,
        TOKEN_IDENTIFIER,
        TOKEN_EQUALS,
        TOKEN_QUOTED_STRING,
        TOKEN_SLASH,
        TOKEN_ERROR,
        TOKEN_COUNT_OF,
    };
}
