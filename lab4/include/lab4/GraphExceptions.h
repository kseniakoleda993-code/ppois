#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

namespace lab4 {

/// Базовое исключение контейнера «граф».
class GraphException : public std::runtime_error {
public:
    explicit GraphException(const std::string& message) : std::runtime_error(message) {}
};

/// Вершина с таким номером отсутствует в графе.
class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(std::size_t vertex)
        : GraphException("Вершина не найдена: " + std::to_string(vertex)) {}
};

/// Ребро между вершинами отсутствует в графе.
class EdgeNotFoundException : public GraphException {
public:
    EdgeNotFoundException(std::size_t first, std::size_t second)
        : GraphException("Ребро не найдено: " + std::to_string(first) + " - " + std::to_string(second)) {}
};

/// Такое ребро уже есть (кратные рёбра запрещены).
class DuplicateEdgeException : public GraphException {
public:
    DuplicateEdgeException(std::size_t first, std::size_t second)
        : GraphException("Ребро уже существует: " + std::to_string(first) + " - " + std::to_string(second)) {}
};

/// Петли (ребро из вершины в себя) запрещены.
class SelfLoopException : public GraphException {
public:
    explicit SelfLoopException(std::size_t vertex)
        : GraphException("Петля недопустима в вершине " + std::to_string(vertex)) {}
};

/// Итератор не указывает на элемент графа (например, равен end()).
class InvalidIteratorException : public GraphException {
public:
    InvalidIteratorException() : GraphException("Недопустимый итератор") {}
};

}  // namespace lab4
