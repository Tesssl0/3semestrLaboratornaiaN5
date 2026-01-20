#include "minesweeper_sfml.h"
#include <algorithm>
#include <cstdlib>
// Ядро игры логика работы 
// Конструктор: инициализация игры
MinesweeperSFML::MinesweeperSFML(int r, int c, int m)
    : rows(r), cols(c), minesTotal(m), grid(r* c), rng(std::random_device{}()) {
    reset(r, c, m);
}

// Сброс игры с новыми параметрами
void MinesweeperSFML::reset(int r, int c, int m) {
    rows = r;
    cols = c;
    minesTotal = m;
    firstMove = true;     // Первый ход еще не сделан
    gameOver = false;     // Игра активна
    win = false;          // Победа не достигнута
    revealedCount = 0;    // Нет открытых клеток
    flaggedCount = 0;     // Нет флажков

    // Очистка и заполнение поля пустыми клетками
    for (int i = 0; i < rows * cols; i++) {
        Cell emptyCell;
        grid[i] = emptyCell;
    }
}

// Получение количества установленных флажков
int MinesweeperSFML::getFlaggedCount() const {
    return flaggedCount;
}

// Алгоритм Фишера-Йетса для перемешивания массива
void MinesweeperSFML::shuffleArray(PairArray& arr) {
    for (int i = arr.length() - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        IntPair temp = arr.get(i);
        arr.set(i, arr.get(j));
        arr.set(j, temp);
    }
}

// Размещение мин на поле после первого хода
void MinesweeperSFML::placeMines(int sr, int sc) {
    // Создание списка всех клеток, кроме соседних с первой
    PairArray candidates(rows * cols);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Исключаем клетки в радиусе 1 от первого хода (правило безопасности)
            if (!(std::abs(r - sr) <= 1 && std::abs(c - sc) <= 1)) {
                IntPair pos = { r, c };
                candidates.add(pos);
            }
        }
    }

    // Перемешиваем кандидатов
    shuffleArray(candidates);

    // Размещаем мины
    int minesToPlace = std::min(candidates.length(), minesTotal);
    for (int i = 0; i < minesToPlace; ++i) {
        IntPair pos = candidates.get(i);
        int idx = pos.first * cols + pos.second;
        grid[idx].mine = true;
    }
}

// Расчет количества мин в соседних клетках для каждой клетки
void MinesweeperSFML::calculateNeighbors() {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int idx = r * cols + c;
            if (grid[idx].mine) continue;  // Пропускаем клетки с минами

            int cnt = 0;
            // Проверяем все 8 соседних клеток
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if ((dr != 0 || dc != 0) && valid(r + dr, c + dc)) {
                        if (grid[(r + dr) * cols + (c + dc)].mine) ++cnt;
                    }
                }
            }
            grid[idx].neigh = cnt;  // Сохраняем количество соседних мин
        }
    }
}

// Рекурсивное открытие пустых клеток (алгоритм заливки)
void MinesweeperSFML::floodReveal(int r, int c) {
    PairArray stack(10);  // Стек для хранения координат (вместо рекурсии)

    IntPair start = { r, c };
    stack.add(start);

    while (stack.length() > 0) {
        IntPair pos = stack.get(stack.length() - 1);
        stack.remove(stack.length() - 1);

        int idx = pos.first * cols + pos.second;
        if (grid[idx].revealed || grid[idx].flagged) continue;

        grid[idx].revealed = true;
        ++revealedCount;

        // Если клетка пустая (нет соседних мин), добавляем всех соседей в стек
        if (grid[idx].neigh == 0) {
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if ((dr != 0 || dc != 0) && valid(pos.first + dr, pos.second + dc)) {
                        if (!grid[(pos.first + dr) * cols + (pos.second + dc)].mine) {
                            IntPair newPos = { pos.first + dr, pos.second + dc };
                            stack.add(newPos);
                        }
                    }
                }
            }
        }
    }
}

// Открытие всех мин при проигрыше
void MinesweeperSFML::revealAllMines() {
    for (int i = 0; i < grid.length(); i++) {
        if (grid[i].mine) {
            grid[i].revealed = true;
        }
    }
}

