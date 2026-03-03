#include "Parser.h"
#include <stdexcept>
#include <iostream>

Parser::Parser(Lexer& lexer) : lexer(lexer) {
    advance();
}

void Parser::advance() {
    currentToken = lexer.nextToken();
}

void Parser::expect(Token::Type type) {
    if (currentToken.type != type) {
        throw std::runtime_error("Expected " + Token(type, "", 0, 0).typeToString() +
                                 " but got " + currentToken.typeToString() +
                                 " at " + std::to_string(currentToken.line) + ":" +
                                 std::to_string(currentToken.column));
    }
    advance();
}

bool Parser::match(Token::Type type) {
    if (currentToken.type == type) {
        advance();
        return true;
    }
    return false;
}

DataType Parser::parseDataType() {
    switch (currentToken.type) {
        case Token::KEYWORD_INT:
            advance();
            return DataType::INT;
        case Token::KEYWORD_CHAR:
            advance();
            return DataType::CHAR;
        case Token::KEYWORD_FLOAT:
            advance();
            return DataType::FLOAT;
        case Token::KEYWORD_VOID:
            advance();
            return DataType::VOID;
        default:
            throw std::runtime_error("Expected data type at " +
                                     std::to_string(currentToken.line) + ":" +
                                     std::to_string(currentToken.column));
    }
}

std::unique_ptr<Program> Parser::parse() {
    return parseProgram();
}

std::unique_ptr<Program> Parser::parseProgram() {
    auto program = std::make_unique<Program>();

    while (currentToken.type != Token::END_OF_FILE) {
        // Проверяем, есть ли ключевое слово "memo" перед типом
        bool isMemoized = false;
        while (currentToken.type == Token::KEYWORD_MEMO) {
            isMemoized = true;
            advance(); // Пропускаем ключевое слово "memo"
        }

        if (currentToken.type == Token::KEYWORD_INT ||
            currentToken.type == Token::KEYWORD_CHAR ||
            currentToken.type == Token::KEYWORD_FLOAT ||
            currentToken.type == Token::KEYWORD_VOID) {

            // Сохраняем позицию для определения, это переменная или функция
            auto savedToken = currentToken;

            DataType type = parseDataType();

            if (currentToken.type == Token::IDENTIFIER) {
                std::string name = currentToken.value;
                advance();

                if (currentToken.type == Token::DELIMITER_LPAREN) {
                    // Это функция
                    advance(); // Пропускаем '('

                    auto func = std::make_unique<FunctionDeclaration>(type, name, isMemoized);

                    // Парсим параметры
                    if (currentToken.type != Token::DELIMITER_RPAREN) {
                        while (true) {
                            DataType paramType = parseDataType();
                            if (currentToken.type != Token::IDENTIFIER) {
                                throw std::runtime_error("Expected parameter name at " +
                                                         std::to_string(currentToken.line) + ":" +
                                                         std::to_string(currentToken.column));
                            }
                            std::string paramName = currentToken.value;
                            advance();
                            func->parameters.push_back({paramType, paramName});

                            if (!match(Token::DELIMITER_COMMA)) {
                                break;
                            }
                        }
                    }

                    expect(Token::DELIMITER_RPAREN);
                    func->body = parseBlock();
                    program->functions.push_back(std::move(func));
                } else {
                    // Это переменная
                    auto var = std::make_unique<VariableDeclaration>(type, name);
                    if (match(Token::OPERATOR_ASSIGN)) {
                        var->initializer = parseExpression();
                    }
                    expect(Token::DELIMITER_SEMICOLON);
                    program->globalVariables.push_back(std::move(var));
                }
            } else {
                throw std::runtime_error("Expected identifier at " +
                                         std::to_string(currentToken.line) + ":" +
                                         std::to_string(currentToken.column));
            }
        } else {
            throw std::runtime_error("Unexpected token " + currentToken.typeToString() +
                                     " at " + std::to_string(currentToken.line) + ":" +
                                     std::to_string(currentToken.column));
        }
    }

    return program;
}

