#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <limits>
#include <list>
#include <random>
#include <string>
#include <vector>

#include "lab4/Sorting.h"
#include "lab4/Student.h"

using namespace lab4;

namespace {
std::vector<int> randomInts(std::size_t size, unsigned seed, int limit = 1000) {
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(-limit, limit);
    std::vector<int> values(size);
    std::generate(values.begin(), values.end(), [&] { return distribution(generator); });
    return values;
}

std::vector<Student> sampleStudents() {
    return {Student("Вера", 4, 90, 15), Student("Борис", 2, 70, -50), Student("Анна", 3, 90, 5),
            Student("Глеб", 1, 55, -200), Student("Дарья", 5, 70, 120)};
}
}  // namespace

TEST(ShellSortTest, TrivialInputs) {
    std::vector<int> empty;
    shell_sort(empty);
    EXPECT_TRUE(empty.empty());
    std::vector<int> single = {5};
    shell_sort(single);
    EXPECT_EQ(single.front(), 5);
    std::vector<int> pair = {2, 1};
    shell_sort(pair);
    EXPECT_EQ(pair.front(), 1);
}

TEST(ShellSortTest, SortedReversedAndEqualData) {
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8};
    std::vector<int> reversed = {8, 7, 6, 5, 4, 3, 2, 1};
    std::vector<int> equal(20, 7);
    shell_sort(sorted);
    shell_sort(reversed);
    shell_sort(equal);
    EXPECT_TRUE(std::is_sorted(sorted.begin(), sorted.end()));
    EXPECT_TRUE(std::is_sorted(reversed.begin(), reversed.end()));
    EXPECT_TRUE(std::is_sorted(equal.begin(), equal.end()));
    EXPECT_EQ(reversed.front(), 1);
}

TEST(ShellSortTest, MatchesStdSortOnRandomData) {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::vector<int> actual = randomInts(seed * 17, seed);
        std::vector<int> expected = actual;
        std::sort(expected.begin(), expected.end());
        shell_sort(actual);
        EXPECT_TRUE(actual == expected);
    }
}

TEST(ShellSortTest, LargeInputUsesManyGaps) {
    std::vector<int> actual = randomInts(5000, 99, 100000);
    std::vector<int> expected = actual;
    std::sort(expected.begin(), expected.end());
    shell_sort(actual);
    EXPECT_TRUE(actual == expected);
}

TEST(ShellSortTest, CustomComparator) {
    std::vector<int> values = {3, 9, 1, 7, 5};
    shell_sort(values, std::greater<int>());
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end(), std::greater<int>()));
    EXPECT_EQ(values.front(), 9);
}

TEST(ShellSortTest, DoublesAndStrings) {
    std::vector<double> doubles = {2.5, -1.5, 0.0, 9.75, -8.0};
    shell_sort(doubles);
    EXPECT_TRUE(std::is_sorted(doubles.begin(), doubles.end()));
    std::vector<std::string> words = {"pear", "apple", "fig", "banana", "cherry"};
    shell_sort(words);
    EXPECT_TRUE(std::is_sorted(words.begin(), words.end()));
    EXPECT_EQ(words.front(), std::string("apple"));
}

TEST(ShellSortTest, BuiltInArrayAndStdArray) {
    int array[] = {42, -7, 19, 0, -7, 88, 3};
    shell_sort(array);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
    std::array<int, 5> stdArray = {5, 4, 3, 2, 1};
    shell_sort(stdArray);
    EXPECT_EQ(stdArray.front(), 1);
}

TEST(ShellSortTest, DequeAndIteratorRange) {
    std::deque<int> values = {5, 3, 8, 1, 9, 2};
    shell_sort(values);
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end()));
    std::vector<int> partial = {9, 8, 3, 2, 1, 0};
    shell_sort(partial.begin() + 1, partial.begin() + 5);
    EXPECT_EQ(partial.front(), 9);
    EXPECT_EQ(partial.back(), 0);
    EXPECT_TRUE(std::is_sorted(partial.begin() + 1, partial.begin() + 5));
}

TEST(ShellSortTest, PointerRangeAndLvalueIterators) {
    int array[] = {4, 2, 3, 1};
    shell_sort(array, array + 4);
    EXPECT_EQ(array[0], 1);
    std::vector<int> values = {3, 1, 2};
    auto first = values.begin();
    auto last = values.end();
    shell_sort(first, last);
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end()));
}

TEST(ShellSortTest, UserDefinedClass) {
    std::vector<Student> students = sampleStudents();
    shell_sort(students);
    EXPECT_EQ(students.front().name(), std::string("Анна"));
    shell_sort(students, [](const Student& a, const Student& b) { return a.score() > b.score(); });
    EXPECT_EQ(students.front().score(), 90);
    EXPECT_EQ(students.back().score(), 55);
}

TEST(LsdRadixSortTest, TrivialInputs) {
    std::vector<int> empty;
    lsd_radix_sort(empty);
    EXPECT_TRUE(empty.empty());
    std::vector<int> single = {5};
    lsd_radix_sort(single);
    EXPECT_EQ(single.front(), 5);
}

