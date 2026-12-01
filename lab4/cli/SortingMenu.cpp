#include "SortingMenu.h"

#include <algorithm>
#include <istream>
#include <iterator>
#include <ostream>
#include <random>
#include <sstream>

#include "lab4/Sorting.h"
#include "lab4/Student.h"

namespace lab4 {

namespace {
constexpr unsigned kRandomSeed = 2026;
constexpr int kRandomCount = 1000;
constexpr int kRandomLimit = 100000;

template <typename Range>
void printRange(std::ostream& out, const std::string& title, const Range& range) {
    out << title << ": ";
    std::copy(std::begin(range), std::end(range), std::ostream_iterator<typename Range::value_type>(out, " "));
    out << "\n";
}

std::vector<Student> demoStudents() {
    return {Student("Вера", 4, 90, 15), Student("Борис", 2, 70, -50), Student("Анна", 3, 90, 5),
            Student("Глеб", 1, 55, -200), Student("Дарья", 5, 70, 120)};
}

void printStudents(std::ostream& out, const std::string& title, const std::vector<Student>& students) {
    out << title << ":\n";
    for (const Student& student : students) {
        out << "  " << student << "\n";
    }
}
}  // namespace

std::vector<long long> parseIntegers(const std::string& line) {
    std::istringstream stream(line);
    std::vector<long long> numbers;
    long long value = 0;
    while (stream >> value) {
        numbers.push_back(value);
    }
    if (!stream.eof() || numbers.empty()) {
        throw std::runtime_error("Введите целые числа через пробел");
    }
    return numbers;
}

SortingMenu::SortingMenu(std::istream& in, std::ostream& out) : in_(in), out_(out) {}

void SortingMenu::run() {
    Menu menu("Сортировки", in_, out_);
    buildMenu(menu);
    menu.run();
}

void SortingMenu::buildMenu(Menu& menu) {
    menu.addItem("Сортировка Шелла: целые числа", [this] { shellIntegers(); });
    menu.addItem("Поразрядная LSD-сортировка: целые числа (в том числе отрицательные)", [this] { radixIntegers(); });
    menu.addItem("Сортировка Шелла: слова (строки)", [this] { shellWords(); });
    menu.addItem("Сортировка пользовательских объектов (студенты)", [this] { sortStudents(); });
    menu.addItem("Сортировка встроенного массива обоими алгоритмами", [this] { sortBuiltInArray(); });
    menu.addItem("Проверка на случайных данных (сравнение с std::sort)", [this] { compareWithStandardSort(); });
}

void SortingMenu::shellIntegers() {
    std::vector<long long> numbers = parseIntegers(promptLine(in_, out_, "Числа через пробел: "));
    shell_sort(numbers);
    printRange(out_, "Результат (Шелл)", numbers);
}

void SortingMenu::radixIntegers() {
    std::vector<long long> numbers = parseIntegers(promptLine(in_, out_, "Числа через пробел: "));
    lsd_radix_sort(numbers);
    printRange(out_, "Результат (LSD radix)", numbers);
}

void SortingMenu::shellWords() {
    std::istringstream stream(promptLine(in_, out_, "Слова через пробел: "));
    std::vector<std::string> words{std::istream_iterator<std::string>(stream), std::istream_iterator<std::string>()};
    if (words.empty()) {
        throw std::runtime_error("Введите хотя бы одно слово");
    }
    shell_sort(words);
    printRange(out_, "Результат (Шелл, по алфавиту)", words);
}

void SortingMenu::sortStudents() {
    std::vector<Student> students = demoStudents();
    printStudents(out_, "Исходный список", students);
    shell_sort(students, [](const Student& a, const Student& b) { return a.score() > b.score(); });
    printStudents(out_, "Шелл: по убыванию балла", students);
    lsd_radix_sort(students, [](const Student& s) { return s.id(); });
    printStudents(out_, "LSD radix: по номеру", students);
    lsd_radix_sort(students, [](const Student& s) { return s.balance(); });
    printStudents(out_, "LSD radix: по балансу (отрицательные первыми)", students);
}

void SortingMenu::sortBuiltInArray() {
    int shellArray[] = {42, -7, 19, 0, -7, 88, 3};
    int radixArray[] = {42, -7, 19, 0, -7, 88, 3};
    shell_sort(shellArray);
    lsd_radix_sort(radixArray);
    printRange(out_, "Шелл", std::vector<int>(std::begin(shellArray), std::end(shellArray)));
    printRange(out_, "LSD radix", std::vector<int>(std::begin(radixArray), std::end(radixArray)));
}

void SortingMenu::compareWithStandardSort() {
    std::mt19937 generator(kRandomSeed);
    std::uniform_int_distribution<int> distribution(-kRandomLimit, kRandomLimit);
    std::vector<int> reference(kRandomCount);
    std::generate(reference.begin(), reference.end(), [&] { return distribution(generator); });
    std::vector<int> byShell = reference;
    std::vector<int> byRadix = reference;
    std::sort(reference.begin(), reference.end());
    shell_sort(byShell);
    lsd_radix_sort(byRadix);
    out_ << "Элементов: " << kRandomCount << "\nШелл совпадает с std::sort: " << (byShell == reference ? "да" : "нет")
         << "\nLSD radix совпадает с std::sort: " << (byRadix == reference ? "да" : "нет") << "\n";
}

}  // namespace lab4
