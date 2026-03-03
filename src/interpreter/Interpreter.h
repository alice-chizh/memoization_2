#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "Value.h"
#include "ExecutionContext.h"
#include "../parser/AST.h"
#include "IncrementalMemoization.h"
#include "STMMemoization.h"
#include "Logger.h"
#include <memory>
#include <functional>
#include <vector>
#include <string>


// Предварительное объявление
class STMMemoizationSystem;

// Предварительное объявление
class IncrementalMemoizationSystem;

// Интерпретатор
class Interpreter : public ASTVisitor {
private:
    GlobalContext& globalContext;
    ExecutionContext executionContext;
    FileLogger& logger;
    IncrementalMemoizationSystem* incrementalMemoizer;
    STMMemoizationSystem* stmMemoizer;

    // Текущая транзакция для STM (если используется)
    int currentTransactionId;

    // Последнее вычисленное значение (для возврата значений из visit методов)
    Value lastEvaluatedValue;

    // Глубина рекурсии вызовов функций
    int callDepth;

    // Максимальная глубина рекурсии
    static const int MAX_CALL_DEPTH = 1000;

    // Вспомогательные методы
    Value evaluateExpression(Expression* expr);
    void executeStatement(Statement* stmt);
    Value callFunction(const std::string& name, const std::vector<Value>& arguments);

public:
    Interpreter(GlobalContext& globalContext,
                FileLogger& logger,
                IncrementalMemoizationSystem* incrementalMemoizer = nullptr,
                STMMemoizationSystem* stmMemoizer = nullptr);

    Value interpret(Program* program);

    // Методы для посетителя AST
    void visit(Program& program) override;
    void visit(VariableDeclaration& varDecl) override;
    void visit(FunctionDeclaration& funcDecl) override;
    void visit(BlockStatement& block) override;
    void visit(ExpressionStatement& exprStmt) override;
    void visit(IfStatement& ifStmt) override;
    void visit(WhileStatement& whileStmt) override;
    void visit(ForStatement& forStmt) override;
    void visit(ReturnStatement& returnStmt) override;
    void visit(IntegerLiteral& intLiteral) override;
    void visit(FloatLiteral& floatLiteral) override;
    void visit(CharLiteral& charLiteral) override;
    void visit(StringLiteral& stringLiteral) override;
    void visit(Identifier& identifier) override;
    void visit(BinaryExpression& binaryExpr) override;
    void visit(UnaryExpression& unaryExpr) override;
    void visit(CallExpression& callExpr) override;
    void visit(MemoExpression& memoExpr) override;
    void visit(ArrayIndexExpression& arrayIndexExpr) override;
};

#endif // INTERPRETER_H
