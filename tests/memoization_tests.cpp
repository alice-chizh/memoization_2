#include "../src/interpreter/IncrementalMemoization.h"
#include "../src/interpreter/STMMemoization.h"
#include "../src/interpreter/Value.h"
#include <iostream>
#include <cassert>
#include <vector>

// Тест для инкрементной мемоизации
void testIncrementalMemoization() {
    std::cout << "Testing incremental memoization..." << std::endl;

    IncrementalMemoizationSystem memoizer;

    // Тест простой функции
    std::vector<Value> args1 = {Value(5)};
    int callCount = 0;

    auto computation = [&callCount]() -> Value {
        callCount++;
        return Value(25); // 5 * 5
    };

    // Первый вызов - должно выполниться вычисление
    Value result1 = memoizer.callMemoizedFunction("square", args1, computation);
    assert(result1.asInt() == 25);
    assert(callCount == 1);

    // Второй вызов с теми же аргументами - должно взяться из кэша
    Value result2 = memoizer.callMemoizedFunction("square", args1, computation);
    assert(result2.asInt() == 25);
    assert(callCount == 1); // Вычисление не должно выполниться второй раз

    // Вызов с другими аргументами - должно выполниться вычисление
    std::vector<Value> args2 = {Value(3)};
    Value result3 = memoizer.callMemoizedFunction("square", args2, computation);
    assert(result3.asInt() == 25); // Функция возвращает константу для теста
    assert(callCount == 2); // Вычисление должно выполниться второй раз

    std::cout << "Incremental memoization test passed!" << std::endl;
}

// Тест для STM мемоизации
void testSTMMemoization() {
    std::cout << "Testing STM memoization..." << std::endl;

    STMMemoizationSystem memoizer;

    // Тест простой функции
    std::vector<Value> args1 = {Value(5)};
    int callCount = 0;

    auto computation = [&callCount](int transactionId) -> Value {
        callCount++;
        return Value(25); // 5 * 5
    };

    // Первый вызов - должно выполниться вычисление
    Value result1 = memoizer.callMemoizedFunction("square", args1, computation);
    assert(result1.asInt() == 25);
    assert(callCount == 1);

    // Второй вызов с теми же аргументами - должно взяться из кэша
    Value result2 = memoizer.callMemoizedFunction("square", args1, computation);
    assert(result2.asInt() == 25);
    assert(callCount == 1); // Вычисление не должно выполниться второй раз

    // Вызов с другими аргументами - должно выполниться вычисление
    std::vector<Value> args2 = {Value(3)};
    Value result3 = memoizer.callMemoizedFunction("square", args2, computation);
    assert(result3.asInt() == 25); // Функция возвращает константу для теста
    assert(callCount == 2); // Вычисление должно выполниться второй раз

    std::cout << "STM memoization test passed!" << std::endl;
}

// Тест для проверки статистики
void testMemoizationStatistics() {
    std::cout << "Testing memoization statistics..." << std::endl;

    IncrementalMemoizationSystem incrementalMemoizer;
    STMMemoizationSystem stmMemoizer;

    // Проверяем начальную статистику
    auto incrementalStats = incrementalMemoizer.getStatistics();
    assert(incrementalStats.first == 0); // totalCalls
    assert(incrementalStats.second == 0); // cacheHits

    auto stmStats = stmMemoizer.getStatistics();
    assert(stmStats.first == 0); // totalCalls
    assert(stmStats.second == 0); // cacheHits

    // Выполняем несколько вызовов
    std::vector<Value> args = {Value(5)};
    auto computation = []() -> Value {
        return Value(25);
    };

    incrementalMemoizer.callMemoizedFunction("test", args, computation);
    incrementalMemoizer.callMemoizedFunction("test", args, computation); // Кэшированный вызов

    stmMemoizer.callMemoizedFunction("test", args, computation);
    stmMemoizer.callMemoizedFunction("test", args, computation); // Кэшированный вызов

    // Проверяем статистику после вызовов
    incrementalStats = incrementalMemoizer.getStatistics();
    assert(incrementalStats.first == 2); // totalCalls
    assert(incrementalStats.second == 1); // cacheHits

    stmStats = stmMemoizer.getStatistics();
    assert(stmStats.first == 2); // totalCalls
    assert(stmStats.second == 1); // cacheHits

    std::cout << "Memoization statistics test passed!" << std::endl;
}

int main() {
    try {
        testIncrementalMemoization();
        testSTMMemoization();
        testMemoizationStatistics();

        std::cout << "All memoization tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}