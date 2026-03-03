#include "Value.h"
#include <stdexcept>
#include <sstream>
#include <cmath>

// Конструкторы
Value::Value() : type(ValueType::VOID) {
    intValue = 0;
}

Value::Value(int value) : type(ValueType::INTEGER) {
    intValue = value;
}

Value::Value(float value) : type(ValueType::FLOAT) {
    floatValue = value;
}

Value::Value(char value) : type(ValueType::CHAR) {
    charValue = value;
}

Value::Value(void* pointer) : type(ValueType::POINTER) {
    pointerValue = pointer;
}

Value::Value(const Value& other) : type(other.type) {
    switch (type) {
        case ValueType::INTEGER:
            intValue = other.intValue;
            break;
        case ValueType::FLOAT:
            floatValue = other.floatValue;
            break;
        case ValueType::CHAR:
            charValue = other.charValue;
            break;
        case ValueType::POINTER:
            pointerValue = other.pointerValue;
            break;
        case ValueType::VOID:
            intValue = 0;
            break;
    }
}

// Оператор присваивания
Value& Value::operator=(const Value& other) {
    if (this != &other) {
        type = other.type;
        switch (type) {
            case ValueType::INTEGER:
                intValue = other.intValue;
                break;
            case ValueType::FLOAT:
                floatValue = other.floatValue;
                break;
            case ValueType::CHAR:
                charValue = other.charValue;
                break;
            case ValueType::POINTER:
                pointerValue = other.pointerValue;
                break;
            case ValueType::VOID:
                intValue = 0;
                break;
        }
    }
    return *this;
}

// Деструктор
Value::~Value() {
    // Ничего не нужно освобождать
}

// Получение значений
int Value::asInt() const {
    switch (type) {
        case ValueType::INTEGER:
            return intValue;
        case ValueType::FLOAT:
            return static_cast<int>(floatValue);
        case ValueType::CHAR:
            return static_cast<int>(charValue);
        case ValueType::POINTER:
            return static_cast<int>(reinterpret_cast<uintptr_t>(pointerValue));
        case ValueType::VOID:
            return 0;
    }
    return 0;
}

float Value::asFloat() const {
    switch (type) {
        case ValueType::INTEGER:
            return static_cast<float>(intValue);
        case ValueType::FLOAT:
            return floatValue;
        case ValueType::CHAR:
            return static_cast<float>(charValue);
        case ValueType::POINTER:
            return static_cast<float>(static_cast<int>(reinterpret_cast<uintptr_t>(pointerValue)));
        case ValueType::VOID:
            return 0.0f;
    }
    return 0.0f;
}

char Value::asChar() const {
    switch (type) {
        case ValueType::INTEGER:
            return static_cast<char>(intValue);
        case ValueType::FLOAT:
            return static_cast<char>(floatValue);
        case ValueType::CHAR:
            return charValue;
        case ValueType::POINTER:
            return static_cast<char>(static_cast<int>(reinterpret_cast<uintptr_t>(pointerValue)));
        case ValueType::VOID:
            return '\0';
    }
    return '\0';
}

void* Value::asPointer() const {
    switch (type) {
        case ValueType::INTEGER:
            return reinterpret_cast<void*>(intValue);
        case ValueType::FLOAT:
            return reinterpret_cast<void*>(static_cast<int>(floatValue));
        case ValueType::CHAR:
            return reinterpret_cast<void*>(static_cast<int>(charValue));
        case ValueType::POINTER:
            return pointerValue;
        case ValueType::VOID:
            return nullptr;
    }
    return nullptr;
}

// Проверка истинности значения
bool Value::isTruthy() const {
    switch (type) {
        case ValueType::INTEGER:
            return intValue != 0;
        case ValueType::FLOAT:
            return floatValue != 0.0f;
        case ValueType::CHAR:
            return charValue != '\0';
        case ValueType::POINTER:
            return pointerValue != nullptr;
        case ValueType::VOID:
            return false;
    }
    return false;
}

// Преобразование в строку
std::string Value::toString() const {
    std::stringstream ss;
    switch (type) {
        case ValueType::INTEGER:
            ss << intValue;
            break;
        case ValueType::FLOAT:
            ss << floatValue;
            break;
        case ValueType::CHAR:
            ss << "'" << charValue << "'";
            break;
        case ValueType::POINTER:
            ss << pointerValue;
            break;
        case ValueType::VOID:
            ss << "void";
            break;
    }
    return ss.str();
}

