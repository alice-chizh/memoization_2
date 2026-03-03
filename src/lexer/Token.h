#ifndef TOKEN_H
#define TOKEN_H

#include <string>

class Token {
public:
    enum Type {
        // Типы токенов
        KEYWORD_INT, KEYWORD_CHAR, KEYWORD_FLOAT, KEYWORD_VOID,
        KEYWORD_IF, KEYWORD_ELSE,
        KEYWORD_WHILE, KEYWORD_FOR,
        KEYWORD_RETURN,
        KEYWORD_MEMO,

        OPERATOR_PLUS, OPERATOR_MINUS, OPERATOR_STAR, OPERATOR_SLASH, OPERATOR_PERCENT,
        OPERATOR_PLUS_PLUS, OPERATOR_MINUS_MINUS,
        OPERATOR_LOGICAL_AND, OPERATOR_LOGICAL_OR, OPERATOR_LOGICAL_NOT,
        OPERATOR_EQUAL, OPERATOR_NOT_EQUAL, OPERATOR_LESS, OPERATOR_GREATER,
        OPERATOR_LESS_EQUAL, OPERATOR_GREATER_EQUAL,
        OPERATOR_ASSIGN, OPERATOR_PLUS_ASSIGN, OPERATOR_MINUS_ASSIGN,
        OPERATOR_STAR_ASSIGN, OPERATOR_SLASH_ASSIGN,
        OPERATOR_ADDRESS, OPERATOR_DEREFERENCE,

        DELIMITER_LPAREN, DELIMITER_RPAREN,
        DELIMITER_LBRACE, DELIMITER_RBRACE,
        DELIMITER_LBRACKET, DELIMITER_RBRACKET,
        DELIMITER_COMMA, DELIMITER_SEMICOLON,

        LITERAL_INTEGER, LITERAL_FLOAT, LITERAL_STRING, LITERAL_CHAR,

        IDENTIFIER,

        END_OF_FILE
    };

    Type type;
    std::string value;
    int line;
    int column;

    Token();
    Token(Type type, const std::string& value, int line, int column);

    // Преобразование типа токена в строку
    std::string typeToString() const;

    // Преобразование токена в строку
    std::string toString() const;
};

#endif // TOKEN_H