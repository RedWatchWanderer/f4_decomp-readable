// hkbCompiledExpressionSet::Token::TokenType
// src: PC_PDB_2019
#pragma once

namespace hkbCompiledExpressionSet_Token_TokenType
{
    enum TokenType
    {
        TOKEN_TYPE_NONE,
        TOKEN_TYPE_OPERATOR,
        TOKEN_TYPE_NUMBER,
        TOKEN_TYPE_VARIABLE_INDEX,
        TOKEN_TYPE_OPENING_PAREN,
        TOKEN_TYPE_CLOSING_PAREN,
        TOKEN_TYPE_COMMA,
        TOKEN_TYPE_CHARACTER_PROPERTY_INDEX,
    };
}
