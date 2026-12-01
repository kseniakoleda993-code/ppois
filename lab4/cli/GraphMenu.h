#pragma once

#include <iosfwd>
#include <string>

#include "Menu.h"
#include "lab4/Graph.h"

namespace lab4 {

/// Консольное меню демонстрации контейнера «неориентированный граф» (вершины хранят строки).
class GraphMenu {
public:
    /// @param in поток ввода
    /// @param out поток вывода
    GraphMenu(std::istream& in, std::ostream& out);

    /// Запускает меню.
    void run();

private:
    using StringGraph = Graph<std::string>;

    void buildMenu(Menu& menu);
    void buildIterationMenu(Menu& menu);
    void loadExample();
    void addVertex();
    void addEdge();
    void removeVertex();
    void removeEdge();
    void eraseVertexByIterator();
    void eraseEdgeByIterator();
    void showGraph();
    void showDegrees();
    void checkPresence();
    void listVertices();
    void listEdges();
    void listIncident();
    void listAdjacent();
    void copyAndCompare();
    void clearGraph();
    StringGraph::vertex_id askId(const std::string& message);

    std::istream& in_;
    std::ostream& out_;
    StringGraph graph_;
};

}  // namespace lab4
