// Расширенная демонстрация работы мемоизации
// Этот пример показывает эффективность мемоизации для сложных вычислений

int computation_count = 0;

// Функция для имитации сложного вычисления
int complex_calculation(int x, int y) {
    computation_count = computation_count + 1;

    // Имитация сложного вычисления
    int result = 0;
    int i = 0;
    while (i < 1000) {
        result = result + x * y + i;
        i = i + 1;
    }

    return result;
}

// Функция, которая использует результаты сложных вычислений
int process_data(int a, int b, int c) {
    // Без мемоизации эти вычисления будут выполняться каждый раз
    int calc1 = complex_calculation(a, b);
    int calc2 = complex_calculation(b, c);
    int calc3 = complex_calculation(a, c);

    // Используем результаты вычислений
    return calc1 + calc2 + calc3;
}

int main() {
    int x = 5;
    int y = 10;
    int z = 15;

    // Сброс счетчика вычислений
    computation_count = 0;

    // Выполняем вычисления несколько раз
    int result1 = process_data(x, y, z);
    int result2 = process_data(x, y, z);
    int result3 = process_data(x, y, z);

    // Без мемизации будет 9 вызовов complex_calculation (3 вычисления × 3 вызова)
    // С мемоизацией будет только 3 вызова

    return 0;
}