# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread
INCLUDES = -Isrc
LIBS = -lpthread

# Директории
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Создание директорий
DIRECTORIES = $(BUILD_DIR) $(BIN_DIR) $(BUILD_DIR)/lexer $(BUILD_DIR)/parser $(BUILD_DIR)/interpreter $(BUILD_DIR)/tests

# Цели по умолчанию
.PHONY: all clean lexer_tests parser_tests test_interpreter test_incremental_memo test_stm_memo array_tests memoization_tests

all: $(DIRECTORIES) lexer_tests parser_tests test_interpreter test_incremental_memo test_stm_memo array_tests memoization_tests interpreter

# Создание директорий
$(DIRECTORIES):
	mkdir -p $@

# Компиляция лексера
$(BUILD_DIR)/lexer/Token.o: $(SRC_DIR)/lexer/Token.cpp $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/lexer/Lexer.o: $(SRC_DIR)/lexer/Lexer.cpp $(SRC_DIR)/lexer/Lexer.h $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция парсера
$(BUILD_DIR)/parser/AST.o: $(SRC_DIR)/parser/AST.cpp $(SRC_DIR)/parser/AST.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/parser/Parser.o: $(SRC_DIR)/parser/Parser.cpp $(SRC_DIR)/parser/Parser.h $(SRC_DIR)/parser/AST.h $(SRC_DIR)/lexer/Lexer.h $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция интерпретатора
$(BUILD_DIR)/interpreter/Value.o: $(SRC_DIR)/interpreter/Value.cpp $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/interpreter/ExecutionContext.o: $(SRC_DIR)/interpreter/ExecutionContext.cpp $(SRC_DIR)/interpreter/ExecutionContext.h $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/interpreter/IncrementalMemoization.o: $(SRC_DIR)/interpreter/IncrementalMemoization.cpp $(SRC_DIR)/interpreter/IncrementalMemoization.h $(SRC_DIR)/interpreter/Value.h $(SRC_DIR)/parser/AST.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/interpreter/STMMemoization.o: $(SRC_DIR)/interpreter/STMMemoization.cpp $(SRC_DIR)/interpreter/STMMemoization.h $(SRC_DIR)/interpreter/Value.h $(SRC_DIR)/parser/AST.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/interpreter/Logger.o: $(SRC_DIR)/interpreter/Logger.cpp $(SRC_DIR)/interpreter/Logger.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/interpreter/Interpreter.o: $(SRC_DIR)/interpreter/Interpreter.cpp $(SRC_DIR)/interpreter/Interpreter.h $(SRC_DIR)/interpreter/Value.h $(SRC_DIR)/interpreter/ExecutionContext.h $(SRC_DIR)/parser/AST.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов лексера
$(BUILD_DIR)/tests/lexer_tests.o: tests/lexer_tests.cpp $(SRC_DIR)/lexer/Lexer.h $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов парсера
$(BUILD_DIR)/tests/parser_tests.o: tests/parser_tests.cpp $(SRC_DIR)/parser/Parser.h $(SRC_DIR)/parser/AST.h $(SRC_DIR)/lexer/Lexer.h $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов интерпретатора
$(BUILD_DIR)/tests/interpreter_tests.o: tests/interpreter_tests.cpp $(SRC_DIR)/interpreter/Interpreter.h $(SRC_DIR)/interpreter/Value.h $(SRC_DIR)/interpreter/ExecutionContext.h $(SRC_DIR)/parser/Parser.h $(SRC_DIR)/parser/AST.h $(SRC_DIR)/lexer/Lexer.h $(SRC_DIR)/lexer/Token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов инкрементной мемоизации
$(BUILD_DIR)/tests/incremental_memo_tests.o: tests/incremental_memo_tests.cpp $(SRC_DIR)/interpreter/IncrementalMemoization.h $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов STM мемоизации
$(BUILD_DIR)/tests/stm_memo_tests.o: tests/stm_memo_tests.cpp $(SRC_DIR)/interpreter/STMMemoization.h $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов массивов
$(BUILD_DIR)/tests/array_tests.o: tests/array_tests.cpp $(SRC_DIR)/interpreter/ExecutionContext.h $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция тестов мемоизации
$(BUILD_DIR)/tests/memoization_tests.o: tests/memoization_tests.cpp $(SRC_DIR)/interpreter/IncrementalMemoization.h $(SRC_DIR)/interpreter/STMMemoization.h $(SRC_DIR)/interpreter/Value.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Линковка тестов лексера
lexer_tests: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/tests/lexer_tests.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/tests/lexer_tests.o $(LIBS) -o $(BIN_DIR)/lexer_tests

