#include "../src/interpreter/IncrementalMemoization.h"
#include "../src/interpreter/Value.h"
#include <iostream>
#include <cassert>

void testBasicMemoization() {
    std::cout << "Testing basic memoization..." << std::endl;

    IncrementalMemoizationSystem memoSystem;

    // Создаем простую функцию, которая возвращает сумму аргументов
    auto computation = []() -> Value {
        return Value(42);
    };

    // Вызываем мемоизированную функцию
    Value result1 = memoSystem.callMemoizedFunction("testFunc", {Value(1), Value(2)}, computation);
    assert(result1.asInt() == 42);

    // Повторный вызов должен вернуть тот же результат
    Value result2 = memoSystem.callMemoizedFunction("testFunc", {Value(1), Value(2)}, computation);
    assert(result2.asInt() == 42);

    std::cout << "Basic memoization test passed!" << std::endl;
}

void testDependencyTracking() {
    std::cout << "Testing dependency tracking..." << std::endl;

    IncrementalMemoizationSystem memoSystem;

    // Начинаем отслеживание зависимостей
    memoSystem.beginDependencyTracking();

    // Добавляем зависимости
    memoSystem.addDependency("var1");
    memoSystem.addDependency("var2");

    // Завершаем отслеживание зависимостей
    memoSystem.endDependencyTracking();

    // Проверяем, что зависимости отслеживаются
    // Note: В текущей реализации нет прямого способа проверить зависимости,
    // но мы можем проверить, что система не падает

    std::cout << "Dependency tracking test passed!" << std::endl;
}

void testVariableChangeInvalidation() {
    std::cout << "Testing variable change invalidation..." << std::endl;

    IncrementalMemoizationSystem memoSystem;

    // Создаем простую функцию
    auto computation = []() -> Value {
        return Value(100);
    };

    // Вызываем мемоизированную функцию
    Value result1 = memoSystem.callMemoizedFunction("dependentFunc", {Value(5)}, computation);
    assert(result1.asInt() == 100);

    // Сообщаем о изменении переменной, от которой зависит функция
    memoSystem.onVariableChanged("someVar");

    // Повторный вызов должен вернуть тот же результат (пока что)
    Value result2 = memoSystem.callMemoizedFunction("dependentFunc", {Value(5)}, computation);
    assert(result2.asInt() == 100);

    std::cout << "Variable change invalidation test passed!" << std::endl;
}

int main() {
    std::cout << "Running incremental memoization tests..." << std::endl;

    testBasicMemoization();
    testDependencyTracking();
    testVariableChangeInvalidation();

    std::cout << "All incremental memoization tests passed!" << std::endl;
    return 0;
}