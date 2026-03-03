#include "STMMemoization.h"
#include <iostream>
#include <algorithm>

// Начало транзакции
int STMMemoizationSystem::beginTransaction() {
    dataMutex.lock();
    int transactionId = ++transactionCounter;
    activeTransactions[transactionId] = Transaction(transactionId);
    dataMutex.unlock();
    return transactionId;
}

// Чтение значения в транзакции
Value STMMemoizationSystem::read(const std::string& variableName, int transactionId) {
    dataMutex.lock();

    // Проверяем, есть ли активная транзакция
    auto it = activeTransactions.find(transactionId);
    if (it == activeTransactions.end()) {
        // Нет активной транзакции, возвращаем глобальное значение
        auto globalIt = globalVariables.find(variableName);
        if (globalIt != globalVariables.end()) {
            Value result = globalIt->second.value;
            dataMutex.unlock();
            return result;
        }
        dataMutex.unlock();
        return Value(); // Возвращаем значение по умолчанию
    }

    Transaction& transaction = it->second;

    // Проверяем, есть ли запись в транзакции
    auto writeIt = transaction.writes.find(variableName);
    if (writeIt != transaction.writes.end()) {
        // Возвращаем значение из записи транзакции
        Value result = writeIt->second;
        dataMutex.unlock();
        return result;
    }

    // Проверяем, есть ли чтение в транзакции
    auto readIt = transaction.reads.find(variableName);
    if (readIt != transaction.reads.end()) {
        // Возвращаем значение из чтения транзакции
        Value result = readIt->second.value;
        dataMutex.unlock();
        return result;
    }

    // Читаем значение из глобальных переменных
    auto globalIt = globalVariables.find(variableName);
    VersionedValue versionedValue = (globalIt != globalVariables.end()) ? globalIt->second : VersionedValue();

    // Сохраняем значение в чтениях транзакции
    transaction.reads[variableName] = versionedValue;

    dataMutex.unlock();
    return versionedValue.value;
}

// Запись значения в транзакции
void STMMemoizationSystem::write(const std::string& variableName, const Value& value, int transactionId) {
    dataMutex.lock();

    // Проверяем, есть ли активная транзакция
    auto it = activeTransactions.find(transactionId);
    if (it == activeTransactions.end()) {
        // Нет активной транзакции, записываем в глобальные переменные
        globalVariables[variableName] = VersionedValue(value, 0);
        dataMutex.unlock();
        return;
    }

    // Записываем значение в транзакцию
    Transaction& transaction = it->second;
    transaction.writes[variableName] = value;

    dataMutex.unlock();
}

// Коммит транзакции
bool STMMemoizationSystem::commitTransaction(int transactionId) {
    dataMutex.lock();

    // Проверяем, есть ли активная транзакция
    auto it = activeTransactions.find(transactionId);
    if (it == activeTransactions.end()) {
        dataMutex.unlock();
        return false;
    }

    Transaction& transaction = it->second;

    // Проверяем конфликты с другими транзакциями
    // Сравниваем версии данных, которые мы читали, с текущими версиями
    for (const auto& read : transaction.reads) {
        auto globalIt = globalVariables.find(read.first);
        if (globalIt != globalVariables.end()) {
            // Если версия изменилась, значит был конфликт
            if (globalIt->second.version > read.second.version) {
                // Обнаружен конфликт
                dataMutex.unlock();
                return false;
            }
        }
    }

    // Применяем изменения
    for (const auto& write : transaction.writes) {
        // Увеличиваем версию при записи
        auto it = globalVariables.find(write.first);
        Version newVersion = (it != globalVariables.end()) ? it->second.version + 1 : 1;
        globalVariables[write.first] = VersionedValue(write.second, newVersion);
    }



    // Удаляем транзакцию из активных
    activeTransactions.erase(it);

    dataMutex.unlock();
    return true;
}

// Откат транзакции
void STMMemoizationSystem::abortTransaction(int transactionId) {
    dataMutex.lock();

    // Удаляем транзакцию из активных
    activeTransactions.erase(transactionId);

    dataMutex.unlock();
}

// Вызов мемоизированной функции с STM
Value STMMemoizationSystem::callMemoizedFunction(const std::string& functionName,
                                                 const std::vector<Value>& arguments,
                                                 const std::function<Value(int)>& computation) {
    totalCalls++;

    // Проверяем, есть ли результат в кэше
    dataMutex.lock();
    auto& functionCache = memoCache[functionName];
    auto it = functionCache.find(arguments);
    dataMutex.unlock();

    if (it != functionCache.end()) {
        // Найден кэшированный результат
        cacheHits++;
        return it->second;
    }

    // Нет кэшированного результата
    // Начинаем транзакцию
    int transactionId = beginTransaction();

    // Выполняем вычисление в транзакции
    Value result = computation(transactionId);

    // Коммитим транзакцию
    if (commitTransaction(transactionId)) {
        // Сохраняем результат в кэше
        dataMutex.lock();
        functionCache[arguments] = result;
        dataMutex.unlock();
        return result;
    } else {
        // Откатываем транзакцию
        abortTransaction(transactionId);
        // Повторяем вычисление без кэширования
        int newTransactionId = beginTransaction();
        Value newResult = computation(newTransactionId);
        commitTransaction(newTransactionId);
        return newResult;
    }
}

// Получение значения глобальной переменной
Value STMMemoizationSystem::getGlobalVariable(const std::string& variableName) const {
    dataMutex.lock();
    auto it = globalVariables.find(variableName);
    if (it != globalVariables.end()) {
        Value result = it->second.value;
        dataMutex.unlock();
        return result;
    }
    dataMutex.unlock();
    return Value(); // Возвращаем значение по умолчанию
}

// Установка значения глобальной переменной
void STMMemoizationSystem::setGlobalVariable(const std::string& variableName, const Value& value) {
    dataMutex.lock();
    globalVariables[variableName] = VersionedValue(value, 0);
    dataMutex.unlock();
}

// Адаптер для совместимости с интерфейсом MemoizationSystem
Value STMMemoizationSystem::callMemoizedFunction(const std::string& functionName,
                                                 const std::vector<Value>& arguments,
                                                 const std::function<Value()>& computation) {
    // Адаптируем функцию без параметров к функции с параметром транзакции
    std::function<Value(int)> adaptedComputation = [computation](int transactionId) -> Value {
        return computation();
    };

    return callMemoizedFunction(functionName, arguments, adaptedComputation);
}

// Получение статистики эффективности
std::pair<int, int> STMMemoizationSystem::getStatistics() const {
    return std::make_pair(totalCalls, cacheHits);
}

// Сброс статистики
void STMMemoizationSystem::resetStatistics() {
    totalCalls = 0;
    cacheHits = 0;
}