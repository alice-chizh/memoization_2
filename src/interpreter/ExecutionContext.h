#ifndef EXECUTION_CONTEXT_H
#define EXECUTION_CONTEXT_H

#include "Value.h"
#include <map>
#include <vector>
#include <string>
#include <memory>

// Контекст выполнения (стек фреймов)
class ExecutionContext {
private:
    // Стек областей видимости
    std::vector<std::map<std::string, Value>> scopes;

public:
    ExecutionContext();

    // Управление областями видимости
    void enterScope();
    void exitScope();

    // Работа с переменными
    void declareVariable(const std::string& name, const Value& value);
    bool hasVariable(const std::string& name) const;
    Value getVariable(const std::string& name) const;
    void setVariable(const std::string& name, const Value& value);

    // Работа с массивами
    void declareArray(const std::string& name, const std::vector<Value>& elements);
    Value getArrayElement(const std::string& name, int index) const;
    void setArrayElement(const std::string& name, int index, const Value& value);
    int getArraySize(const std::string& name) const;

    // Получение текущей области видимости (для отладки)
    const std::map<std::string, Value>& getCurrentScope() const;
};

// Глобальный контекст
class GlobalContext {
public:
    std::map<std::string, Value> globalVariables;
    std::map<std::string, class FunctionDeclaration*> functions;

    // Добавление функции
    void addFunction(const std::string& name, class FunctionDeclaration* function);

    // Получение функции
    class FunctionDeclaration* getFunction(const std::string& name) const;

    // Проверка наличия функции
    bool hasFunction(const std::string& name) const;
};

#endif // EXECUTION_CONTEXT_H
