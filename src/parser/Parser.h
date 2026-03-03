#ifndef PARSER_H
#define PARSER_H

#include "AST.h"
#include "../lexer/Lexer.h"
#include <memory>

class Parser {
private:
    Lexer& lexer;
    Token currentToken;

    // Вспомогательные методы
    void advance();
    void expect(Token::Type type);
    bool match(Token::Type type);

    // Методы парсинга
    std::unique_ptr<Program> parseProgram();
    std::unique_ptr<FunctionDeclaration> parseFunction();
    std::unique_ptr<VariableDeclaration> parseVariableDeclaration();
    std::unique_ptr<Statement> parseStatement();
    std::unique_ptr<BlockStatement> parseBlock();
    std::unique_ptr<Expression> parseExpression();
    std::unique_ptr<Expression> parseAssignmentExpression();
    std::unique_ptr<Expression> parseLogicalOrExpression();
    std::unique_ptr<Expression> parseLogicalAndExpression();
    std::unique_ptr<Expression> parseEqualityExpression();
    std::unique_ptr<Expression> parseRelationalExpression();
    std::unique_ptr<Expression> parseAdditiveExpression();
    std::unique_ptr<Expression> parseMultiplicativeExpression();
    std::unique_ptr<Expression> parseUnaryExpression();
    std::unique_ptr<Expression> parsePostfixExpression();
    std::unique_ptr<Expression> parsePrimaryExpression();

    // Вспомогательные методы для типов
    DataType parseDataType();

public:
    Parser(Lexer& lexer);
    std::unique_ptr<Program> parse();
};

#endif // PARSER_H
