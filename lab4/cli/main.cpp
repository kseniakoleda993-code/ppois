#include <iostream>

#include "GraphMenu.h"
#include "Menu.h"
#include "SortingMenu.h"

int main() {
    lab4::Menu mainMenu("Лабораторная работа №4 (вариант 7)", std::cin, std::cout, "Выход");
    lab4::SortingMenu sortingMenu(std::cin, std::cout);
    lab4::GraphMenu graphMenu(std::cin, std::cout);
    mainMenu.addItem("Задание 1: сортировка Шелла и LSD radix", [&sortingMenu] { sortingMenu.run(); });
    mainMenu.addItem("Задание 2: граф (упорядоченные списки рёбер)", [&graphMenu] { graphMenu.run(); });
    mainMenu.run();
    return 0;
}
