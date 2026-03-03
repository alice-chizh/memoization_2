#include "../src/interpreter/Interpreter.h"
#include "../src/parser/Parser.h"
#include "../src/lexer/Lexer.h"
#include <iostream>
#include <cassert>

void testSimpleProgram() {
    std::cout << "Testing simple program interpretation..." << std::endl;

    std::string source = "int main() { int x = 42; return 0; }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    GlobalContext globalContext;
    FileLogger logger("interpreter_test.log");
    Interpreter interpreter(globalContext, logger);

    // Просто проверяем, что интерпретация не вызывает исключений
    interpreter.interpret(program.get());

    std::cout << "Simple program interpretation test passed!" << std::endl;
}

void testArithmeticExpression() {
    std::cout << "Testing arithmetic expression interpretation..." << std::endl;

    std::string source = "int main() { int x = 10 + 5 * 2; return 0; }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    GlobalContext globalContext;
    FileLogger logger("interpreter_test.log");
    Interpreter interpreter(globalContext, logger);

    // Просто проверяем, что интерпретация не вызывает исключений
    interpreter.interpret(program.get());

    std::cout << "Arithmetic expression interpretation test passed!" << std::endl;
}

void testFunctionCall() {
    std::cout << "Testing function call interpretation..." << std::endl;

    std::string source = "int add(int a, int b) { return a + b; } int main() { int result = add(3, 4); return 0; }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    GlobalContext globalContext;
    FileLogger logger("interpreter_test.log");
    Interpreter interpreter(globalContext, logger);

    // Просто проверяем, что интерпретация не вызывает исключений
    interpreter.interpret(program.get());

    std::cout << "Function call interpretation test passed!" << std::endl;
}

int main() {
    try {
        testSimpleProgram();
        testArithmeticExpression();
        testFunctionCall();

        std::cout << "All interpreter tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}