#include <SFML/Graphics.hpp>
#include <iostream>
#include "minesweeper_sfml.h"

// Перечисление сцен игры / Паттерн состояния
enum class Scene { Menu, Game, EndScreen };

// Структура для хранения параметров сложности
struct Difficulty {
    int rows, cols, mines;
};

int main() {
    // Определение предустановленных уровней сложности
    Difficulty beginner = { 9,  9, 10 };      // Новичок: 9x9, 10 миee
    Difficulty intermediate = { 16, 16, 40 }; // Средний: 16x16, 40 мин
    Difficulty expert = { 16, 30, 99 };       // Эксперт: 16x30, 99 мин

    Difficulty current = { 0, 0, 0 };    // Текущая выбранная сложность
    const int cellSize = 40;             // Размер одной клетки в пикселях
    const int headerHeight = 80;         // Высота верхней панели
    Scene currentScene = Scene::Menu;    // Текущая сцена (начальное меню)

    // Флаг для отображения мин при поражении
    bool revealingMines = false;
    sf::Clock revealClock;
    const float revealDelay = 2.0f; // Задержка в секундах перед переходом на экран окончания

    // Указатель на игровой объект (для возможности пересоздания)
    MinesweeperSFML* game = nullptr;

    // Создание окна для меню
    sf::RenderWindow window(sf::VideoMode({ 400, 100 }), "Minesweeper", sf::Style::Default);

    // Загрузка шрифта
    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return 1;
    }

    // Тексты для отображения информации
    sf::Text text(font);
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Black);

    sf::Text header(font);
    header.setCharacterSize(26);
    header.setFillColor(sf::Color::Black);
    header.setPosition({ 100.f, 50.f });

    // ---- Создание кнопок выбора сложности ----
    // Кнопка "Легко"
    sf::RectangleShape easyBtn(sf::Vector2f(100.f, 40.f));
    easyBtn.setPosition({ 10.f, 35.f });
    easyBtn.setFillColor(sf::Color(170, 200, 170));  // Зеленоватый цвет

    sf::Text easyTxt(font);
    easyTxt.setString("Easy");
    easyTxt.setCharacterSize(20);
    easyTxt.setFillColor(sf::Color::Black);
    easyTxt.setPosition({ 35.f, 42.f });

    // Кнопка "Средне"
    sf::RectangleShape medBtn(sf::Vector2f(120.f, 40.f));
    medBtn.setPosition({ 120.f, 35.f });
    medBtn.setFillColor(sf::Color(200, 200, 130));  // Желтоватый цвет

    sf::Text medTxt(font);
    medTxt.setString("Medium");
    medTxt.setCharacterSize(20);
    medTxt.setFillColor(sf::Color::Black);
    medTxt.setPosition({ 140.f, 42.f });

    // Кнопка "Сложно"
    sf::RectangleShape hardBtn(sf::Vector2f(120.f, 40.f));
    hardBtn.setPosition({ 250.f, 35.f });
    hardBtn.setFillColor(sf::Color(200, 150, 150));  // Красноватый цвет

    sf::Text hardTxt(font);
    hardTxt.setString("Hard");
    hardTxt.setCharacterSize(20);
    hardTxt.setFillColor(sf::Color::Black);
    hardTxt.setPosition({ 280.f, 42.f });

    // ---- Кнопка "Перезапуск" ----
    sf::RectangleShape restartBtn(sf::Vector2f(120.f, 40.f));
    restartBtn.setFillColor(sf::Color(100, 100, 100));  // Серый цвет

    sf::Text restartTxt(font);
    restartTxt.setString("Restart");
    restartTxt.setCharacterSize(20);
    restartTxt.setFillColor(sf::Color::Black);

    // ---- Кнопка "Назад" ----
    sf::RectangleShape backBtn(sf::Vector2f(120.f, 40.f));
    backBtn.setFillColor(sf::Color(150, 150, 250));  // Голубоватый цвет

    sf::Text backTxt(font);
    backTxt.setString("Back");
    backTxt.setCharacterSize(20);
    backTxt.setFillColor(sf::Color::Black);

    // Основной игровой цикл
    while (window.isOpen()) {
        // Обработка событий
        while (auto eventOpt = window.pollEvent()) {
            sf::Event& event = *eventOpt;

            // Закрытие окна
            if (auto closed = event.getIf<sf::Event::Closed>()) {
                window.close();
            }
            // Нажатие кнопки мыши
            else if (auto mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mpos(static_cast<float>(mouse->position.x),
                    static_cast<float>(mouse->position.y));

                // МЕНЮ: выбор сложности //фабричный метод
                if (currentScene == Scene::Menu) {
                    if (easyBtn.getGlobalBounds().contains(mpos)) {
                        current = beginner;
                        if (game) delete game;
                        game = new MinesweeperSFML(current.rows, current.cols, current.mines);
                        currentScene = Scene::Game;
                        revealingMines = false; // Сброс флага при новой игре
                        // Создание окна соответствующего размера
                        window.create(
                            sf::VideoMode({ static_cast<unsigned int>(current.cols * cellSize),
                                            static_cast<unsigned int>(current.rows * cellSize + headerHeight) }),
                            "Minesweeper",
                            sf::Style::Titlebar | sf::Style::Close
                        );
                    }
                    else if (medBtn.getGlobalBounds().contains(mpos)) {
                        current = intermediate;
                        if (game) delete game;
                        game = new MinesweeperSFML(current.rows, current.cols, current.mines);
                        currentScene = Scene::Game;
                        revealingMines = false;
                        window.create(
                            sf::VideoMode({ static_cast<unsigned int>(current.cols * cellSize),
                                            static_cast<unsigned int>(current.rows * cellSize + headerHeight) }),
                            "Minesweeper",
                            sf::Style::Titlebar | sf::Style::Close
                        );
                    }
                    else if (hardBtn.getGlobalBounds().contains(mpos)) {
                        current = expert;
                        if (game) delete game;
                        game = new MinesweeperSFML(current.rows, current.cols, current.mines);
                        currentScene = Scene::Game;
                        revealingMines = false;
                        window.create(
                            sf::VideoMode({ static_cast<unsigned int>(current.cols * cellSize),
                                            static_cast<unsigned int>(current.rows * cellSize + headerHeight) }),
                            "Minesweeper",
                            sf::Style::Titlebar | sf::Style::Close
                        );
                    }
                }
                // ИГРА: взаимодействие с клетками
                else if (currentScene == Scene::Game && game && !revealingMines) {
                    // Преобразование координат мыши в координаты клетки
                    int r = (mouse->position.y - headerHeight) / cellSize;
                    int c = mouse->position.x / cellSize;

                    // Проверка попадания в границы поля
                    if (r >= 0 && r < game->getRows() && c >= 0 && c < game->getCols()) {
                        // ЛКМ - открыть клетку, ПКМ - поставить/снять флажок
                        if (mouse->button == sf::Mouse::Button::Left) game->reveal(r, c);
                        else if (mouse->button == sf::Mouse::Button::Right) game->toggleFlag(r, c);
                    }

                    // Проверка окончания игры
                    if (game->isGameOver()) {
                        if (!game->isWin()) {
                            game->revealAllMines(); // <-- ВАЖНО: показываем все мины
                            revealingMines = true;  // Включаем режим отображения мин
                            revealClock.restart();  // Запускаем таймер
                        }
                        else {
                            // При победе сразу переходим на экран окончания
                            currentScene = Scene::EndScreen;
                        }
                    }

                }
                // ЭКРАН ОКОНЧАНИЯ: перезапуск или возврат в меню
                else if (currentScene == Scene::EndScreen) {
                    if (restartBtn.getGlobalBounds().contains(mpos)) {
                        if (game) delete game;
                        game = new MinesweeperSFML(current.rows, current.cols, current.mines);
                        currentScene = Scene::Game;
                        revealingMines = false;
                    }
                    else if (backBtn.getGlobalBounds().contains(mpos)) {
                        if (game) delete game;
                        game = nullptr;
                        currentScene = Scene::Menu;
                        revealingMines = false;
                        window.create(sf::VideoMode({ 400, 100 }), "Minesweeper", sf::Style::Default);
                    }
                }
            }
        }

        // Проверка таймера для отображения мин при поражении
        if (revealingMines && game && !game->isWin()) {
            if (revealClock.getElapsedTime().asSeconds() >= revealDelay) {
                // По истечении задержки переходим на экран окончания
                currentScene = Scene::EndScreen;
                revealingMines = false;
            }
        }

        // Очистка экрана
        window.clear(sf::Color::White);

        // ОТРИСОВКА СЦЕН
        // Сцена: МЕНЮ
        if (currentScene == Scene::Menu) {
            window.draw(easyBtn); window.draw(easyTxt);
            window.draw(medBtn);  window.draw(medTxt);
            window.draw(hardBtn); window.draw(hardTxt);
        }
        // Сцена: ИГРА (или отображение мин при поражении)
        else if ((currentScene == Scene::Game || revealingMines) && game) {
            // Верхняя панель с информацией
            sf::RectangleShape topRect(sf::Vector2f(
                static_cast<float>(current.cols * cellSize),
                static_cast<float>(headerHeight)));
            topRect.setFillColor(sf::Color(150, 150, 150));
            window.draw(topRect);

            // Отображение количества оставшихся мин
            header.setString("Mines: " + std::to_string(game->getMines() - game->getFlaggedCount()) +
                " / " + std::to_string(game->getMines()));
            window.draw(header);

            // Отрисовка игрового поля
            for (int r = 0; r < game->getRows(); ++r) {
                for (int c = 0; c < game->getCols(); ++c) {
                    const Cell& cell = game->getCell(r, c);

                    // Создание прямоугольника для клетки
                    sf::RectangleShape tile(sf::Vector2f(
                        static_cast<float>(cellSize - 2),
                        static_cast<float>(cellSize - 2)));
                    tile.setPosition({
                        static_cast<float>(c * cellSize + 1),
                        static_cast<float>(r * cellSize + headerHeight + 1)
                        });

                    // Цвет в зависимости от состояния клетки
                    if (cell.revealed) {
                        tile.setFillColor(cell.mine ? sf::Color::Red : sf::Color(200, 200, 200));
                    }
                    else {
                        tile.setFillColor(sf::Color(120, 120, 120));
                    }

                    // Синий цвет для флажков
                    if (cell.flagged && !cell.revealed) {
                        tile.setFillColor(sf::Color::Blue);
                    }

                    window.draw(tile);

                    // Отображение цифр (количество соседних мин)
                    if (cell.revealed && !cell.mine && cell.neigh > 0) {
                        text.setString(std::to_string(cell.neigh));
                        text.setPosition({
                            static_cast<float>(c * cellSize + 13),
                            static_cast<float>(r * cellSize + headerHeight + 5)
                            });

                        // Разные цвета для разных чисел (традиция из оригинальной игры)
                        if (cell.neigh == 1) text.setFillColor(sf::Color::Blue);
                        else if (cell.neigh == 2) text.setFillColor(sf::Color::Green);
                        else if (cell.neigh == 3) text.setFillColor(sf::Color::Red);
                        else text.setFillColor(sf::Color::Black);

                        window.draw(text);
                        text.setFillColor(sf::Color::Black); // Сброс цвета
                    }

                    // Отображение "M" для мин при поражении (даже если они не открыты)
                    if (revealingMines && cell.mine && !cell.revealed) {
                        text.setString("M");
                        text.setPosition({
                            static_cast<float>(c * cellSize + 13),
                            static_cast<float>(r * cellSize + headerHeight + 5)
                            });
                        text.setFillColor(sf::Color::Black);
                        window.draw(text);
                    }
                }
            }

            // Если мы в режиме отображения мин, показываем сообщение
            if (revealingMines) {
                sf::Text revealText(font);
                revealText.setString("Game Over! Revealing mines...");
                revealText.setCharacterSize(20);
                revealText.setFillColor(sf::Color::Red);
                revealText.setPosition({ 10.f, 10.f });
                window.draw(revealText);
            }
        }
        // Сцена: ЭКРАН ОКОНЧАНИЯ ИГРЫ
        else if (currentScene == Scene::EndScreen && game) {
            sf::Text stats(font);
            stats.setCharacterSize(28);
            stats.setFillColor(sf::Color::Black);

            // Подсчет правильно помеченных мин
            int totalMines = game->getMines();
            int flaggedMines = 0;
            for (int r = 0; r < game->getRows(); ++r) {
                for (int c = 0; c < game->getCols(); ++c) {
                    const Cell& cell = game->getCell(r, c);
                    if (cell.mine && cell.flagged) {
                        flaggedMines++;
                    }
                }
            }

            // Формирование текста с результатами
            stats.setString(
                (game->isWin() ? "YOU WIN!\n" : "GAME OVER!\n") +
                std::string("Total Mines: ") + std::to_string(totalMines) + "\n" +
                std::string("Flagged Mines: ") + std::to_string(flaggedMines)
            );

            // Центрирование текста
            sf::FloatRect statRect = stats.getGlobalBounds();
            stats.setOrigin({ statRect.size.x / 2.f, statRect.size.y / 2.f });
            stats.setPosition({ window.getSize().x / 2.f, window.getSize().y / 3.f });
            window.draw(stats);

            // Позиционирование кнопок
            restartBtn.setPosition({ window.getSize().x / 2.f - restartBtn.getSize().x - 10.f,
                                    window.getSize().y / 2.f });
            backBtn.setPosition({ window.getSize().x / 2.f + 10.f,
                                 window.getSize().y / 2.f });

            restartTxt.setPosition({ restartBtn.getPosition().x + 20.f,
                                    restartBtn.getPosition().y + 10.f });
            backTxt.setPosition({ backBtn.getPosition().x + 35.f,
                                 backBtn.getPosition().y + 10.f });

            window.draw(restartBtn); window.draw(restartTxt);
            window.draw(backBtn); window.draw(backTxt);
        }

        // Отображение буфера кадра
        window.display();
    }

    // Очистка памяти перед выходом
    if (game) delete game;

    return 0;
}