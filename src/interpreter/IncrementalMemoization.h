#ifndef INCREMENTAL_MEMOIZATION_H
#define INCREMENTAL_MEMOIZATION_H

#include "Value.h"
#include "../parser/AST.h"
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <set>

// Запись о зависимости
struct Dependency {
    std::string variableName;

    bool operator==(const Dependency& other) const {
        return variableName == other.variableName;
    }

    bool operator<(const Dependency& other) const {
        return variableName < other.variableName;
    }
};

// Хешер для Dependency
struct DependencyHasher {
    std::size_t operator()(const Dependency& dep) const {
        return std::hash<std::string>{}(dep.variableName);
    }
};

// Результат мемоизации
struct MemoizationEntry {
    Value result;
    std::set<Dependency> dependencies;
    std::vector<Value> argumentValues; // Значения аргументов при вызове
};

// Инкрементная система мемоизации
class IncrementalMemoizationSystem {
private:
    // Кэш для мемоизированных функций
    std::map<std::string, std::map<std::vector<Value>, MemoizationEntry>> memoCache;

    // Отслеживание зависимостей в текущем контексте
    std::set<Dependency> currentDependencies;

    // Глобальные переменные, от которых зависит текущий расчет
    std::set<std::string> globalDependencies;

    // Счетчики для оценки эффективности
    mutable int totalCalls = 0;
    mutable int cacheHits = 0;

public:
    IncrementalMemoizationSystem() = default;

    // Начало отслеживания зависимостей
    void beginDependencyTracking();

    // Окончание отслеживания зависимостей
    void endDependencyTracking();

    // Добавление зависимости
    void addDependency(const std::string& variableName);

    // Проверка, зависит ли функция от переменной
    bool hasDependency(const std::string& functionName, const std::string& variableName) const;

    // Вызов мемоизированной функции
    Value callMemoizedFunction(const std::string& functionName,
                               const std::vector<Value>& arguments,
                               const std::function<Value()>& computation);

    // Обновление зависимостей при изменении переменной
    void onVariableChanged(const std::string& variableName);

    // Получение всех функций, зависящих от переменной
    std::set<std::string> getDependentFunctions(const std::string& variableName) const;

    // Получение статистики эффективности
    std::pair<int, int> getStatistics() const;

    // Сброс статистики
    void resetStatistics();
};

#endif // INCREMENTAL_MEMOIZATION_H
