#ifndef MINESWEEPER_SFML_H
#define MINESWEEPER_SFML_H

#include "cellarray.h"
#include "pairarray.h"
#include <random>

// Основной класс игры "Сапер"
class MinesweeperSFML {
private:
    int rows, cols, minesTotal;  // Размеры поля и количество мин
    bool firstMove = true;       // Флаг первого хода
    bool gameOver = false;       // Флаг окончания игры
    bool win = false;            // Флаг победы
    int revealedCount = 0;       // Количество открытых клеток
    int flaggedCount = 0;        // Количество установленных флажков

    CellArray grid;              // Игровое поле (массив клеток)
    std::mt19937 rng;            // Генератор случайных чисел

    // Проверка корректности координат
    bool valid(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    // Вспомогательные методы
    void placeMines(int sr, int sc);    // Размещение мин
    void calculateNeighbors();          // Расчет соседей для каждой клетки
    void floodReveal(int r, int c);     // Рекурсивное открытие пустых клеток
    void checkWin();                    // Проверка условия победы
    void shuffleArray(PairArray& arr);  // Перемешивание массива
    void autoRevealAround(int r, int c);  // Автоматическое открытие соседних клеток

public:
    void revealAllMines();              // Открытие всех мин при проигрыше
    MinesweeperSFML(int r, int c, int m);  // Конструктор
    int getFlaggedCount() const;           // Получение количества флажков

    // Разрешение перемещения (правило пяти)
    MinesweeperSFML(MinesweeperSFML&&) noexcept = default;
    MinesweeperSFML& operator=(MinesweeperSFML&&) noexcept = default;

    // Запрет копирования
    MinesweeperSFML(const MinesweeperSFML&) = delete;
    MinesweeperSFML& operator=(const MinesweeperSFML&) = delete;

    // Основные методы игры
    void reset(int r, int c, int m);  // Сброс игры с новыми параметрами
    void reveal(int r, int c);        // Открытие клетки
    void toggleFlag(int r, int c);    // Установка/снятие флажка

    // Геттеры для графического интерфейса
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    int getMines() const { return minesTotal; }
    bool isGameOver() const { return gameOver; }
    bool isWin() const { return win; }

    // Доступ к клеткам через оператор []
    const Cell& getCell(int r, int c) const {
        return grid[r * cols + c];
    }

    // Алиасы для совместимости с существующим кодом
    bool cellIsOpen(int r, int c) const { return grid[r * cols + c].revealed; }
    bool cellIsMine(int r, int c) const { return grid[r * cols + c].mine; }
    bool cellIsFlag(int r, int c) const { return grid[r * cols + c].flagged; }
    int cellCount(int r, int c) const { return grid[r * cols + c].neigh; }

};

#endif