TEST(LsdRadixSortTest, SignedIntegersIncludingLimits) {
    std::vector<int> values = {5, -3, 0, std::numeric_limits<int>::max(), std::numeric_limits<int>::min(), -3, 77};
    lsd_radix_sort(values);
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end()));
    EXPECT_EQ(values.front(), std::numeric_limits<int>::min());
    EXPECT_EQ(values.back(), std::numeric_limits<int>::max());
}

TEST(LsdRadixSortTest, MatchesStdSortOnRandomData) {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::vector<int> actual = randomInts(seed * 23, seed, 1000000);
        std::vector<int> expected = actual;
        std::sort(expected.begin(), expected.end());
        lsd_radix_sort(actual);
        EXPECT_TRUE(actual == expected);
    }
}

TEST(LsdRadixSortTest, OtherIntegerWidths) {
    std::vector<unsigned char> bytes = {200, 3, 255, 0, 3};
    lsd_radix_sort(bytes);
    EXPECT_TRUE(std::is_sorted(bytes.begin(), bytes.end()));
    std::vector<short> shorts = {300, -300, 0, 32767, -32768};
    lsd_radix_sort(shorts);
    EXPECT_TRUE(std::is_sorted(shorts.begin(), shorts.end()));
    std::vector<std::int64_t> longs = {9000000000000LL, -9000000000000LL, 0, 1, -1};
    lsd_radix_sort(longs);
    EXPECT_TRUE(std::is_sorted(longs.begin(), longs.end()));
    std::vector<std::uint64_t> unsignedLongs = {18446744073709551615ULL, 0, 5, 1ULL << 63};
    lsd_radix_sort(unsignedLongs);
    EXPECT_TRUE(std::is_sorted(unsignedLongs.begin(), unsignedLongs.end()));
}

TEST(LsdRadixSortTest, BuiltInArrayAndDeque) {
    int array[] = {42, -7, 19, 0, -7, 88, 3};
    lsd_radix_sort(array);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
    std::deque<long long> values = {5, -3, 8, -1};
    lsd_radix_sort(values);
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end()));
}

TEST(LsdRadixSortTest, IteratorRangeAndPointers) {
    std::vector<int> partial = {9, 8, 3, 2, 1, 0};
    lsd_radix_sort(partial.begin() + 1, partial.begin() + 5);
    EXPECT_EQ(partial.front(), 9);
    EXPECT_TRUE(std::is_sorted(partial.begin() + 1, partial.begin() + 5));
    int array[] = {4, 2, 3, 1};
    lsd_radix_sort(array, array + 4);
    EXPECT_EQ(array[0], 1);
}

TEST(LsdRadixSortTest, UserDefinedClassWithKeys) {
    std::vector<Student> students = sampleStudents();
    lsd_radix_sort(students, [](const Student& s) { return s.id(); });
    EXPECT_EQ(students.front().id(), 1U);
    EXPECT_EQ(students.back().id(), 5U);
    lsd_radix_sort(students, [](const Student& s) { return s.balance(); });
    EXPECT_EQ(students.front().balance(), -200LL);
    EXPECT_TRUE(students.front().isDebtor());
    EXPECT_EQ(students.back().balance(), 120LL);
}

TEST(LsdRadixSortTest, IsStable) {
    std::vector<Student> students = sampleStudents();
    shell_sort(students);
    lsd_radix_sort(students, [](const Student& s) { return s.score(); });
    EXPECT_EQ(students[0].name(), std::string("Глеб"));
    EXPECT_EQ(students[1].name(), std::string("Борис"));
    EXPECT_EQ(students[2].name(), std::string("Дарья"));
    EXPECT_EQ(students[3].name(), std::string("Анна"));
    EXPECT_EQ(students[4].name(), std::string("Вера"));
}

TEST(LsdRadixSortTest, MatchesStableSortOnKeys) {
    std::vector<Student> students;
    std::mt19937 generator(5);
    for (unsigned id = 0; id < 300; ++id) {
        students.emplace_back("s" + std::to_string(id), id, static_cast<int>(generator() % 20), 0);
    }
    std::vector<Student> expected = students;
    std::stable_sort(expected.begin(), expected.end(), [](const Student& a, const Student& b) { return a.score() < b.score(); });
    lsd_radix_sort(students, [](const Student& s) { return s.score(); });
    EXPECT_TRUE(students == expected);
}

TEST(SortingDetailTest, OrderPreservingKeys) {
    EXPECT_TRUE(detail::order_preserving_key<int>(-1) < detail::order_preserving_key<int>(0));
    EXPECT_TRUE(detail::order_preserving_key<int>(5) < detail::order_preserving_key<int>(6));
    EXPECT_EQ(detail::order_preserving_key<unsigned>(7U), 7U);
    EXPECT_EQ(detail::initial_shell_gap(std::ptrdiff_t{100}), std::ptrdiff_t{40});
    EXPECT_EQ(detail::initial_shell_gap(std::ptrdiff_t{0}), std::ptrdiff_t{1});
    EXPECT_EQ(IdentityKey()(5), 5);
}
