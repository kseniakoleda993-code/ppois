#pragma once

#include <ostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>

namespace lab4 {

inline constexpr int kMinScore = 0;
inline constexpr int kMaxScore = 100;

/// Некорректные данные студента.
class InvalidStudentException : public std::invalid_argument {
public:
    explicit InvalidStudentException(const std::string& details)
        : std::invalid_argument("Некорректные данные студента: " + details) {}
};

/// Пользовательский класс для демонстрации сортировки: имя, номер, балл и баланс счёта (может быть отрицательным).
class Student {
public:
    Student(std::string name, unsigned id, int score, long long balance)
        : name_(std::move(name)), id_(id), score_(score), balance_(balance) {
        if (name_.empty()) {
            throw InvalidStudentException("пустое имя");
        }
        if (score_ < kMinScore || score_ > kMaxScore) {
            throw InvalidStudentException("балл вне диапазона 0..100");
        }
    }

    const std::string& name() const { return name_; }
    unsigned id() const { return id_; }
    int score() const { return score_; }
    long long balance() const { return balance_; }
    bool isDebtor() const { return balance_ < 0; }

    /// Естественный порядок: по имени, затем по номеру.
    bool operator<(const Student& other) const { return std::tie(name_, id_) < std::tie(other.name_, other.id_); }
    bool operator==(const Student& other) const {
        return name_ == other.name_ && id_ == other.id_ && score_ == other.score_ && balance_ == other.balance_;
    }

private:
    std::string name_;
    unsigned id_;
    int score_;
    long long balance_;
};

inline std::ostream& operator<<(std::ostream& out, const Student& student) {
    return out << student.name() << "(#" << student.id() << ", балл " << student.score() << ", баланс "
               << student.balance() << ")";
}

}  // namespace lab4