std::unique_ptr<FunctionDeclaration> Parser::parseFunction() {
    // Эта функция уже реализована в parseProgram
    throw std::runtime_error("Not implemented");
}

std::unique_ptr<VariableDeclaration> Parser::parseVariableDeclaration() {
    DataType type = parseDataType();

    if (currentToken.type != Token::IDENTIFIER) {
        throw std::runtime_error("Expected variable name at " +
                                 std::to_string(currentToken.line) + ":" +
                                 std::to_string(currentToken.column));
    }

    std::string name = currentToken.value;
    advance();

    auto var = std::make_unique<VariableDeclaration>(type, name);

    if (match(Token::OPERATOR_ASSIGN)) {
        var->initializer = parseExpression();
    }

    expect(Token::DELIMITER_SEMICOLON);

    return var;
}

std::unique_ptr<BlockStatement> Parser::parseBlock() {
    expect(Token::DELIMITER_LBRACE);

    auto block = std::make_unique<BlockStatement>();

    while (currentToken.type != Token::DELIMITER_RBRACE &&
           currentToken.type != Token::END_OF_FILE) {
        block->statements.push_back(parseStatement());
    }

    expect(Token::DELIMITER_RBRACE);

    return block;
}

std::unique_ptr<Statement> Parser::parseStatement() {
    switch (currentToken.type) {
        case Token::KEYWORD_INT:
        case Token::KEYWORD_CHAR:
        case Token::KEYWORD_FLOAT:
        case Token::KEYWORD_VOID:
            // Может быть объявление переменной
        {
            auto savedToken = currentToken;
            DataType type = parseDataType();

            if (currentToken.type == Token::IDENTIFIER) {
                std::string name = currentToken.value;
                advance();

                if (currentToken.type == Token::OPERATOR_ASSIGN ||
                    currentToken.type == Token::DELIMITER_SEMICOLON) {
                    // Это объявление переменной
                    auto var = std::make_unique<VariableDeclaration>(type, name);
                    if (match(Token::OPERATOR_ASSIGN)) {
                        var->initializer = parseExpression();
                    }
                    expect(Token::DELIMITER_SEMICOLON);
                    return var;
                } else {
                    throw std::runtime_error("Unexpected token in variable declaration at " +
                                             std::to_string(currentToken.line) + ":" +
                                             std::to_string(currentToken.column));
                }
            } else {
                throw std::runtime_error("Expected variable name at " +
                                         std::to_string(currentToken.line) + ":" +
                                         std::to_string(currentToken.column));
            }
        }

        case Token::KEYWORD_IF:
        {
            advance();
            expect(Token::DELIMITER_LPAREN);
            auto condition = parseExpression();
            expect(Token::DELIMITER_RPAREN);

            auto thenBranch = parseStatement();
            std::unique_ptr<Statement> elseBranch = nullptr;

            if (currentToken.type == Token::KEYWORD_ELSE) {
                advance();
                elseBranch = parseStatement();
            }

            return std::make_unique<IfStatement>(std::move(condition),
                                                 std::move(thenBranch),
                                                 std::move(elseBranch));
        }

        case Token::KEYWORD_WHILE:
        {
            advance();
            expect(Token::DELIMITER_LPAREN);
            auto condition = parseExpression();
            expect(Token::DELIMITER_RPAREN);

            auto body = parseStatement();

            return std::make_unique<WhileStatement>(std::move(condition),
                                                    std::move(body));
        }

        case Token::KEYWORD_FOR:
        {
            advance();
            expect(Token::DELIMITER_LPAREN);

            std::unique_ptr<Expression> initializer = nullptr;
            if (currentToken.type != Token::DELIMITER_SEMICOLON) {
                initializer = parseExpression();
            }
            expect(Token::DELIMITER_SEMICOLON);

            std::unique_ptr<Expression> condition = nullptr;
            if (currentToken.type != Token::DELIMITER_SEMICOLON) {
                condition = parseExpression();
            }
            expect(Token::DELIMITER_SEMICOLON);

            std::unique_ptr<Expression> increment = nullptr;
            if (currentToken.type != Token::DELIMITER_RPAREN) {
                increment = parseExpression();
            }
            expect(Token::DELIMITER_RPAREN);

            auto body = parseStatement();

            return std::make_unique<ForStatement>(std::move(initializer),
                                                  std::move(condition),
                                                  std::move(increment),
                                                  std::move(body));
        }

        case Token::KEYWORD_RETURN:
        {
            advance();
            std::unique_ptr<Expression> expr = nullptr;
            if (currentToken.type != Token::DELIMITER_SEMICOLON) {
                expr = parseExpression();
            }
            expect(Token::DELIMITER_SEMICOLON);

            return std::make_unique<ReturnStatement>(std::move(expr));
        }

        case Token::DELIMITER_LBRACE:
            return parseBlock();

        case Token::DELIMITER_SEMICOLON:
            // Пустой оператор
            advance();
            return std::make_unique<ExpressionStatement>(nullptr);

        default:
            // Выражение
        {
            auto expr = parseExpression();
            expect(Token::DELIMITER_SEMICOLON);
            return std::make_unique<ExpressionStatement>(std::move(expr));
        }
    }
}

