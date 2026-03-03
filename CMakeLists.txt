cmake_minimum_required(VERSION 3.28)
project(kursach_memoization_2026)

set(CMAKE_CXX_STANDARD 17)

add_executable(kursach_memoization_2026 src/main.cpp
        src/interpreter/IncrementalMemoization.cpp
        src/interpreter/ExecutionContext.cpp
        src/interpreter/Interpreter.cpp
        src/interpreter/Logger.cpp
        src/interpreter/STMMemoization.cpp
        src/interpreter/Value.cpp
        src/lexer/Lexer.cpp
        src/lexer/Token.cpp
        src/parser/AST.cpp
        src/parser/Parser.cpp)
