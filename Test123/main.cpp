#include <iostream>
#include <windows.h>

class Game
{
public:
    bool drawerOpen = false;   //  Открыт ли ящик
    bool hasKey = false;       //  Есть ли маленький ключ
    bool symbolMoon = false;   //  Найден символ "луна"
    bool symbolClock = false;  //  Найден символ "часы"
    bool escaped = false;      //  Сбежал ли игрок
    bool quit = false;         //  Выбрал ли выход

    void showMenu()
    {
        std::cout << "\n=== Меню ===\n";
        std::cout << "1. Осмотреть комнату\n";
        std::cout << "2. Осмотреть объект\n";
        std::cout << "3. Использовать предмет\n";
        std::cout << "4. Решить головоломку\n";
        std::cout << "5. Проверить инвентарь\n";
        std::cout << "6. Попробовать открыть дверь\n";
        std::cout << "7. Выйти\n";
        std::cout << "Ваш выбор: ";
    }

    void showRoom()
    {
        std::cout << "\nВы находитесь в небольшом архиве. Дверь за спиной заперта. "
            "На ней панель с тремя символами. У стены стоит стол, рядом - "
            "шкафчик и книжная полка. На часах стрелки остановились.\n";
    }

    void inspectObject()
    {
        std::cout << "\nЧто осмотреть?\n";
        std::cout << "1. Стол\n";
        std::cout << "2. Часы\n";
        std::cout << "3. Ящик\n";
        std::cout << "4. Шкафчик\n";
        std::cout << "5. Книжная полка\n";
        std::cout << "6. Дверь\n";
        std::cout << "0. Назад\n";
        std::cout << "Ваш выбор: ";

        int choice;
        std::cin >> choice;

        if (choice == 1)
        {
            std::cout << "\nНа столе лежит записка:\n"
                "\"Код - число, которое показывают часы. "
                "Считай только часы, минутная стрелка сломана\".\n";
            std::cout << "На обороте записки нарисован символ - часы.\n";
            symbolClock = true;
        }
        else if (choice == 2)
        {
            std::cout << "\nСтарые настенные часы. Стрелки застыли на 8:20.\n";
        }
        else if (choice == 3)
        {
            if (drawerOpen)
                std::cout << "\nЯщик открыт и пуст.\n";
            else
                std::cout << "\nЗапертый ящик с кодовым замком.\n";
        }
        else if (choice == 4)
        {
            std::cout << "\nШкафчик заперт на ключевой замок.\n";
        }
        else if (choice == 5)
        {
            std::cout << "\nНа полке стоят пыльные книги. Ничего полезного.\n";
        }
        else if (choice == 6)
        {
            std::cout << "\nТяжёлая дверь. На ней панель с тремя символами.\n";
        }
        else if (choice != 0)
        {
            std::cout << "Такого объекта нет.\n";
        }
    }

    void showInventory()
    {
        if (!hasKey && !symbolMoon)
        {
            std::cout << "\nИнвентарь пуст.\n";
            return;
        }

        std::cout << "\nИнвентарь:\n";
        if (hasKey)
            std::cout << "- маленький ключ\n";
        if (symbolMoon)
            std::cout << "- записка с символом \"луна\"\n";
    }

    void solveDrawerPuzzle()
    {
        if (drawerOpen)
        {
            std::cout << "\nЯщик уже открыт.\n";
            return;
        }

        std::cout << "\nВведите код ящика: ";
        int code;
        std::cin >> code;

        if (code == 8)
        {
            drawerOpen = true;
            hasKey = true;
            symbolMoon = true;
            std::cout << "Замок щёлкнул, ящик открылся!\n";
            std::cout << "Внутри лежат маленький ключ и записка с символом - луна.\n";
        }
        else
        {
            std::cout << "Замок не поддался.\n";
        }
    }

    void solvePuzzle()
    {
        std::cout << "\nКакую головоломку решать?\n";
        std::cout << "1. Кодовый ящик\n";
        std::cout << "0. Назад\n";
        std::cout << "Ваш выбор: ";

        int choice;
        std::cin >> choice;

        if (choice == 1)
            solveDrawerPuzzle();
        else if (choice != 0)
            std::cout << "Такой головоломки нет.\n";
    }

    void run()
    {
        std::cout << "Добро пожаловать в Архив!\n";
        showRoom();

        while (!escaped && !quit)
        {
            showMenu();

            int choice;
            std::cin >> choice;

            if (choice == 1)
                showRoom();
            else if (choice == 2)
                inspectObject();
            else if (choice == 3)
                std::cout << "\n(Пока не реализовано)\n";
            else if (choice == 4)
                solvePuzzle();
            else if (choice == 5)
                showInventory();
            else if (choice == 6)
                std::cout << "\n(Пока не реализовано)\n";
            else if (choice == 7)
            {
                quit = true;
                std::cout << "До встречи!\n";
            }
            else
                std::cout << "Такого действия нет. Выберите пункт от 1 до 7.\n";
        }
    }
};

int main()
{
    SetConsoleOutputCP(65001);

    Game game;
    game.run();
    return 0;
}