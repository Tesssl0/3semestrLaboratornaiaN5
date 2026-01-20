#include "cellarray.h"
//Реализация динамического массива для хранения клеток игрового поля.
// Конструктор: выделение памяти под массив
CellArray::CellArray(int initialCapacity) {
    capacity = initialCapacity;
    size = 0;
    data = new Cell[capacity];
}

// Деструктор: освобождение памяти
CellArray::~CellArray() {
    delete[] data;
}

// Увеличение вместимости массива в 2 раза
void CellArray::resize() {
    capacity *= 2;
    Cell* newData = new Cell[capacity];
    // Копирование старых данных в новый массив
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;   // Освобождение старого массива
    data = newData;  // Перенаправление указателя
}

// Добавление элемента в конец массива
void CellArray::add(const Cell& value) {
    if (size == capacity) {  // Если массив заполнен
        resize();            // Увеличиваем вместимость
    }
    data[size++] = value;    // Добавляем элемент и увеличиваем размер
}

// Вставка элемента по указанному индексу
void CellArray::addAt(int index, const Cell& value) {
    if (size == capacity) {
        resize();
    }
    // Сдвиг элементов вправо для освобождения места
    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }
    data[index] = value;  // Вставка нового элемента
    size++;               // Увеличение размера
}

// Получение элемента по индексу (возвращает копию)
Cell CellArray::get(int index) const {
    return data[index];
}

// Удаление элемента по индексу
void CellArray::remove(int index) {
    // Сдвиг элементов влево для заполнения пробела
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;  // Уменьшение размера
}

// Установка нового значения элемента по индексу
void CellArray::set(int index, const Cell& value) {
    data[index] = value;
}

// Возвращает текущий размер массива
int CellArray::length() const {
    return size;
}

// Очистка массива (логическая, без освобождения памяти)
void CellArray::clear() {
    size = 0;
}

// Перегрузка оператора [] для доступа с возможностью изменения
Cell& CellArray::operator[](int index) {
    return data[index];
}

// Перегрузка оператора [] для доступа только для чтения
const Cell& CellArray::operator[](int index) const {
    return data[index];
}