// Проверка условия победы
void MinesweeperSFML::checkWin() {
    // Победа, если все клетки, кроме мин, открыты
    if (revealedCount + minesTotal == rows * cols) {
        win = true;
        gameOver = true;
    }

    // Дополнительная проверка: все мины правильно помечены флажками
    // И все не-мины либо открыты, либо еще не открыты, но на них нет флажков
    bool allMinesCorrectlyFlagged = true;
    bool allNonMinesUnflagged = true;

    for (int i = 0; i < rows * cols; ++i) {
        if (grid[i].mine) {
            // Мина должна быть помечена флажком
            if (!grid[i].flagged) {
                allMinesCorrectlyFlagged = false;
                break;
            }
        }
        else {
            // Не-мина не должна быть помечена флажком (флаг на не-мине - ошибка)
            if (grid[i].flagged) {
                allNonMinesUnflagged = false;
                break;
            }
        }
    }

    // Если все мины правильно помечены и на не-минах нет флагов
    if (allMinesCorrectlyFlagged && allNonMinesUnflagged && flaggedCount == minesTotal) {
        win = true;
        gameOver = true;

        // Автоматически открываем все оставшиеся клетки при победе через флаги
        for (int i = 0; i < rows * cols; ++i) {
            if (!grid[i].mine && !grid[i].revealed) {
                grid[i].revealed = true;
                revealedCount++;
            }
        }
    }
}

// Открытие клетки (основное действие игрока)
void MinesweeperSFML::reveal(int r, int c) {
    if (!valid(r, c) || gameOver) return;  // Проверка корректности

    int idx = r * cols + c;

    // Если клетка уже открыта, пробуем автоматически открыть соседей
    if (grid[idx].revealed) {
        autoRevealAround(r, c);
        return;
    }

    if (grid[idx].flagged) return;  // Клетка помечена флажком

    // Первый ход: размещаем мины и рассчитываем соседей
    if (firstMove) {
        placeMines(r, c);
        calculateNeighbors();
        firstMove = false;
    }

    // Если открыли мину - игра заканчивается
    if (grid[idx].mine) {
        grid[idx].revealed = true;
        gameOver = true;
        win = false;
        revealAllMines();  // Показываем все мины
        return;
    }

    // Открываем клетку (рекурсивно, если пустая)
    floodReveal(r, c);
    checkWin();  // Проверяем, не выиграли ли
}

// Автоматическое открытие соседних клеток
void MinesweeperSFML::autoRevealAround(int r, int c) {
    if (!valid(r, c) || gameOver) return;
    
    int idx = r * cols + c;
    
    // Проверяем, что клетка открыта и на ней есть число (не 0 и не мина)
    if (!grid[idx].revealed || grid[idx].mine || grid[idx].neigh == 0) return;
    
    // Подсчитываем количество флагов вокруг
    int flagCount = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if ((dr != 0 || dc != 0) && valid(r + dr, c + dc)) {
                int neighborIdx = (r + dr) * cols + (c + dc);
                if (grid[neighborIdx].flagged) {
                    ++flagCount;
                }
            }
        }
    }
    
    // Если количество флагов соответствует числу на клетке
    if (flagCount == grid[idx].neigh) {
        // Открываем все неотмеченные флагами соседние клетки
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if ((dr != 0 || dc != 0) && valid(r + dr, c + dc)) {
                    int neighborIdx = (r + dr) * cols + (c + dc);
                    
                    // Пропускаем клетки с флагами
                    if (grid[neighborIdx].flagged) continue;
                    
                    // Открываем клетку (аналогично обычному reveal)
                    if (!grid[neighborIdx].revealed) {
                        if (grid[neighborIdx].mine) {
                            // Открыли мину - игра заканчивается
                            grid[neighborIdx].revealed = true;
                            gameOver = true;
                            win = false;
                            revealAllMines();
                            return;
                        }
                        floodReveal(r + dr, c + dc);
                    }
                }
            }
        }
    }
}

// Установка или снятие флажка
void MinesweeperSFML::toggleFlag(int r, int c) {
    if (!valid(r, c) || gameOver) return;

    int idx = r * cols + c;
    if (grid[idx].revealed) return;  // Нельзя ставить флажок на открытую клетку

    // Переключаем состояние флажка
    grid[idx].flagged = !grid[idx].flagged;
    flaggedCount += (grid[idx].flagged ? 1 : -1);

    checkWin();  // Флажки могут привести к победе 
}