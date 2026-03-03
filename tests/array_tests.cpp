#include "../src/interpreter/ExecutionContext.h"
#include "../src/interpreter/Value.h"
#include <iostream>
#include <cassert>
#include <vector>

void testArrayOperations() {
    std::cout << "Testing array operations..." << std::endl;

    ExecutionContext context;

    // Создаем массив
    std::vector<Value> elements = {Value(1), Value(2), Value(3), Value(4), Value(5)};
    context.declareArray("test_array", elements);

    // Проверяем размер массива
    int size = context.getArraySize("test_array");
    assert(size == 5);

    // Проверяем элементы массива
    for (int i = 0; i < 5; i++) {
        Value element = context.getArrayElement("test_array", i);
        assert(element.asInt() == i + 1);
    }

    // Проверяем установку элементов
    context.setArrayElement("test_array", 2, Value(10));
    Value modifiedElement = context.getArrayElement("test_array", 2);
    assert(modifiedElement.asInt() == 10);

    std::cout << "Array operations test passed!" << std::endl;
}

void testArrayInFunction() {
    std::cout << "Testing array in function context..." << std::endl;

    ExecutionContext context;

    // Создаем массив
    std::vector<Value> elements = {Value(10), Value(20), Value(30)};
    context.declareArray("numbers", elements);

    // Входим в новую область видимости (имитация вызова функции)
    context.enterScope();

    // Проверяем доступ к массиву из новой области видимости
    int size = context.getArraySize("numbers");
    assert(size == 3);

    Value element = context.getArrayElement("numbers", 1);
    assert(element.asInt() == 20);

    // Выходим из области видимости
    context.exitScope();

    std::cout << "Array in function context test passed!" << std::endl;
}

int main() {
    try {
        testArrayOperations();
        testArrayInFunction();

        std::cout << "All array tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}