# Линковка тестов парсера
parser_tests: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/tests/parser_tests.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/tests/parser_tests.o $(LIBS) -o $(BIN_DIR)/parser_tests

# Линковка тестов интерпретатора
test_interpreter: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/interpreter/Interpreter.o $(BUILD_DIR)/tests/interpreter_tests.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/interpreter/Interpreter.o $(BUILD_DIR)/tests/interpreter_tests.o $(LIBS) -o $(BIN_DIR)/test_interpreter

# Линковка тестов инкрементной мемоизации
test_incremental_memo: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/tests/incremental_memo_tests.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/tests/incremental_memo_tests.o $(LIBS) -o $(BIN_DIR)/test_incremental_memo

# Линковка тестов STM мемоизации
test_stm_memo: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/tests/stm_memo_tests.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/tests/stm_memo_tests.o $(LIBS) -o $(BIN_DIR)/test_stm_memo

# Линковка тестов массивов
array_tests: $(DIRECTORIES) $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/tests/array_tests.o
	$(CXX) $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/tests/array_tests.o $(LIBS) -o $(BIN_DIR)/array_tests

# Линковка тестов мемоизации
memoization_tests: $(DIRECTORIES) $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/tests/memoization_tests.o
	$(CXX) $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/tests/memoization_tests.o $(LIBS) -o $(BIN_DIR)/memoization_tests

# Линковка основного исполняемого файла интерпретатора
interpreter: $(DIRECTORIES) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/interpreter/Interpreter.o $(BUILD_DIR)/main.o
	$(CXX) $(BUILD_DIR)/lexer/Token.o $(BUILD_DIR)/lexer/Lexer.o $(BUILD_DIR)/parser/AST.o $(BUILD_DIR)/parser/Parser.o $(BUILD_DIR)/interpreter/Value.o $(BUILD_DIR)/interpreter/ExecutionContext.o $(BUILD_DIR)/interpreter/IncrementalMemoization.o $(BUILD_DIR)/interpreter/STMMemoization.o $(BUILD_DIR)/interpreter/Logger.o $(BUILD_DIR)/interpreter/Interpreter.o $(BUILD_DIR)/main.o $(LIBS) -o $(BIN_DIR)/interpreter

# Компиляция основного файла
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp $(SRC_DIR)/interpreter/Interpreter.h $(SRC_DIR)/interpreter/Logger.h $(SRC_DIR)/interpreter/IncrementalMemoization.h $(SRC_DIR)/interpreter/STMMemoization.h $(SRC_DIR)/parser/Parser.h $(SRC_DIR)/lexer/Lexer.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Очистка
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Запуск тестов лексера
test-lexer: lexer_tests
	./$(BIN_DIR)/lexer_tests

# Запуск тестов парсера
test-parser: parser_tests
	./$(BIN_DIR)/parser_tests

# Запуск тестов STM мемоизации
test-stm-memo: test_stm_memo
	./$(BIN_DIR)/test_stm_memo

# Запуск тестов инкрементной мемоизации
test-incremental-memo: test_incremental_memo
	./$(BIN_DIR)/test_incremental_memo

# Запуск тестов интерпретатора
test-interpreter: test_interpreter
	./$(BIN_DIR)/test_interpreter

# Запуск тестов массивов
test-array: array_tests
	./$(BIN_DIR)/array_tests

# Запуск тестов мемоизации
test-memoization: memoization_tests
	./$(BIN_DIR)/memoization_tests