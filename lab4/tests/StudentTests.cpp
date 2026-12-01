#include <gtest/gtest.h>

#include <sstream>

#include "lab4/Student.h"

using namespace lab4;

TEST(StudentTest, StoresData) {
    const Student student("Анна", 7, 85, -20);
    EXPECT_EQ(student.name(), std::string("Анна"));
    EXPECT_EQ(student.id(), 7U);
    EXPECT_EQ(student.score(), 85);
    EXPECT_EQ(student.balance(), -20LL);
    EXPECT_TRUE(student.isDebtor());
    EXPECT_FALSE(Student("Борис", 1, 50, 0).isDebtor());
}

TEST(StudentTest, InvalidDataIsRejected) {
    EXPECT_THROW(Student("", 1, 50, 0), InvalidStudentException);
    EXPECT_THROW(Student("A", 1, -1, 0), InvalidStudentException);
    EXPECT_THROW(Student("A", 1, 101, 0), InvalidStudentException);
    EXPECT_NO_THROW(Student("A", 1, 100, 0));
}

TEST(StudentTest, OrderingAndEquality) {
    const Student first("Анна", 1, 50, 0);
    const Student second("Борис", 1, 50, 0);
    const Student sameNameLaterId("Анна", 2, 50, 0);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(first < sameNameLaterId);
    EXPECT_FALSE(second < first);
    EXPECT_TRUE(first == Student("Анна", 1, 50, 0));
    EXPECT_FALSE(first == second);
}

TEST(StudentTest, StreamOutput) {
    std::ostringstream out;
    out << Student("Анна", 7, 85, -20);
    EXPECT_EQ(out.str(), std::string("Анна(#7, балл 85, баланс -20)"));
}
