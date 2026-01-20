#include "pairarray.h"
// Динамический массив для хранения пар координат (row, column).
// Конструктор: выделение памяти под массив пар
PairArray::PairArray(int initialCapacity) {
    capacity = initialCapacity;
    size = 0;
    data = new IntPair[capacity];
}

// Деструктор: освобождение памяти
PairArray::~PairArray() {
    delete[] data;
}

// Увеличение вместимости массива в 2 раза
void PairArray::resize() {
    capacity *= 2;
    IntPair* newData = new IntPair[capacity];
    // Копирование старых данных в новый массив
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;   // Освобождение старого массива
    data = newData;  // Перенаправление указателя
}

// Добавление пары в конец массива
void PairArray::add(const IntPair& value) {
    if (size == capacity) {  // Если массив заполнен
        resize();            // Увеличиваем вместимость
    }
    data[size++] = value;    // Добавляем элемент и увеличиваем размер
}

// Вставка пары по указанному индексу
void PairArray::addAt(int index, const IntPair& value) {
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

// Получение пары по индексу (возвращает копию)
IntPair PairArray::get(int index) const {
    return data[index];
}

// Удаление пары по индексу
void PairArray::remove(int index) {
    // Сдвиг элементов влево для заполнения пробела
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;  // Уменьшение размера
}

// Установка нового значения пары по индексу
void PairArray::set(int index, const IntPair& value) {
    data[index] = value;
}

// Возвращает текущий размер массива
int PairArray::length() const {
    return size;
}

// Очистка массива (логическая, без освобождения памяти)
void PairArray::clear() {
    size = 0;
}