#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "Menu.h"

namespace lab4 {

/// Разбирает строку с целыми числами через пробел; бросает std::runtime_error при ошибке или пустой строке.
std::vector<long long> parseIntegers(const std::string& line);

/// Консольное меню демонстрации сортировок (Шелл и LSD radix) на встроенных и пользовательских типах.
class SortingMenu {
public:
    /// @param in поток ввода
    /// @param out поток вывода
    SortingMenu(std::istream& in, std::ostream& out);

    /// Запускает меню.
    void run();

private:
    void buildMenu(Menu& menu);
    void shellIntegers();
    void radixIntegers();
    void shellWords();
    void sortStudents();
    void sortBuiltInArray();
    void compareWithStandardSort();

    std::istream& in_;
    std::ostream& out_;
};

}  // namespace lab4
