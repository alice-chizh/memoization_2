#ifndef LEXER_H
#define LEXER_H

#include "Token.h"
#include <string>
#include <cctype>
#include <map>

class Lexer {
private:
    std::string source;
    size_t position;
    int line;
    int column;

    // Ключевые слова
    std::map<std::string, Token::Type> keywords;

    // Текущий символ
    char currentChar();

    // Переместиться к следующему символу
    void advance();

    // Пропустить пробельные символы
    void skipWhitespace();

    // Прочитать число
    Token readNumber();

    // Прочитать строку
    Token readString();

    // Прочитать символ
    Token readChar();

    // Прочитать идентификатор или ключевое слово
    Token readIdentifier();

    // Прочитать оператор
    Token readOperator();

    // Инициализировать ключевые слова
    void initKeywords();

public:
    Lexer(const std::string& source);
    Token nextToken();
};

#endif // LEXER_H