#include "../src/interpreter/STMMemoization.h"
#include "../src/interpreter/Value.h"
#include <iostream>
#include <cassert>
#include <thread>
#include <vector>

void testBasicSTM() {
    std::cout << "Testing basic STM functionality..." << std::endl;

    STMMemoizationSystem stmSystem;

    // Начинаем транзакцию
    int transactionId = stmSystem.beginTransaction();

    // Записываем значение в транзакции
    stmSystem.write("var1", Value(42), transactionId);

    // Читаем значение в транзакции
    Value readValue = stmSystem.read("var1", transactionId);
    assert(readValue.asInt() == 42);

    // Коммитим транзакцию
    bool committed = stmSystem.commitTransaction(transactionId);
    assert(committed);

    // Читаем значение вне транзакции
    Value globalValue = stmSystem.getGlobalVariable("var1");
    assert(globalValue.asInt() == 42);

    std::cout << "Basic STM functionality test passed!" << std::endl;
}

void testMemoizationWithSTM() {
    std::cout << "Testing memoization with STM..." << std::endl;

    STMMemoizationSystem stmSystem;

    // Создаем функцию, которая использует STM
    auto computation = [&](int transactionId) -> Value {
        // Читаем значение переменной
        Value value = stmSystem.read("input", transactionId);
        // Возвращаем удвоенное значение
        return Value(value.asInt() * 2);
    };

    // Устанавливаем входное значение
    stmSystem.setGlobalVariable("input", Value(5));

    // Вызываем мемоизированную функцию
    Value result1 = stmSystem.callMemoizedFunction("doubleFunc", {Value(5)}, computation);
    assert(result1.asInt() == 10);

    // Повторный вызов должен вернуть тот же результат из кэша
    Value result2 = stmSystem.callMemoizedFunction("doubleFunc", {Value(5)}, computation);
    assert(result2.asInt() == 10);

    std::cout << "Memoization with STM test passed!" << std::endl;
}

void testConcurrentTransactions() {
    std::cout << "Testing concurrent transactions..." << std::endl;

    STMMemoizationSystem stmSystem;

    // Создаем несколько потоков, каждый из которых выполняет транзакцию
    std::vector<std::thread> threads;

    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&stmSystem, i]() {
            // Начинаем транзакцию
            int transactionId = stmSystem.beginTransaction();

            // Записываем уникальное значение для каждого потока
            stmSystem.write("thread_var", Value(i), transactionId);

            // Читаем значение
            Value readValue = stmSystem.read("thread_var", transactionId);
            assert(readValue.asInt() == i);

            // Коммитим транзакцию
            bool committed = stmSystem.commitTransaction(transactionId);
            assert(committed);
        });
    }

    // Ждем завершения всех потоков
    for (auto& thread : threads) {
        thread.join();
    }

    std::cout << "Concurrent transactions test passed!" << std::endl;
}

int main() {
    std::cout << "Running STM memoization tests..." << std::endl;

    testBasicSTM();
    testMemoizationWithSTM();
    testConcurrentTransactions();

    std::cout << "All STM memoization tests passed!" << std::endl;
    return 0;
}