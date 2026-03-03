// Пример использования инкрементной мемоизации
// Функция с побочными эффектами, использующая инкрементную мемоизацию

int global_counter = 0;

// Мемоизированная функция с побочными эффектами
// В реальном интерпретаторе эта функция будет помечена как мемоизированная
memo int expensive_computation(int x) {
    global_counter = global_counter + 1;
    return x * x + 2 * x + 1;
}

int main() {
    int result1 = expensive_computation(5);
    int result2 = expensive_computation(5);  // Должна использовать кэш
    int result3 = expensive_computation(3);

    // Выводим результаты и значение глобального счетчика
    // чтобы показать, что мемоизация работает правильно
    return 0;
}