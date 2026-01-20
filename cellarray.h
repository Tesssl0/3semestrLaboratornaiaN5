#ifndef CELLARRAY_H
#define CELLARRAY_H

// Структура, представляющая клетку игрового поля
struct Cell {
    bool mine = false;      // Находится ли мина в клетке
    bool revealed = false;  // Открыта ли клетка
    bool flagged = false;   // Помечена ли клетка флажком
    int neigh = 0;          // Количество мин в соседних клетках
};

// Класс динамического массива для хранения клеток
class CellArray {
private:
    Cell* data;     // Указатель на массив клеток
    int size;       // Текущее количество элементов
    int capacity;   // Вместимость массива

    void resize();  // Увеличение вместимости массива

public:
    CellArray(int initialCapacity = 10);  // Конструктор
    ~CellArray();                         // Деструктор

    // Запрет копирования (правило трех)
    CellArray(const CellArray&) = delete;
    CellArray& operator=(const CellArray&) = delete;

    // Основные методы работы с массивом
    void add(const Cell& value);             // Добавление в конец
    void addAt(int index, const Cell& value); // Вставка по индексу
    Cell get(int index) const;               // Получение элемента
    void remove(int index);                  // Удаление элемента
    void set(int index, const Cell& value);  // Изменение элемента
    int length() const;                      // Получение размера
    void clear();                            // Очистка массива

    // Перегрузка оператора [] для удобного доступа
    Cell& operator[](int index);             // Для изменения
    const Cell& operator[](int index) const; // Для чтения
};

#endif