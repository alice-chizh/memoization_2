#ifndef STM_MEMOIZATION_H
#define STM_MEMOIZATION_H

#include "Value.h"
#include "../parser/AST.h"
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <mutex>
#include <atomic>

// Интерфейс для систем мемоизации
class MemoizationSystem {
public:
    virtual ~MemoizationSystem() = default;
    virtual Value callMemoizedFunction(const std::string& functionName,
                                       const std::vector<Value>& arguments,
                                       const std::function<Value()>& computation) = 0;
};

// Интерфейс для STM мемоизации
class STMMemoizationSystemInterface {
public:
    virtual ~STMMemoizationSystemInterface() = default;
    virtual Value callMemoizedFunction(const std::string& functionName,
                                       const std::vector<Value>& arguments,
                                       const std::function<Value(int)>& computation) = 0;
};

// Версия данных
using Version = int;

// Информация о версии данных
struct VersionedValue {
    Value value;
    Version version;

    VersionedValue() : value(), version(0) {}
    VersionedValue(const Value& val, Version ver) : value(val), version(ver) {}
};

// Запись о транзакции
struct Transaction {
    std::map<std::string, VersionedValue> reads;
    std::map<std::string, Value> writes;
    int transactionId;

    Transaction() : transactionId(0) {}
    Transaction(int id) : transactionId(id) {}
};

// STM система мемоизации
class STMMemoizationSystem : public STMMemoizationSystemInterface, public MemoizationSystem {
private:
    // Кэш для мемоизированных функций
    std::map<std::string, std::map<std::vector<Value>, Value>> memoCache;

    // Глобальные переменные с версиями
    std::map<std::string, VersionedValue> globalVariables;

    // Мьютекс для синхронизации доступа к данным
    mutable std::mutex dataMutex;

    // Атомарный счетчик для генерации ID транзакций
    std::atomic<int> transactionCounter{0};

    // Активные транзакции
    std::map<int, Transaction> activeTransactions;

    // Счетчики для оценки эффективности
    mutable int totalCalls = 0;
    mutable int cacheHits = 0;

public:
    STMMemoizationSystem() = default;

    // Начало транзакции
    int beginTransaction();

    // Чтение значения в транзакции
    Value read(const std::string& variableName, int transactionId);

    // Запись значения в транзакции
    void write(const std::string& variableName, const Value& value, int transactionId);

    // Коммит транзакции
    bool commitTransaction(int transactionId);

    // Откат транзакции
    void abortTransaction(int transactionId);

    // Вызов мемоизированной функции с STM
    Value callMemoizedFunction(const std::string& functionName,
                               const std::vector<Value>& arguments,
                               const std::function<Value(int)>& computation);

    // Адаптер для совместимости с интерфейсом MemoizationSystem
    Value callMemoizedFunction(const std::string& functionName,
                               const std::vector<Value>& arguments,
                               const std::function<Value()>& computation);

    // Получение значения глобальной переменной
    Value getGlobalVariable(const std::string& variableName) const;

    // Установка значения глобальной переменной
    void setGlobalVariable(const std::string& variableName, const Value& value);

    // Получение статистики эффективности
    std::pair<int, int> getStatistics() const;

    // Сброс статистики
    void resetStatistics();
};

#endif // STM_MEMOIZATION_H