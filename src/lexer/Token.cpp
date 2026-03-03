#include "Token.h"
#include <sstream>

Token::Token() : type(END_OF_FILE), value(""), line(0), column(0) {}

Token::Token(Type type, const std::string& value, int line, int column)
        : type(type), value(value), line(line), column(column) {}

std::string Token::typeToString() const {
    switch (type) {
        case KEYWORD_INT: return "KEYWORD_INT";
        case KEYWORD_CHAR: return "KEYWORD_CHAR";
        case KEYWORD_FLOAT: return "KEYWORD_FLOAT";
        case KEYWORD_VOID: return "KEYWORD_VOID";
        case KEYWORD_IF: return "KEYWORD_IF";
        case KEYWORD_ELSE: return "KEYWORD_ELSE";
        case KEYWORD_WHILE: return "KEYWORD_WHILE";
        case KEYWORD_FOR: return "KEYWORD_FOR";
        case KEYWORD_RETURN: return "KEYWORD_RETURN";
        case KEYWORD_MEMO: return "KEYWORD_MEMO";

        case OPERATOR_PLUS: return "OPERATOR_PLUS";
        case OPERATOR_MINUS: return "OPERATOR_MINUS";
        case OPERATOR_STAR: return "OPERATOR_STAR";
        case OPERATOR_SLASH: return "OPERATOR_SLASH";
        case OPERATOR_PERCENT: return "OPERATOR_PERCENT";
        case OPERATOR_PLUS_PLUS: return "OPERATOR_PLUS_PLUS";
        case OPERATOR_MINUS_MINUS: return "OPERATOR_MINUS_MINUS";
        case OPERATOR_LOGICAL_AND: return "OPERATOR_LOGICAL_AND";
        case OPERATOR_LOGICAL_OR: return "OPERATOR_LOGICAL_OR";
        case OPERATOR_LOGICAL_NOT: return "OPERATOR_LOGICAL_NOT";
        case OPERATOR_EQUAL: return "OPERATOR_EQUAL";
        case OPERATOR_NOT_EQUAL: return "OPERATOR_NOT_EQUAL";
        case OPERATOR_LESS: return "OPERATOR_LESS";
        case OPERATOR_GREATER: return "OPERATOR_GREATER";
        case OPERATOR_LESS_EQUAL: return "OPERATOR_LESS_EQUAL";
        case OPERATOR_GREATER_EQUAL: return "OPERATOR_GREATER_EQUAL";
        case OPERATOR_ASSIGN: return "OPERATOR_ASSIGN";
        case OPERATOR_PLUS_ASSIGN: return "OPERATOR_PLUS_ASSIGN";
        case OPERATOR_MINUS_ASSIGN: return "OPERATOR_MINUS_ASSIGN";
        case OPERATOR_STAR_ASSIGN: return "OPERATOR_STAR_ASSIGN";
        case OPERATOR_SLASH_ASSIGN: return "OPERATOR_SLASH_ASSIGN";
        case OPERATOR_ADDRESS: return "OPERATOR_ADDRESS";
        case OPERATOR_DEREFERENCE: return "OPERATOR_DEREFERENCE";

        case DELIMITER_LPAREN: return "DELIMITER_LPAREN";
        case DELIMITER_RPAREN: return "DELIMITER_RPAREN";
        case DELIMITER_LBRACE: return "DELIMITER_LBRACE";
        case DELIMITER_RBRACE: return "DELIMITER_RBRACE";
        case DELIMITER_LBRACKET: return "DELIMITER_LBRACKET";
        case DELIMITER_RBRACKET: return "DELIMITER_RBRACKET";
        case DELIMITER_COMMA: return "DELIMITER_COMMA";
        case DELIMITER_SEMICOLON: return "DELIMITER_SEMICOLON";

        case LITERAL_INTEGER: return "LITERAL_INTEGER";
        case LITERAL_FLOAT: return "LITERAL_FLOAT";
        case LITERAL_STRING: return "LITERAL_STRING";
        case LITERAL_CHAR: return "LITERAL_CHAR";

        case IDENTIFIER: return "IDENTIFIER";

        case END_OF_FILE: return "END_OF_FILE";

        default: return "UNKNOWN";
    }
}

std::string Token::toString() const {
    std::stringstream ss;
    ss << typeToString() << "('" << value << "')@" << line << ":" << column;
    return ss.str();
}