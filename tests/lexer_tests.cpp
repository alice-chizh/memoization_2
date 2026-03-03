#include "../src/lexer/Lexer.h"
#include <iostream>
#include <cassert>

void testBasicTokens() {
    std::cout << "Testing basic tokens..." << std::endl;

    std::string source = "int main() { return 42; }";
    Lexer lexer(source);

    Token token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_INT);
    assert(token.value == "int");

    token = lexer.nextToken();
    assert(token.type == Token::IDENTIFIER);
    assert(token.value == "main");

    token = lexer.nextToken();
    assert(token.type == Token::DELIMITER_LPAREN);
    assert(token.value == "(");

    token = lexer.nextToken();
    assert(token.type == Token::DELIMITER_RPAREN);
    assert(token.value == ")");

    token = lexer.nextToken();
    assert(token.type == Token::DELIMITER_LBRACE);
    assert(token.value == "{");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_RETURN);
    assert(token.value == "return");

    token = lexer.nextToken();
    assert(token.type == Token::LITERAL_INTEGER);
    assert(token.value == "42");

    token = lexer.nextToken();
    assert(token.type == Token::DELIMITER_SEMICOLON);
    assert(token.value == ";");

    token = lexer.nextToken();
    assert(token.type == Token::DELIMITER_RBRACE);
    assert(token.value == "}");

    token = lexer.nextToken();
    assert(token.type == Token::END_OF_FILE);

    std::cout << "Basic tokens test passed!" << std::endl;
}

void testOperators() {
    std::cout << "Testing operators..." << std::endl;

    std::string source = "+ - * / % == != < > <= >= = += -= *= /= ++ -- && || ! &";
    Lexer lexer(source);

    Token token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_PLUS);
    assert(token.value == "+");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_MINUS);
    assert(token.value == "-");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_STAR);
    assert(token.value == "*");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_SLASH);
    assert(token.value == "/");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_PERCENT);
    assert(token.value == "%");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_EQUAL);
    assert(token.value == "==");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_NOT_EQUAL);
    assert(token.value == "!=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_LESS);
    assert(token.value == "<");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_GREATER);
    assert(token.value == ">");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_LESS_EQUAL);
    assert(token.value == "<=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_GREATER_EQUAL);
    assert(token.value == ">=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_ASSIGN);
    assert(token.value == "=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_PLUS_ASSIGN);
    assert(token.value == "+=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_MINUS_ASSIGN);
    assert(token.value == "-=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_STAR_ASSIGN);
    assert(token.value == "*=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_SLASH_ASSIGN);
    assert(token.value == "/=");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_PLUS_PLUS);
    assert(token.value == "++");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_MINUS_MINUS);
    assert(token.value == "--");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_LOGICAL_AND);
    assert(token.value == "&&");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_LOGICAL_OR);
    assert(token.value == "||");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_LOGICAL_NOT);
    assert(token.value == "!");

    token = lexer.nextToken();
    assert(token.type == Token::OPERATOR_ADDRESS);
    assert(token.value == "&");

    token = lexer.nextToken();
    assert(token.type == Token::END_OF_FILE);

    std::cout << "Operators test passed!" << std::endl;
}

void testLiterals() {
    std::cout << "Testing literals..." << std::endl;

    std::string source = "123 3.14 \"hello\" 'c'";
    Lexer lexer(source);

    Token token = lexer.nextToken();
    assert(token.type == Token::LITERAL_INTEGER);
    assert(token.value == "123");

    token = lexer.nextToken();
    assert(token.type == Token::LITERAL_FLOAT);
    assert(token.value == "3.14");

    token = lexer.nextToken();
    assert(token.type == Token::LITERAL_STRING);
    assert(token.value == "hello");

    token = lexer.nextToken();
    assert(token.type == Token::LITERAL_CHAR);
    assert(token.value == "c");

    token = lexer.nextToken();
    assert(token.type == Token::END_OF_FILE);

    std::cout << "Literals test passed!" << std::endl;
}

void testKeywords() {
    std::cout << "Testing keywords..." << std::endl;

    std::string source = "int char float void if else while for return memo";
    Lexer lexer(source);

    Token token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_INT);
    assert(token.value == "int");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_CHAR);
    assert(token.value == "char");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_FLOAT);
    assert(token.value == "float");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_VOID);
    assert(token.value == "void");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_IF);
    assert(token.value == "if");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_ELSE);
    assert(token.value == "else");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_WHILE);
    assert(token.value == "while");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_FOR);
    assert(token.value == "for");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_RETURN);
    assert(token.value == "return");

    token = lexer.nextToken();
    assert(token.type == Token::KEYWORD_MEMO);
    assert(token.value == "memo");

    token = lexer.nextToken();
    assert(token.type == Token::END_OF_FILE);

    std::cout << "Keywords test passed!" << std::endl;
}

int main() {
    try {
        testBasicTokens();
        testOperators();
        testLiterals();
        testKeywords();

        std::cout << "All lexer tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}