std::unique_ptr<Expression> Parser::parseExpression() {
    return parseAssignmentExpression();
}

std::unique_ptr<Expression> Parser::parseAssignmentExpression() {
    auto left = parseLogicalOrExpression();

    switch (currentToken.type) {
        case Token::OPERATOR_ASSIGN:
        case Token::OPERATOR_PLUS_ASSIGN:
        case Token::OPERATOR_MINUS_ASSIGN:
        case Token::OPERATOR_STAR_ASSIGN:
        case Token::OPERATOR_SLASH_ASSIGN:
        {
            Token::Type opType = currentToken.type;
            advance();
            auto right = parseAssignmentExpression();

            BinaryExpression::Operator op;
            switch (opType) {
                case Token::OPERATOR_ASSIGN: op = BinaryExpression::Operator::ASSIGN; break;
                case Token::OPERATOR_PLUS_ASSIGN: op = BinaryExpression::Operator::ADD_ASSIGN; break;
                case Token::OPERATOR_MINUS_ASSIGN: op = BinaryExpression::Operator::SUB_ASSIGN; break;
                case Token::OPERATOR_STAR_ASSIGN: op = BinaryExpression::Operator::MUL_ASSIGN; break;
                case Token::OPERATOR_SLASH_ASSIGN: op = BinaryExpression::Operator::DIV_ASSIGN; break;
                default: throw std::runtime_error("Unexpected assignment operator");
            }

            return std::make_unique<BinaryExpression>(op, std::move(left), std::move(right));
        }
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseLogicalOrExpression() {
    auto left = parseLogicalAndExpression();

    while (currentToken.type == Token::OPERATOR_LOGICAL_OR) {
        advance();
        auto right = parseLogicalAndExpression();
        left = std::make_unique<BinaryExpression>(BinaryExpression::Operator::LOGICAL_OR,
                                                  std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseLogicalAndExpression() {
    auto left = parseEqualityExpression();

    while (currentToken.type == Token::OPERATOR_LOGICAL_AND) {
        advance();
        auto right = parseEqualityExpression();
        left = std::make_unique<BinaryExpression>(BinaryExpression::Operator::LOGICAL_AND,
                                                  std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseEqualityExpression() {
    auto left = parseRelationalExpression();

    while (currentToken.type == Token::OPERATOR_EQUAL ||
           currentToken.type == Token::OPERATOR_NOT_EQUAL) {
        Token::Type opType = currentToken.type;
        advance();
        auto right = parseRelationalExpression();

        BinaryExpression::Operator op;
        switch (opType) {
            case Token::OPERATOR_EQUAL: op = BinaryExpression::Operator::EQ; break;
            case Token::OPERATOR_NOT_EQUAL: op = BinaryExpression::Operator::NE; break;
            default: throw std::runtime_error("Unexpected equality operator");
        }

        left = std::make_unique<BinaryExpression>(op, std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseRelationalExpression() {
    auto left = parseAdditiveExpression();

    while (currentToken.type == Token::OPERATOR_LESS ||
           currentToken.type == Token::OPERATOR_GREATER ||
           currentToken.type == Token::OPERATOR_LESS_EQUAL ||
           currentToken.type == Token::OPERATOR_GREATER_EQUAL) {
        Token::Type opType = currentToken.type;
        advance();
        auto right = parseAdditiveExpression();

        BinaryExpression::Operator op;
        switch (opType) {
            case Token::OPERATOR_LESS: op = BinaryExpression::Operator::LT; break;
            case Token::OPERATOR_GREATER: op = BinaryExpression::Operator::GT; break;
            case Token::OPERATOR_LESS_EQUAL: op = BinaryExpression::Operator::LE; break;
            case Token::OPERATOR_GREATER_EQUAL: op = BinaryExpression::Operator::GE; break;
            default: throw std::runtime_error("Unexpected relational operator");
        }

        left = std::make_unique<BinaryExpression>(op, std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseAdditiveExpression() {
    auto left = parseMultiplicativeExpression();

    while (currentToken.type == Token::OPERATOR_PLUS ||
           currentToken.type == Token::OPERATOR_MINUS) {
        Token::Type opType = currentToken.type;
        advance();
        auto right = parseMultiplicativeExpression();

        BinaryExpression::Operator op;
        switch (opType) {
            case Token::OPERATOR_PLUS: op = BinaryExpression::Operator::ADD; break;
            case Token::OPERATOR_MINUS: op = BinaryExpression::Operator::SUB; break;
            default: throw std::runtime_error("Unexpected additive operator");
        }

        left = std::make_unique<BinaryExpression>(op, std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseMultiplicativeExpression() {
    auto left = parseUnaryExpression();

    while (currentToken.type == Token::OPERATOR_STAR ||
           currentToken.type == Token::OPERATOR_SLASH ||
           currentToken.type == Token::OPERATOR_PERCENT) {
        Token::Type opType = currentToken.type;
        advance();
        auto right = parseUnaryExpression();

        BinaryExpression::Operator op;
        switch (opType) {
            case Token::OPERATOR_STAR: op = BinaryExpression::Operator::MUL; break;
            case Token::OPERATOR_SLASH: op = BinaryExpression::Operator::DIV; break;
            case Token::OPERATOR_PERCENT: op = BinaryExpression::Operator::MOD; break;
            default: throw std::runtime_error("Unexpected multiplicative operator");
        }

        left = std::make_unique<BinaryExpression>(op, std::move(left), std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseUnaryExpression() {
    switch (currentToken.type) {
        case Token::OPERATOR_PLUS:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::PLUS,
                                                     parseUnaryExpression());

        case Token::OPERATOR_MINUS:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::MINUS,
                                                     parseUnaryExpression());

        case Token::OPERATOR_LOGICAL_NOT:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::LOGICAL_NOT,
                                                     parseUnaryExpression());

        case Token::OPERATOR_ADDRESS:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::ADDRESS,
                                                     parseUnaryExpression());

        case Token::OPERATOR_STAR:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::DEREFERENCE,
                                                     parseUnaryExpression());

        case Token::OPERATOR_PLUS_PLUS:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::PRE_INCREMENT,
                                                     parseUnaryExpression());

        case Token::OPERATOR_MINUS_MINUS:
            advance();
            return std::make_unique<UnaryExpression>(UnaryExpression::Operator::PRE_DECREMENT,
                                                     parseUnaryExpression());

        default:
            return parsePostfixExpression();
    }
}

std::unique_ptr<Expression> Parser::parsePostfixExpression() {
    auto expr = parsePrimaryExpression();

    while (currentToken.type == Token::OPERATOR_PLUS_PLUS ||
           currentToken.type == Token::OPERATOR_MINUS_MINUS ||
           currentToken.type == Token::DELIMITER_LPAREN ||
           currentToken.type == Token::DELIMITER_LBRACKET) {
        switch (currentToken.type) {
            case Token::OPERATOR_PLUS_PLUS:
                advance();
                expr = std::make_unique<UnaryExpression>(UnaryExpression::Operator::POST_INCREMENT,
                                                         std::move(expr));
                break;

            case Token::OPERATOR_MINUS_MINUS:
                advance();
                expr = std::make_unique<UnaryExpression>(UnaryExpression::Operator::POST_DECREMENT,
                                                         std::move(expr));
                break;

            case Token::DELIMITER_LPAREN:
            {
                advance(); // Пропускаем '('

                std::vector<std::unique_ptr<Expression>> arguments;

                if (currentToken.type != Token::DELIMITER_RPAREN) {
                    while (true) {
                        arguments.push_back(parseAssignmentExpression());

                        if (!match(Token::DELIMITER_COMMA)) {
                            break;
                        }
                    }
                }

                expect(Token::DELIMITER_RPAREN);

                if (auto identifier = dynamic_cast<Identifier*>(expr.get())) {
                    expr = std::make_unique<CallExpression>(identifier->name, std::move(arguments));
                } else {
                    throw std::runtime_error("Function call on non-identifier at " +
                                             std::to_string(currentToken.line) + ":" +
                                             std::to_string(currentToken.column));
                }
            }
                break;

            case Token::DELIMITER_LBRACKET:
            {
                advance(); // Пропускаем '['
                auto index = parseExpression();
                expect(Token::DELIMITER_RBRACKET);
                expr = std::make_unique<ArrayIndexExpression>(std::move(expr), std::move(index));
            }
                break;

            default:
                break;
        }
    }

    return expr;
}

std::unique_ptr<Expression> Parser::parsePrimaryExpression() {
    switch (currentToken.type) {
        case Token::LITERAL_INTEGER:
        {
            int value = std::stoi(currentToken.value);
            advance();
            return std::make_unique<IntegerLiteral>(value);
        }

        case Token::LITERAL_FLOAT:
        {
            float value = std::stof(currentToken.value);
            advance();
            return std::make_unique<FloatLiteral>(value);
        }

        case Token::LITERAL_CHAR:
        {
            char value = currentToken.value[0];
            advance();
            return std::make_unique<CharLiteral>(value);
        }

        case Token::LITERAL_STRING:
        {
            std::string value = currentToken.value;
            advance();
            return std::make_unique<StringLiteral>(value);
        }

        case Token::KEYWORD_MEMO:
        {
            advance(); // Пропускаем ключевое слово "memo"
            expect(Token::DELIMITER_LPAREN);
            auto expr = parseExpression();
            expect(Token::DELIMITER_RPAREN);
            return std::make_unique<MemoExpression>(std::move(expr));
        }

        case Token::IDENTIFIER:
        {
            std::string name = currentToken.value;
            advance();
            return std::make_unique<Identifier>(name);
        }

        case Token::DELIMITER_LPAREN:
        {
            advance(); // Пропускаем '('
            auto expr = parseExpression();
            expect(Token::DELIMITER_RPAREN);
            return expr;
        }

        default:
            throw std::runtime_error("Unexpected token in primary expression: " +
                                     currentToken.typeToString() + " at " +
                                     std::to_string(currentToken.line) + ":" +
                                     std::to_string(currentToken.column));
    }
}
