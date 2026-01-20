#ifndef PAIRARRAY_H
#define PAIRARRAY_H

// Структура для хранения пары целых чисел (координаты клетки)
struct IntPair {
    int first;   // Строка (row)
    int second;  // Столбец (column)
};

// Класс динамического массива для хранения пар координат
class PairArray {
private:
    IntPair* data;  // Указатель на массив пар
    int size;       // Текущее количество элементов
    int capacity;   // Вместимость массива

    void resize();  // Увеличение вместимости массива

public:
    PairArray(int initialCapacity = 10);  // Конструктор
    ~PairArray();                         // Деструктор

    // Запрет копирования
    PairArray(const PairArray&) = delete;
    PairArray& operator=(const PairArray&) = delete;

    // Основные методы работы с массивом
    void add(const IntPair& value);             // Добавление в конец
    void addAt(int index, const IntPair& value); // Вставка по индексу
    IntPair get(int index) const;               // Получение элемента
    void remove(int index);                     // Удаление элемента
    void set(int index, const IntPair& value);  // Изменение элемента
    int length() const;                         // Получение размера
    void clear();                               // Очистка массива
};

#endif