#ifndef VALUE_H
#define VALUE_H

#include <string>
#include <cstdint>
#include <variant>

// Типы значений
enum class ValueType {
    INTEGER,
    FLOAT,
    CHAR,
    POINTER,
    VOID
};

// Значение переменной или выражения
class Value {
public:
    ValueType type;

private:
    union {
        int intValue;
        float floatValue;
        char charValue;
        void* pointerValue;
    };

public:
    // Конструкторы
    Value();
    Value(int value);
    Value(float value);
    Value(char value);
    Value(void* pointer);
    Value(const Value& other);

    // Оператор присваивания
    Value& operator=(const Value& other);

    // Деструктор
    ~Value();

    // Получение значений
    int asInt() const;
    float asFloat() const;
    char asChar() const;
    void* asPointer() const;

    // Проверка истинности значения
    bool isTruthy() const;

    // Преобразование в строку
    std::string toString() const;

    // Операторы сравнения
    friend bool operator==(const Value& lhs, const Value& rhs);
    friend bool operator!=(const Value& lhs, const Value& rhs);
    friend bool operator<(const Value& lhs, const Value& rhs);
    friend bool operator>(const Value& lhs, const Value& rhs);
    friend bool operator<=(const Value& lhs, const Value& rhs);
    friend bool operator>=(const Value& lhs, const Value& rhs);
};

// Арифметические операции
Value operator+(const Value& lhs, const Value& rhs);
Value operator-(const Value& lhs, const Value& rhs);
Value operator*(const Value& lhs, const Value& rhs);
Value operator/(const Value& lhs, const Value& rhs);
Value operator%(const Value& lhs, const Value& rhs);

// Логические операции
Value operator&&(const Value& lhs, const Value& rhs);
Value operator||(const Value& lhs, const Value& rhs);
Value operator!(const Value& val);

// Унарные операции
Value operator+(const Value& val);  // Унарный плюс
Value operator-(const Value& val);  // Унарный минус

#endif // VALUE_H