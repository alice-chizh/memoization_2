#include "interpreter/Interpreter.h"
#include "interpreter/Logger.h"
#include "interpreter/IncrementalMemoization.h"
#include "interpreter/STMMemoization.h"
#include "parser/Parser.h"
#include "lexer/Lexer.h"
#include <iostream>
#include <fstream>
#include <memory>

void interpretFile(const std::string& filename) {
    // Создаем логгер
    FileLogger logger("interpreter.log", LogLevel::INFO);

    // Создаем системы мемоизации
    IncrementalMemoizationSystem incrementalMemoizer;
    STMMemoizationSystem stmMemoizer;

    // Создаем глобальный контекст
    GlobalContext globalContext;

    // Читаем файл с исходным кодом
    std::ifstream file(filename);
    if (!file.is_open()) {
        logger.log(LogLevel::ERROR, "Не удалось открыть файл: " + filename);
        return;
    }

    std::string source((std::istreambuf_iterator<char>(file)),
                       std::istreambuf_iterator<char>());
    file.close();

    try {
        // Создаем лексер и парсер
        Lexer lexer(source);
        Parser parser(lexer);

        // Парсим программу
        std::unique_ptr<Program> program = parser.parse();

        // Создаем интерпретатор
        Interpreter interpreter(globalContext, logger, &incrementalMemoizer, &stmMemoizer);

        // Интерпретируем программу
        interpreter.interpret(program.get());

        logger.log(LogLevel::INFO, "Программа успешно выполнена");

        // Выводим статистику эффективности мемоизации
        auto incrementalStats = incrementalMemoizer.getStatistics();
        auto stmStats = stmMemoizer.getStatistics();

        logger.log(LogLevel::INFO, "=== Статистика эффективности мемоизации ===");
        logger.log(LogLevel::INFO, "Инкрементальная мемоизация:");
        logger.log(LogLevel::INFO, "  Количество вызовов: " + std::to_string(incrementalStats.first));
        logger.log(LogLevel::INFO, "  Количество кэшированных результатов: " + std::to_string(incrementalStats.second));
        logger.log(LogLevel::INFO, "  Процент кэшированных вызовов: " +
                                   std::to_string(incrementalStats.first > 0 ?
                                                  (incrementalStats.second * 100.0 / incrementalStats.first) : 0.0) + "%");

        logger.log(LogLevel::INFO, "STM мемоизация:");
        logger.log(LogLevel::INFO, "  Количество вызовов: " + std::to_string(stmStats.first));
        logger.log(LogLevel::INFO, "  Количество кэшированных результатов: " + std::to_string(stmStats.second));
        logger.log(LogLevel::INFO, "  Процент кэшированных вызовов: " +
                                   std::to_string(stmStats.first > 0 ?
                                                  (stmStats.second * 100.0 / stmStats.first) : 0.0) + "%");
        logger.log(LogLevel::INFO, "==========================================");
    } catch (const std::exception& e) {
        logger.log(LogLevel::ERROR, "Ошибка при выполнении программы: " + std::string(e.what()));
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Использование: " << argv[0] << " <файл_с_исходным_кодом>" << std::endl;
        return 1;
    }

    interpretFile(argv[1]);

    return 0;
}