// Операторы сравнения
bool operator==(const Value& lhs, const Value& rhs) {
    // Для разных типов преобразуем к числовым значениям
    if (lhs.type != rhs.type) {
        return lhs.asInt() == rhs.asInt();
    }

    switch (lhs.type) {
        case ValueType::INTEGER:
            return lhs.intValue == rhs.intValue;
        case ValueType::FLOAT:
            return lhs.floatValue == rhs.floatValue;
        case ValueType::CHAR:
            return lhs.charValue == rhs.charValue;
        case ValueType::POINTER:
            return lhs.pointerValue == rhs.pointerValue;
        case ValueType::VOID:
            return true;
    }
    return false;
}

bool operator!=(const Value& lhs, const Value& rhs) {
    return !(lhs == rhs);
}

bool operator<(const Value& lhs, const Value& rhs) {
    // Для разных типов преобразуем к числовым значениям
    if (lhs.type != rhs.type) {
        return lhs.asInt() < rhs.asInt();
    }

    switch (lhs.type) {
        case ValueType::INTEGER:
            return lhs.intValue < rhs.intValue;
        case ValueType::FLOAT:
            return lhs.floatValue < rhs.floatValue;
        case ValueType::CHAR:
            return lhs.charValue < rhs.charValue;
        case ValueType::POINTER:
            return lhs.pointerValue < rhs.pointerValue;
        case ValueType::VOID:
            return false;
    }
    return false;
}

bool operator>(const Value& lhs, const Value& rhs) {
    return rhs < lhs;
}

bool operator<=(const Value& lhs, const Value& rhs) {
    return !(rhs < lhs);
}

bool operator>=(const Value& lhs, const Value& rhs) {
    return !(lhs < rhs);
}

// Арифметические операции
Value operator+(const Value& lhs, const Value& rhs) {
    // Если хотя бы один float, то результат float
    if (lhs.type == ValueType::FLOAT || rhs.type == ValueType::FLOAT) {
        return Value(lhs.asFloat() + rhs.asFloat());
    }
    // Иначе целочисленная арифметика
    return Value(lhs.asInt() + rhs.asInt());
}

Value operator-(const Value& lhs, const Value& rhs) {
    // Если хотя бы один float, то результат float
    if (lhs.type == ValueType::FLOAT || rhs.type == ValueType::FLOAT) {
        return Value(lhs.asFloat() - rhs.asFloat());
    }
    // Иначе целочисленная арифметика
    return Value(lhs.asInt() - rhs.asInt());
}

Value operator*(const Value& lhs, const Value& rhs) {
    // Если хотя бы один float, то результат float
    if (lhs.type == ValueType::FLOAT || rhs.type == ValueType::FLOAT) {
        return Value(lhs.asFloat() * rhs.asFloat());
    }
    // Иначе целочисленная арифметика
    return Value(lhs.asInt() * rhs.asInt());
}

Value operator/(const Value& lhs, const Value& rhs) {
    // Если хотя бы один float, то результат float
    if (lhs.type == ValueType::FLOAT || rhs.type == ValueType::FLOAT) {
        if (rhs.asFloat() == 0.0f) {
            throw std::runtime_error("Division by zero");
        }
        return Value(lhs.asFloat() / rhs.asFloat());
    }
    // Иначе целочисленная арифметика
    if (rhs.asInt() == 0) {
        throw std::runtime_error("Division by zero");
    }
    return Value(lhs.asInt() / rhs.asInt());
}

Value operator%(const Value& lhs, const Value& rhs) {
    // Остаток только для целых чисел
    if (rhs.asInt() == 0) {
        throw std::runtime_error("Division by zero");
    }
    return Value(lhs.asInt() % rhs.asInt());
}

// Логические операции
Value operator&&(const Value& lhs, const Value& rhs) {
    return Value(static_cast<int>(lhs.isTruthy() && rhs.isTruthy()));
}

Value operator||(const Value& lhs, const Value& rhs) {
    return Value(static_cast<int>(lhs.isTruthy() || rhs.isTruthy()));
}

Value operator!(const Value& val) {
    return Value(static_cast<int>(!val.isTruthy()));
}

// Унарные операции
Value operator+(const Value& val) {
    // Унарный плюс ничего не меняет
    return val;
}

Value operator-(const Value& val) {
    // Унарный минус меняет знак
    if (val.type == ValueType::FLOAT) {
        return Value(-val.asFloat());
    }
    return Value(-val.asInt());
}
