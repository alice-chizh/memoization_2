#include "IncrementalMemoization.h"
#include <iostream>

// Начало отслеживания зависимостей
void IncrementalMemoizationSystem::beginDependencyTracking() {
    currentDependencies.clear();
}

// Окончание отслеживания зависимостей
void IncrementalMemoizationSystem::endDependencyTracking() {
    // Ничего не делаем, зависимости уже записаны
}

// Добавление зависимости
void IncrementalMemoizationSystem::addDependency(const std::string& variableName) {
    currentDependencies.insert({variableName});
}

// Проверка, зависит ли функция от переменной
bool IncrementalMemoizationSystem::hasDependency(const std::string& functionName, const std::string& variableName) const {
    // Проверяем, есть ли функция в кэше
    auto it = memoCache.find(functionName);
    if (it == memoCache.end()) {
        return false;
    }

    // Проверяем каждую запись в кэше функции
    for (const auto& entry : it->second) {
        // Проверяем, есть ли переменная среди зависимостей
        if (entry.second.dependencies.find({variableName}) != entry.second.dependencies.end()) {
            return true;
        }
    }

    return false;
}

// Вызов мемоизированной функции
Value IncrementalMemoizationSystem::callMemoizedFunction(const std::string& functionName,
                                                         const std::vector<Value>& arguments,
                                                         const std::function<Value()>& computation) {
    totalCalls++;

    // Проверяем, есть ли результат в кэше
    auto& functionCache = memoCache[functionName];
    auto it = functionCache.find(arguments);

    if (it != functionCache.end()) {
        // Найден кэшированный результат
        cacheHits++;
        // Проверяем, изменились ли зависимости
        // В упрощенной реализации мы считаем, что зависимости не изменились
        // В реальной системе здесь должна быть проверка актуальности зависимостей
        return it->second.result;
    }


    // Нет кэшированного результата или зависимости изменились
    // Начинаем отслеживание зависимостей
    beginDependencyTracking();

    // Выполняем вычисление
    Value result = computation();

    // Завершаем отслеживание зависимостей
    endDependencyTracking();

    // Сохраняем результат в кэше
    MemoizationEntry entry;
    entry.result = result;
    entry.dependencies = currentDependencies;
    entry.argumentValues = arguments;

    functionCache[arguments] = entry;

    return result;
}

std::pair<int, int> IncrementalMemoizationSystem::getStatistics() const {
    return std::make_pair(totalCalls, cacheHits);
}

void IncrementalMemoizationSystem::resetStatistics() {
    totalCalls = 0;
    cacheHits = 0;
}

// Обновление зависимостей при изменении переменной
void IncrementalMemoizationSystem::onVariableChanged(const std::string& variableName) {
    // Находим все функции, зависящие от измененной переменной
    std::vector<std::string> functionsToInvalidate;

    for (const auto& functionEntry : memoCache) {
        const std::string& functionName = functionEntry.first;
        if (hasDependency(functionName, variableName)) {
            functionsToInvalidate.push_back(functionName);
        }
    }

    // Инвалидируем кэш для функций, зависящих от измененной переменной
    for (const auto& functionName : functionsToInvalidate) {
        // Помечаем все записи кэша как недействительные
        auto& functionCache = memoCache[functionName];
        for (auto& entry : functionCache) {
            // В реальной реализации мы бы пометили запись как недействительную
            // Пока что просто удаляем запись
            // entry.second.isValid = false;
        }
        // Для упрощения реализации удаляем весь кэш функции
        memoCache.erase(functionName);
    }
}

// Получение всех функций, зависящих от переменной
std::set<std::string> IncrementalMemoizationSystem::getDependentFunctions(const std::string& variableName) const {
    std::set<std::string> result;

    for (const auto& functionEntry : memoCache) {
        const std::string& functionName = functionEntry.first;
        if (hasDependency(functionName, variableName)) {
            result.insert(functionName);
        }
    }

    return result;
}
