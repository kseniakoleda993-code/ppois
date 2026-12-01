#include "GraphMenu.h"

#include <istream>
#include <iterator>
#include <ostream>

namespace lab4 {

namespace {
const char* yesNo(bool value) { return value ? "да" : "нет"; }
}  // namespace

GraphMenu::GraphMenu(std::istream& in, std::ostream& out) : in_(in), out_(out) {}

void GraphMenu::run() {
    Menu menu("Неориентированный граф (упорядоченные списки рёбер)", in_, out_);
    buildMenu(menu);
    menu.run();
}

void GraphMenu::buildMenu(Menu& menu) {
    menu.addItem("Загрузить пример графа", [this] { loadExample(); });
    menu.addItem("Добавить вершину", [this] { addVertex(); });
    menu.addItem("Добавить ребро", [this] { addEdge(); });
    menu.addItem("Удалить вершину по номеру", [this] { removeVertex(); });
    menu.addItem("Удалить ребро по номерам вершин", [this] { removeEdge(); });
    menu.addItem("Удалить вершину через итератор", [this] { eraseVertexByIterator(); });
    menu.addItem("Удалить ребро через итератор", [this] { eraseEdgeByIterator(); });
    menu.addItem("Показать граф (operator<<)", [this] { showGraph(); });
    buildIterationMenu(menu);
}

void GraphMenu::buildIterationMenu(Menu& menu) {
    menu.addItem("Степени вершины и ребра, число вершин и рёбер", [this] { showDegrees(); });
    menu.addItem("Проверить наличие вершины и ребра", [this] { checkPresence(); });
    menu.addItem("Перебор вершин (прямой и обратный)", [this] { listVertices(); });
    menu.addItem("Перебор рёбер (прямой и обратный)", [this] { listEdges(); });
    menu.addItem("Рёбра, инцидентные вершине (прямой и обратный)", [this] { listIncident(); });
    menu.addItem("Вершины, смежные вершине (прямой и обратный)", [this] { listAdjacent(); });
    menu.addItem("Копия графа и сравнение (==, <)", [this] { copyAndCompare(); });
    menu.addItem("Очистить граф", [this] { clearGraph(); });
}

GraphMenu::StringGraph::vertex_id GraphMenu::askId(const std::string& message) {
    const long long value = promptValue<long long>(in_, out_, message);
    if (value < 0) {
        throw std::runtime_error("Номер вершины не может быть отрицательным");
    }
    return static_cast<StringGraph::vertex_id>(value);
}

void GraphMenu::loadExample() {
    graph_.clear();
    const auto a = graph_.add_vertex("A");
    const auto b = graph_.add_vertex("B");
    const auto c = graph_.add_vertex("C");
    const auto d = graph_.add_vertex("D");
    graph_.add_edge(a, b);
    graph_.add_edge(a, c);
    graph_.add_edge(b, c);
    graph_.add_edge(c, d);
    out_ << "Загружен граф: " << graph_ << "\n";
}

void GraphMenu::addVertex() {
    const std::string value = promptLine(in_, out_, "Значение вершины: ");
    out_ << "Добавлена вершина с номером " << graph_.add_vertex(value) << "\n";
}

void GraphMenu::addEdge() {
    const auto first = askId("Номер первой вершины: ");
    graph_.add_edge(first, askId("Номер второй вершины: "));
    out_ << "Ребро добавлено\n";
}

void GraphMenu::removeVertex() {
    graph_.remove_vertex(askId("Номер вершины: "));
    out_ << "Вершина удалена вместе с рёбрами\n";
}

void GraphMenu::removeEdge() {
    const auto first = askId("Номер первой вершины: ");
    graph_.remove_edge(first, askId("Номер второй вершины: "));
    out_ << "Ребро удалено\n";
}

void GraphMenu::eraseVertexByIterator() {
    const auto next = graph_.erase_vertex(graph_.find_vertex(askId("Номер вершины: ")));
    out_ << "Вершина удалена";
    out_ << (next == graph_.vertex_end() ? ", следующей нет\n" : ", следующая: " + *next + "\n");
}

void GraphMenu::eraseEdgeByIterator() {
    const auto first = askId("Номер первой вершины: ");
    const auto next = graph_.erase_edge(graph_.find_edge(first, askId("Номер второй вершины: ")));
    out_ << "Ребро удалено";
    out_ << (next == graph_.edge_end() ? ", следующего нет\n" : ", следующее: " + std::to_string(next->first) + "-" +
                                                                    std::to_string(next->second) + "\n");
}

void GraphMenu::showGraph() { out_ << graph_ << "\n"; }

void GraphMenu::showDegrees() {
    out_ << "Вершин: " << graph_.vertex_count() << ", рёбер: " << graph_.edge_count() << "\n";
    const auto vertex = askId("Номер вершины: ");
    out_ << "Степень вершины " << vertex << ": " << graph_.degree(vertex) << "\n";
    const auto first = askId("Ребро, первая вершина: ");
    const auto second = askId("Ребро, вторая вершина: ");
    out_ << "Степень ребра " << first << "-" << second << ": " << graph_.edge_degree(first, second) << "\n";
}

void GraphMenu::checkPresence() {
    const auto vertex = askId("Номер вершины: ");
    out_ << "Вершина есть: " << yesNo(graph_.has_vertex(vertex)) << "\n";
    const auto first = askId("Ребро, первая вершина: ");
    const auto second = askId("Ребро, вторая вершина: ");
    out_ << "Ребро есть: " << yesNo(graph_.has_edge(first, second)) << "\n";
}

void GraphMenu::listVertices() {
    out_ << "Прямой порядок:";
    for (auto it = graph_.vertex_cbegin(); it != graph_.vertex_cend(); ++it) {
        out_ << " " << it.id() << ":" << *it;
    }
    out_ << "\nОбратный порядок:";
    for (auto it = graph_.vertex_crbegin(); it != graph_.vertex_crend(); ++it) {
        out_ << " " << *it;
    }
    out_ << "\n";
}

void GraphMenu::listEdges() {
    out_ << "Прямой порядок:";
    for (auto it = graph_.edge_cbegin(); it != graph_.edge_cend(); ++it) {
        out_ << " " << it->first << "-" << it->second;
    }
    out_ << "\nОбратный порядок:";
    for (auto it = graph_.edge_crbegin(); it != graph_.edge_crend(); ++it) {
        out_ << " " << it->first << "-" << it->second;
    }
    out_ << "\n";
}

void GraphMenu::listIncident() {
    const auto vertex = askId("Номер вершины: ");
    if (!graph_.has_vertex(vertex)) {
        throw VertexNotFoundException(vertex);
    }
    out_ << "Прямой порядок:";
    for (auto it = graph_.incident_cbegin(vertex); it != graph_.incident_cend(vertex); ++it) {
        out_ << " " << it->first << "-" << it->second;
    }
    out_ << "\nОбратный порядок:";
    for (auto it = graph_.incident_crbegin(vertex); it != graph_.incident_crend(vertex); ++it) {
        out_ << " " << it->first << "-" << it->second;
    }
    out_ << "\n";
}

void GraphMenu::listAdjacent() {
    const auto vertex = askId("Номер вершины: ");
    if (!graph_.has_vertex(vertex)) {
        throw VertexNotFoundException(vertex);
    }
    out_ << "Прямой порядок:";
    for (auto it = graph_.adjacent_cbegin(vertex); it != graph_.adjacent_cend(vertex); ++it) {
        out_ << " " << it.id() << ":" << *it;
    }
    out_ << "\nОбратный порядок:";
    for (auto it = graph_.adjacent_crbegin(vertex); it != graph_.adjacent_crend(vertex); ++it) {
        out_ << " " << *it;
    }
    out_ << "\n";
}

void GraphMenu::copyAndCompare() {
    StringGraph copy(graph_);
    out_ << "Копия равна оригиналу: " << yesNo(copy == graph_) << "\n";
    copy.add_vertex("лишняя");
    out_ << "После добавления вершины в копию равна: " << yesNo(copy == graph_)
         << ", оригинал меньше копии: " << yesNo(graph_ < copy) << "\n";
}

void GraphMenu::clearGraph() {
    graph_.clear();
    out_ << "Граф очищен, пуст: " << yesNo(graph_.empty()) << "\n";
}

}  // namespace lab4
