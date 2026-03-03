#ifndef AST_H
#define AST_H

#include <memory>
#include <vector>
#include <string>

// Базовый класс для всех узлов AST
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(class ASTVisitor& visitor) = 0;
};

// Базовый класс для выражений
class Expression : public ASTNode {
public:
    virtual ~Expression() = default;
};

// Базовый класс для операторов
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
};

// Типы данных
enum class DataType {
    INT,
    CHAR,
    FLOAT,
    VOID
};

// Объявление переменной
class VariableDeclaration : public Statement {
public:
    DataType type;
    std::string name;
    std::unique_ptr<Expression> initializer;

    VariableDeclaration(DataType type, const std::string& name, std::unique_ptr<Expression> initializer = nullptr)
            : type(type), name(name), initializer(std::move(initializer)) {}

    void accept(ASTVisitor& visitor) override;
};

// Объявление функции
class FunctionDeclaration : public ASTNode {
public:
    DataType returnType;
    std::string name;
    std::vector<std::pair<DataType, std::string>> parameters;
    std::unique_ptr<Statement> body;
    bool isMemoized; // Флаг мемоизации

    FunctionDeclaration(DataType returnType, const std::string& name, bool isMemoized = false)
            : returnType(returnType), name(name), isMemoized(isMemoized) {}

    void accept(ASTVisitor& visitor) override;
};

// Блок кода
class BlockStatement : public Statement {
public:
    std::vector<std::unique_ptr<Statement>> statements;

    BlockStatement() = default;

    void accept(ASTVisitor& visitor) override;
};

// Выражение как оператор
class ExpressionStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    ExpressionStatement(std::unique_ptr<Expression> expression)
            : expression(std::move(expression)) {}

    void accept(ASTVisitor& visitor) override;
};

// Условный оператор
class IfStatement : public Statement {
public:
    std::unique_ptr<Expression> condition;
    std::unique_ptr<Statement> thenBranch;
    std::unique_ptr<Statement> elseBranch;

    IfStatement(std::unique_ptr<Expression> condition,
                std::unique_ptr<Statement> thenBranch,
                std::unique_ptr<Statement> elseBranch = nullptr)
            : condition(std::move(condition)),
              thenBranch(std::move(thenBranch)),
              elseBranch(std::move(elseBranch)) {}

    void accept(ASTVisitor& visitor) override;
};

// Цикл while
class WhileStatement : public Statement {
public:
    std::unique_ptr<Expression> condition;
    std::unique_ptr<Statement> body;

    WhileStatement(std::unique_ptr<Expression> condition, std::unique_ptr<Statement> body)
            : condition(std::move(condition)), body(std::move(body)) {}

    void accept(ASTVisitor& visitor) override;
};

// Цикл for
class ForStatement : public Statement {
public:
    std::unique_ptr<Expression> initializer;
    std::unique_ptr<Expression> condition;
    std::unique_ptr<Expression> increment;
    std::unique_ptr<Statement> body;

    ForStatement(std::unique_ptr<Expression> initializer,
                 std::unique_ptr<Expression> condition,
                 std::unique_ptr<Expression> increment,
                 std::unique_ptr<Statement> body)
            : initializer(std::move(initializer)),
              condition(std::move(condition)),
              increment(std::move(increment)),
              body(std::move(body)) {}

    void accept(ASTVisitor& visitor) override;
};

// Оператор return
class ReturnStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    ReturnStatement(std::unique_ptr<Expression> expression = nullptr)
            : expression(std::move(expression)) {}

    void accept(ASTVisitor& visitor) override;
};

// Литералы
class IntegerLiteral : public Expression {
public:
    int value;

    IntegerLiteral(int value) : value(value) {}

    void accept(ASTVisitor& visitor) override;
};

class FloatLiteral : public Expression {
public:
    float value;

    FloatLiteral(float value) : value(value) {}

    void accept(ASTVisitor& visitor) override;
};

class CharLiteral : public Expression {
public:
    char value;

    CharLiteral(char value) : value(value) {}

    void accept(ASTVisitor& visitor) override;
};

