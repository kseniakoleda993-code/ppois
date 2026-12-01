#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "GraphMenu.h"
#include "Menu.h"
#include "SortingMenu.h"

using namespace lab4;

namespace {
bool contains(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

std::string runSorting(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    SortingMenu menu(in, out);
    menu.run();
    return out.str();
}

std::string runGraph(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    GraphMenu menu(in, out);
    menu.run();
    return out.str();
}
}  // namespace

TEST(MenuTest, ExecutesChosenItemAndExits) {
    std::istringstream in("1\n1\n0\n");
    std::ostringstream out;
    Menu menu("Тест", in, out);
    int counter = 0;
    menu.addItem("Увеличить", [&counter] { ++counter; });
    menu.run();
    EXPECT_EQ(counter, 2);
    EXPECT_TRUE(contains(out.str(), "1. Увеличить"));
}

TEST(MenuTest, ReportsUnknownChoicesAndErrors) {
    std::istringstream in("abc\n7\n1\n0\n");
    std::ostringstream out;
    Menu menu("Тест", in, out, "Выход");
    menu.addItem("Падает", [] { throw std::runtime_error("сломалось"); });
    menu.run();
    EXPECT_TRUE(contains(out.str(), "Неизвестный пункт меню"));
    EXPECT_TRUE(contains(out.str(), "Ошибка: сломалось"));
    EXPECT_TRUE(contains(out.str(), "0. Выход"));
}

TEST(MenuTest, StopsAtEndOfInputAndPromptsFail) {
    std::istringstream empty("");
    std::ostringstream out;
    Menu menu("Тест", empty, out);
    menu.run();
    std::istringstream bad("not a number\n");
    EXPECT_THROW(promptValue<int>(bad, out, "? "), std::runtime_error);
    std::istringstream none("");
    EXPECT_THROW(promptLine(none, out, "? "), std::runtime_error);
}

TEST(ParseIntegersTest, ParsesAndValidates) {
    const std::vector<long long> numbers = parseIntegers("5 -3  12");
    EXPECT_EQ(numbers.size(), static_cast<std::size_t>(3));
    EXPECT_EQ(numbers[1], -3LL);
    EXPECT_THROW(parseIntegers(""), std::runtime_error);
    EXPECT_THROW(parseIntegers("1 x 3"), std::runtime_error);
    EXPECT_THROW(parseIntegers("   "), std::runtime_error);
}

TEST(SortingMenuTest, SortsIntegersWithBothAlgorithms) {
    const std::string output = runSorting("1\n5 3 -2 9 0\n2\n5 3 -2 9 0\n0\n");
    EXPECT_TRUE(contains(output, "Результат (Шелл): -2 0 3 5 9"));
    EXPECT_TRUE(contains(output, "Результат (LSD radix): -2 0 3 5 9"));
}

TEST(SortingMenuTest, SortsWords) {
    const std::string output = runSorting("3\npear apple fig\n0\n");
    EXPECT_TRUE(contains(output, "apple fig pear"));
}

TEST(SortingMenuTest, SortsUserDefinedObjects) {
    const std::string output = runSorting("4\n0\n");
    EXPECT_TRUE(contains(output, "Шелл: по убыванию балла"));
    EXPECT_TRUE(contains(output, "LSD radix: по номеру"));
    EXPECT_TRUE(contains(output, "LSD radix: по балансу"));
    EXPECT_TRUE(contains(output, "Глеб(#1, балл 55, баланс -200)"));
}

TEST(SortingMenuTest, SortsBuiltInArrayAndComparesWithStdSort) {
    const std::string output = runSorting("5\n6\n0\n");
    EXPECT_TRUE(contains(output, "Шелл: -7 -7 0 3 19 42 88"));
    EXPECT_TRUE(contains(output, "LSD radix: -7 -7 0 3 19 42 88"));
    EXPECT_TRUE(contains(output, "Шелл совпадает с std::sort: да"));
    EXPECT_TRUE(contains(output, "LSD radix совпадает с std::sort: да"));
}

TEST(SortingMenuTest, ReportsBadInput) {
    const std::string output = runSorting("1\nabc\n2\n\n3\n   \n0\n");
    EXPECT_TRUE(contains(output, "Ошибка: Введите целые числа через пробел"));
    EXPECT_TRUE(contains(output, "Ошибка: Введите хотя бы одно слово"));
}

TEST(GraphMenuTest, ShowsExampleAndInspectsIt) {
    const std::string output = runGraph("1\n9\n2\n2\n3\n10\n0\n0\n1\n10\n99\n0\n3\n0\n");
    EXPECT_TRUE(contains(output, "Загружен граф: Graph{vertices: [A, B, C, D], edges: [A-B, A-C, B-C, C-D]}"));
    EXPECT_TRUE(contains(output, "Вершин: 4, рёбер: 4"));
    EXPECT_TRUE(contains(output, "Степень вершины 2: 3"));
    EXPECT_TRUE(contains(output, "Степень ребра 2-3: 2"));
    EXPECT_TRUE(contains(output, "Вершина есть: да"));
    EXPECT_TRUE(contains(output, "Ребро есть: да"));
    EXPECT_TRUE(contains(output, "Вершина есть: нет"));
    EXPECT_TRUE(contains(output, "Ребро есть: нет"));
}

TEST(GraphMenuTest, IteratesInBothDirections) {
    const std::string output = runGraph("1\n11\n12\n13\n2\n14\n2\n0\n");
    EXPECT_TRUE(contains(output, "Прямой порядок: 0:A 1:B 2:C 3:D"));
    EXPECT_TRUE(contains(output, "Обратный порядок: D C B A"));
    EXPECT_TRUE(contains(output, "Прямой порядок: 0-1 0-2 1-2 2-3"));
    EXPECT_TRUE(contains(output, "Обратный порядок: 2-3 1-2 0-2 0-1"));
    EXPECT_TRUE(contains(output, "Прямой порядок: 0-2 1-2 2-3"));
    EXPECT_TRUE(contains(output, "Прямой порядок: 0:A 1:B 3:D"));
    EXPECT_TRUE(contains(output, "Обратный порядок: D B A"));
}

TEST(GraphMenuTest, BuildsAndEditsGraph) {
    const std::string output = runGraph("2\nX\n2\nY\n3\n0\n1\n8\n5\n0\n1\n8\n0\n");
    EXPECT_TRUE(contains(output, "Добавлена вершина с номером 0"));
    EXPECT_TRUE(contains(output, "Добавлена вершина с номером 1"));
    EXPECT_TRUE(contains(output, "Ребро добавлено"));
    EXPECT_TRUE(contains(output, "Graph{vertices: [X, Y], edges: [X-Y]}"));
    EXPECT_TRUE(contains(output, "Ребро удалено"));
    EXPECT_TRUE(contains(output, "Graph{vertices: [X, Y], edges: []}"));
}

TEST(GraphMenuTest, ErasesByIteratorsAndRemoves) {
    const std::string output = runGraph("1\n7\n0\n1\n6\n3\n4\n1\n7\n0\n2\n6\n0\n16\n0\n");
    EXPECT_TRUE(contains(output, "Ребро удалено, следующее: 0-2"));
    EXPECT_TRUE(contains(output, "Вершина удалена, следующей нет"));
    EXPECT_TRUE(contains(output, "Вершина удалена вместе с рёбрами"));
    EXPECT_TRUE(contains(output, "Вершина удалена, следующая: C"));
    EXPECT_TRUE(contains(output, "Граф очищен, пуст: да"));
}

TEST(GraphMenuTest, EraseLastEdgeReportsNoNext) {
    const std::string output = runGraph("1\n7\n2\n3\n0\n");
    EXPECT_TRUE(contains(output, "Ребро удалено, следующего нет"));
}

TEST(GraphMenuTest, CopyAndCompare) {
    const std::string output = runGraph("1\n15\n0\n");
    EXPECT_TRUE(contains(output, "Копия равна оригиналу: да"));
    EXPECT_TRUE(contains(output, "После добавления вершины в копию равна: нет, оригинал меньше копии: да"));
}

TEST(GraphMenuTest, ReportsErrorsWithoutExit) {
    const std::string output = runGraph("2\nX\n3\n0\n5\n3\n-1\n9\nabc\n13\n99\n14\n99\n7\n0\n1\n6\n99\n5\n5\n7\n0\n");
    EXPECT_TRUE(contains(output, "Ошибка: Вершина не найдена: 5"));
    EXPECT_TRUE(contains(output, "Ошибка: Номер вершины не может быть отрицательным"));
    EXPECT_TRUE(contains(output, "Ошибка: Некорректный ввод"));
    EXPECT_TRUE(contains(output, "Ошибка: Вершина не найдена: 99"));
    EXPECT_TRUE(contains(output, "Ошибка: Недопустимый итератор"));
    EXPECT_TRUE(contains(output, "Ошибка: Ребро не найдено: 5 - 7"));
}
