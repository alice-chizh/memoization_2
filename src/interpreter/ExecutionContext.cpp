#include "ExecutionContext.h"
#include <stdexcept>

ExecutionContext::ExecutionContext() {
    // Начинаем с глобальной области видимости
    enterScope();
}

void ExecutionContext::enterScope() {
    scopes.emplace_back();
}

void ExecutionContext::exitScope() {
    if (scopes.empty()) {
        throw std::runtime_error("Cannot exit scope: no scopes available");
    }
    scopes.pop_back();
}

void ExecutionContext::declareVariable(const std::string& name, const Value& value) {
    if (scopes.empty()) {
        throw std::runtime_error("Cannot declare variable: no scope available");
    }

    // Объявляем переменную в текущей области видимости
    scopes.back()[name] = value;
}

bool ExecutionContext::hasVariable(const std::string& name) const {
    // Ищем переменную от текущей области видимости к глобальной
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        if (it->find(name) != it->end()) {
            return true;
        }
    }
    return false;
}

Value ExecutionContext::getVariable(const std::string& name) const {
    // Ищем переменную от текущей области видимости к глобальной
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto varIt = it->find(name);
        if (varIt != it->end()) {
            return varIt->second;
        }
    }

    throw std::runtime_error("Variable '" + name + "' is not declared");
}

void ExecutionContext::setVariable(const std::string& name, const Value& value) {
    // Ищем переменную от текущей области видимости к глобальной и устанавливаем значение
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto varIt = it->find(name);
        if (varIt != it->end()) {
            varIt->second = value;
            return;
        }
    }

    throw std::runtime_error("Variable '" + name + "' is not declared");
}

void ExecutionContext::declareArray(const std::string& name, const std::vector<Value>& elements) {
    if (scopes.empty()) {
        throw std::runtime_error("Cannot declare array: no scope available");
    }

    // Для массивов будем хранить специальный маркер в основной переменной
    // и сами элементы в отдельном хранилище
    // В данном случае мы будем использовать указатель на вектор как маркер массива
    Value arrayMarker(reinterpret_cast<void*>(elements.size() + 1)); // Маркер массива
    scopes.back()[name + "_array_marker"] = arrayMarker;

    // Сохраняем элементы массива
    for (size_t i = 0; i < elements.size(); ++i) {
        scopes.back()[name + "_array_" + std::to_string(i)] = elements[i];
    }
}

Value ExecutionContext::getArrayElement(const std::string& name, int index) const {
    // Проверяем, существует ли массив
    std::string markerName = name + "_array_marker";
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto markerIt = it->find(markerName);
        if (markerIt != it->end()) {
            // Найден маркер массива, проверяем индекс
            if (index >= 0) {
                std::string elementName = name + "_array_" + std::to_string(index);
                auto elementIt = it->find(elementName);
                if (elementIt != it->end()) {
                    return elementIt->second;
                }
            }
            throw std::runtime_error("Array index out of bounds: " + name + "[" + std::to_string(index) + "]");
        }
    }

    throw std::runtime_error("Array '" + name + "' is not declared");
}

void ExecutionContext::setArrayElement(const std::string& name, int index, const Value& value) {
    // Проверяем, существует ли массив
    std::string markerName = name + "_array_marker";
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto markerIt = it->find(markerName);
        if (markerIt != it->end()) {
            // Найден маркер массива, устанавливаем значение элемента
            if (index >= 0) {
                std::string elementName = name + "_array_" + std::to_string(index);
                (*it)[elementName] = value;
                return;
            }
            throw std::runtime_error("Array index out of bounds: " + name + "[" + std::to_string(index) + "]");
        }
    }

    throw std::runtime_error("Array '" + name + "' is not declared");
}

int ExecutionContext::getArraySize(const std::string& name) const {
    // Проверяем, существует ли массив
    std::string markerName = name + "_array_marker";
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto markerIt = it->find(markerName);
        if (markerIt != it->end()) {
            // Найден маркер массива, извлекаем размер
            // В нашем случае размер хранится в указателе маркера
            return static_cast<int>(reinterpret_cast<uintptr_t>(markerIt->second.asPointer())) - 1;
        }
    }

    throw std::runtime_error("Array '" + name + "' is not declared");
}

const std::map<std::string, Value>& ExecutionContext::getCurrentScope() const {
    if (scopes.empty()) {
        throw std::runtime_error("No scope available");
    }
    return scopes.back();
}

void GlobalContext::addFunction(const std::string& name, FunctionDeclaration* function) {
    functions[name] = function;
}

FunctionDeclaration* GlobalContext::getFunction(const std::string& name) const {
    auto it = functions.find(name);
    if (it != functions.end()) {
        return it->second;
    }
    return nullptr;
}

bool GlobalContext::hasFunction(const std::string& name) const {
    return functions.find(name) != functions.end();
}