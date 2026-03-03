// Тест для проверки работы рекурсивных функций
// Этот пример показывает, как работают рекурсивные функции без мемоизации

int factorial_calls = 0;

// Рекурсивная функция для вычисления факториала
int factorial(int n) {
    factorial_calls = factorial_calls + 1;
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    int n = 5;

    // Сброс счетчика вызовов
    factorial_calls = 0;

    // Вычисляем факториал
    int result = factorial(n);

    // Проверяем результат
    // 5! = 5 * 4 * 3 * 2 * 1 = 120

    return 0;
}