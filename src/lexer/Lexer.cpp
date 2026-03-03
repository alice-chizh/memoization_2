#include "Lexer.h"
#include <stdexcept>
#include <sstream>

Lexer::Lexer(const std::string& source)
        : source(source), position(0), line(1), column(1) {
    initKeywords();
}

void Lexer::initKeywords() {
    keywords["int"] = Token::KEYWORD_INT;
    keywords["char"] = Token::KEYWORD_CHAR;
    keywords["float"] = Token::KEYWORD_FLOAT;
    keywords["void"] = Token::KEYWORD_VOID;
    keywords["if"] = Token::KEYWORD_IF;
    keywords["else"] = Token::KEYWORD_ELSE;
    keywords["while"] = Token::KEYWORD_WHILE;
    keywords["for"] = Token::KEYWORD_FOR;
    keywords["return"] = Token::KEYWORD_RETURN;
    keywords["memo"] = Token::KEYWORD_MEMO;
}

char Lexer::currentChar() {
    if (position >= source.length()) {
        return '\0';
    }
    return source[position];
}

void Lexer::advance() {
    if (position < source.length()) {
        if (currentChar() == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        position++;
    }
}

void Lexer::skipWhitespace() {
    while (position < source.length() && (std::isspace(currentChar()) || currentChar() == '/')) {
        // Проверяем, является ли это началом комментария
        if (currentChar() == '/') {
            // Проверяем следующий символ
            if (position + 1 < source.length()) {
                char nextChar = source[position + 1];
                if (nextChar == '/') {
                    // Однострочный комментарий - пропускаем до конца строки
                    while (position < source.length() && currentChar() != '\n') {
                        advance();
                    }
                    continue; // Продолжаем пропуск whitespace
                } else if (nextChar == '*') {
                    // Многострочный комментарий - пропускаем до */
                    advance(); // Пропускаем '/'
                    advance(); // Пропускаем '*'
                    while (position < source.length()) {
                        if (currentChar() == '*' && position + 1 < source.length() && source[position + 1] == '/') {
                            advance(); // Пропускаем '*'
                            advance(); // Пропускаем '/'
                            break;
                        }
                        advance();
                    }
                    continue; // Продолжаем пропуск whitespace
                }
            }
        }

        // Пропускаем пробельные символы
        if (std::isspace(currentChar())) {
            advance();
        } else {
            // Если это не комментарий и не пробельный символ, выходим из цикла
            break;
        }
    }
}

Token Lexer::readNumber() {
    int startLine = line;
    int startColumn = column;
    std::string value;

    // Читаем целую часть
    while (position < source.length() && std::isdigit(currentChar())) {
        value += currentChar();
        advance();
    }

    // Проверяем, есть ли дробная часть
    if (currentChar() == '.') {
        value += currentChar();
        advance();

        // Читаем дробную часть
        while (position < source.length() && std::isdigit(currentChar())) {
            value += currentChar();
            advance();
        }

        return Token(Token::LITERAL_FLOAT, value, startLine, startColumn);
    }

    return Token(Token::LITERAL_INTEGER, value, startLine, startColumn);
}

Token Lexer::readString() {
    int startLine = line;
    int startColumn = column;
    char quote = currentChar();
    std::string value;

    advance(); // Пропускаем открывающую кавычку

    while (position < source.length() && currentChar() != quote) {
        if (currentChar() == '\n') {
            throw std::runtime_error("Unterminated string literal at " +
                                     std::to_string(startLine) + ":" + std::to_string(startColumn));
        }
        value += currentChar();
        advance();
    }

    if (currentChar() != quote) {
        throw std::runtime_error("Unterminated string literal at " +
                                 std::to_string(startLine) + ":" + std::to_string(startColumn));
    }

    advance(); // Пропускаем закрывающую кавычку

    return Token(Token::LITERAL_STRING, value, startLine, startColumn);
}

Token Lexer::readChar() {
    int startLine = line;
    int startColumn = column;
    std::string value;

    advance(); // Пропускаем открывающую одинарную кавычку

    if (currentChar() == '\'') {
        throw std::runtime_error("Empty character literal at " +
                                 std::to_string(startLine) + ":" + std::to_string(startColumn));
    }

    if (currentChar() == '\\') {
        advance();
        switch (currentChar()) {
            case 'n': value = "\n"; break;
            case 't': value = "\t"; break;
            case 'r': value = "\r"; break;
            case '\\': value = "\\"; break;
            case '\'': value = "'"; break;
            case '"': value = "\""; break;
            default: value = std::string(1, currentChar()); break;
        }
    } else {
        value = std::string(1, currentChar());
    }

    advance();

    if (currentChar() != '\'') {
        throw std::runtime_error("Unterminated character literal at " +
                                 std::to_string(startLine) + ":" + std::to_string(startColumn));
    }

    advance(); // Пропускаем закрывающую одинарную кавычку

    return Token(Token::LITERAL_CHAR, value, startLine, startColumn);
}

Token Lexer::readIdentifier() {
    int startLine = line;
    int startColumn = column;
    std::string value;

    while (position < source.length() &&
           (std::isalnum(currentChar()) || currentChar() == '_')) {
        value += currentChar();
        advance();
    }

    // Проверяем, является ли идентификатор ключевым словом
    auto it = keywords.find(value);
    if (it != keywords.end()) {
        return Token(it->second, value, startLine, startColumn);
    }

    return Token(Token::IDENTIFIER, value, startLine, startColumn);
}

Token Lexer::readOperator() {
    int startLine = line;
    int startColumn = column;
    char ch = currentChar();
    Token::Type type;
    std::string value(1, ch);

    advance();

    switch (ch) {
        case '+':
            if (currentChar() == '+') {
                type = Token::OPERATOR_PLUS_PLUS;
                value += currentChar();
                advance();
            } else if (currentChar() == '=') {
                type = Token::OPERATOR_PLUS_ASSIGN;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_PLUS;
            }
            break;

        case '-':
            if (currentChar() == '-') {
                type = Token::OPERATOR_MINUS_MINUS;
                value += currentChar();
                advance();
            } else if (currentChar() == '=') {
                type = Token::OPERATOR_MINUS_ASSIGN;
                value += currentChar();
                advance();
            } else if (currentChar() == '>') {
                type = Token::OPERATOR_DEREFERENCE;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_MINUS;
            }
            break;

        case '*':
            if (currentChar() == '=') {
                type = Token::OPERATOR_STAR_ASSIGN;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_STAR;
            }
            break;

        case '/':
            if (currentChar() == '=') {
                type = Token::OPERATOR_SLASH_ASSIGN;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_SLASH;
            }
            break;

        case '%':
            type = Token::OPERATOR_PERCENT;
            break;

        case '=':
            if (currentChar() == '=') {
                type = Token::OPERATOR_EQUAL;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_ASSIGN;
            }
            break;

        case '!':
            if (currentChar() == '=') {
                type = Token::OPERATOR_NOT_EQUAL;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_LOGICAL_NOT;
            }
            break;

        case '<':
            if (currentChar() == '=') {
                type = Token::OPERATOR_LESS_EQUAL;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_LESS;
            }
            break;

        case '>':
            if (currentChar() == '=') {
                type = Token::OPERATOR_GREATER_EQUAL;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_GREATER;
            }
            break;

        case '&':
            if (currentChar() == '&') {
                type = Token::OPERATOR_LOGICAL_AND;
                value += currentChar();
                advance();
            } else {
                type = Token::OPERATOR_ADDRESS;
            }
            break;

        case '|':
            if (currentChar() == '|') {
                type = Token::OPERATOR_LOGICAL_OR;
                value += currentChar();
                advance();
            } else {
                throw std::runtime_error("Unknown operator '|' at " +
                                         std::to_string(startLine) + ":" + std::to_string(startColumn));
            }
            break;

        default:
            throw std::runtime_error("Unknown operator '" + std::string(1, ch) + "' at " +
                                     std::to_string(startLine) + ":" + std::to_string(startColumn));
    }

    return Token(type, value, startLine, startColumn);
}

Token Lexer::nextToken() {
    skipWhitespace();

    if (position >= source.length()) {
        return Token(Token::END_OF_FILE, "", line, column);
    }

    char ch = currentChar();

    // Проверяем тип текущего символа
    if (std::isdigit(ch)) {
        return readNumber();
    }

    if (std::isalpha(ch) || ch == '_') {
        return readIdentifier();
    }

    if (ch == '"') {
        return readString();
    }

    if (ch == '\'') {
        return readChar();
    }

    // Обрабатываем операторы и разделители
    switch (ch) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '=':
        case '!':
        case '<':
        case '>':
        case '&':
        case '|':
            return readOperator();

        case '(':
            advance();
            return Token(Token::DELIMITER_LPAREN, "(", line, column - 1);

        case ')':
            advance();
            return Token(Token::DELIMITER_RPAREN, ")", line, column - 1);

        case '{':
            advance();
            return Token(Token::DELIMITER_LBRACE, "{", line, column - 1);

        case '}':
            advance();
            return Token(Token::DELIMITER_RBRACE, "}", line, column - 1);

        case '[':
            advance();
            return Token(Token::DELIMITER_LBRACKET, "[", line, column - 1);

        case ']':
            advance();
            return Token(Token::DELIMITER_RBRACKET, "]", line, column - 1);

        case ',':
            advance();
            return Token(Token::DELIMITER_COMMA, ",", line, column - 1);

        case ';':
            advance();
            return Token(Token::DELIMITER_SEMICOLON, ";", line, column - 1);

        default:
            throw std::runtime_error("Unknown character '" + std::string(1, ch) + "' at " +
                                     std::to_string(line) + ":" + std::to_string(column));
    }
}