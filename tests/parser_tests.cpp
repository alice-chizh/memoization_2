#include "../src/parser/Parser.h"
#include "../src/lexer/Lexer.h"
#include <iostream>
#include <cassert>

void testSimpleFunction() {
    std::cout << "Testing simple function parsing..." << std::endl;

    std::string source = "int main() { return 0; }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->functions.size() == 1);
    assert(program->functions[0]->name == "main");
    assert(program->functions[0]->returnType == DataType::INT);

    std::cout << "Simple function parsing test passed!" << std::endl;
}

void testFunctionWithParameters() {
    std::cout << "Testing function with parameters parsing..." << std::endl;

    std::string source = "int add(int a, int b) { return a + b; }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->functions.size() == 1);
    assert(program->functions[0]->name == "add");
    assert(program->functions[0]->returnType == DataType::INT);
    assert(program->functions[0]->parameters.size() == 2);
    assert(program->functions[0]->parameters[0].first == DataType::INT);
    assert(program->functions[0]->parameters[0].second == "a");
    assert(program->functions[0]->parameters[1].first == DataType::INT);
    assert(program->functions[0]->parameters[1].second == "b");

    std::cout << "Function with parameters parsing test passed!" << std::endl;
}

void testVariableDeclaration() {
    std::cout << "Testing variable declaration parsing..." << std::endl;

    std::string source = "int x = 42;";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->globalVariables.size() == 1);
    assert(program->globalVariables[0]->name == "x");
    assert(program->globalVariables[0]->type == DataType::INT);

    std::cout << "Variable declaration parsing test passed!" << std::endl;
}

void testIfStatement() {
    std::cout << "Testing if statement parsing..." << std::endl;

    std::string source = "int main() { if (x > 0) { return 1; } else { return 0; } }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->functions.size() == 1);

    std::cout << "If statement parsing test passed!" << std::endl;
}

void testWhileLoop() {
    std::cout << "Testing while loop parsing..." << std::endl;

    std::string source = "int main() { while (x < 10) { x = x + 1; } }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->functions.size() == 1);

    std::cout << "While loop parsing test passed!" << std::endl;
}

void testMemoExpression() {
    std::cout << "Testing memo expression parsing..." << std::endl;

    std::string source = "int factorial(int n) { if (n <= 1) return 1; return n * memo(factorial(n - 1)); }";
    Lexer lexer(source);
    Parser parser(lexer);

    auto program = parser.parse();

    assert(program->functions.size() == 1);
    assert(program->functions[0]->name == "factorial");

    std::cout << "Memo expression parsing test passed!" << std::endl;
}

int main() {
    try {
        testSimpleFunction();
        testFunctionWithParameters();
        testVariableDeclaration();
        testIfStatement();
        testWhileLoop();
        testMemoExpression();

        std::cout << "All parser tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}