class StringLiteral : public Expression {
public:
    std::string value;

    StringLiteral(const std::string& value) : value(value) {}

    void accept(ASTVisitor& visitor) override;
};

// Идентификатор
class Identifier : public Expression {
public:
    std::string name;

    Identifier(const std::string& name) : name(name) {}

    void accept(ASTVisitor& visitor) override;
};

// Бинарные операции
class BinaryExpression : public Expression {
public:
    enum class Operator {
        ADD, SUB, MUL, DIV, MOD,
        EQ, NE, LT, GT, LE, GE,
        LOGICAL_AND, LOGICAL_OR,
        ASSIGN, ADD_ASSIGN, SUB_ASSIGN, MUL_ASSIGN, DIV_ASSIGN
    };

    Operator op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;

    BinaryExpression(Operator op, std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
            : op(op), left(std::move(left)), right(std::move(right)) {}

    void accept(ASTVisitor& visitor) override;
};

// Унарные операции
class UnaryExpression : public Expression {
public:
    enum class Operator {
        PLUS, MINUS, LOGICAL_NOT, ADDRESS, DEREFERENCE,
        PRE_INCREMENT, PRE_DECREMENT, POST_INCREMENT, POST_DECREMENT
    };

    Operator op;
    std::unique_ptr<Expression> operand;

    UnaryExpression(Operator op, std::unique_ptr<Expression> operand)
            : op(op), operand(std::move(operand)) {}

    void accept(ASTVisitor& visitor) override;
};

// Вызов функции
class CallExpression : public Expression {
public:
    std::string functionName;
    std::vector<std::unique_ptr<Expression>> arguments;

    CallExpression(const std::string& functionName, std::vector<std::unique_ptr<Expression>> arguments)
            : functionName(functionName), arguments(std::move(arguments)) {}

    void accept(ASTVisitor& visitor) override;
};

// Мемоизированное выражение
class MemoExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    MemoExpression(std::unique_ptr<Expression> expression)
            : expression(std::move(expression)) {}

    void accept(ASTVisitor& visitor) override;
};

// Индексация массива
class ArrayIndexExpression : public Expression {
public:
    std::unique_ptr<Expression> array;
    std::unique_ptr<Expression> index;

    ArrayIndexExpression(std::unique_ptr<Expression> array, std::unique_ptr<Expression> index)
            : array(std::move(array)), index(std::move(index)) {}

    void accept(ASTVisitor& visitor) override;
};

// Корневой узел программы
class Program : public ASTNode {
public:
    std::vector<std::unique_ptr<FunctionDeclaration>> functions;
    std::vector<std::unique_ptr<VariableDeclaration>> globalVariables;

    Program() = default;

    void accept(ASTVisitor& visitor) override;
};

// Базовый класс для посетителя AST
class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    // Методы для посещения узлов
    virtual void visit(Program& program) = 0;
    virtual void visit(VariableDeclaration& varDecl) = 0;
    virtual void visit(FunctionDeclaration& funcDecl) = 0;
    virtual void visit(BlockStatement& block) = 0;
    virtual void visit(ExpressionStatement& exprStmt) = 0;
    virtual void visit(IfStatement& ifStmt) = 0;
    virtual void visit(WhileStatement& whileStmt) = 0;
    virtual void visit(ForStatement& forStmt) = 0;
    virtual void visit(ReturnStatement& returnStmt) = 0;
    virtual void visit(IntegerLiteral& intLiteral) = 0;
    virtual void visit(FloatLiteral& floatLiteral) = 0;
    virtual void visit(CharLiteral& charLiteral) = 0;
    virtual void visit(StringLiteral& stringLiteral) = 0;
    virtual void visit(Identifier& identifier) = 0;
    virtual void visit(BinaryExpression& binaryExpr) = 0;
    virtual void visit(UnaryExpression& unaryExpr) = 0;
    virtual void visit(CallExpression& callExpr) = 0;
    virtual void visit(MemoExpression& memoExpr) = 0;
    virtual void visit(ArrayIndexExpression& arrayIndexExpr) = 0;
};

#endif // AST_H