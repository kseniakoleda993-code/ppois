#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

#include "lab4/Graph.h"
#include "lab4/Student.h"

using namespace lab4;

namespace {
using StringGraph = Graph<std::string>;

/// Граф: вершины A(0), B(1), C(2), D(3); рёбра A-B, A-C, B-C, C-D.
StringGraph makeGraph() {
    StringGraph graph;
    const auto a = graph.add_vertex("A");
    const auto b = graph.add_vertex("B");
    const auto c = graph.add_vertex("C");
    const auto d = graph.add_vertex("D");
    graph.add_edge(a, b);
    graph.add_edge(c, a);
    graph.add_edge(b, c);
    graph.add_edge(c, d);
    return graph;
}
}  // namespace

TEST(GraphTypesTest, PublicAliasesAreDefined) {
    EXPECT_TRUE((std::is_same<StringGraph::value_type, std::string>::value));
    EXPECT_TRUE((std::is_same<StringGraph::size_type, std::size_t>::value));
    EXPECT_TRUE((std::is_same<StringGraph::reference, std::string&>::value));
    EXPECT_TRUE((std::is_same<StringGraph::const_reference, const std::string&>::value));
    EXPECT_TRUE((std::is_same<StringGraph::edge_type, std::pair<std::size_t, std::size_t>>::value));
    EXPECT_TRUE((std::is_same<StringGraph::difference_type, std::ptrdiff_t>::value));
    EXPECT_TRUE((std::is_same<StringGraph::pointer, std::string*>::value));
    EXPECT_TRUE((std::is_same<StringGraph::const_pointer, const std::string*>::value));
}

TEST(GraphTest, DefaultGraphIsEmpty) {
    const StringGraph graph;
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.vertex_count(), static_cast<std::size_t>(0));
    EXPECT_EQ(graph.edge_count(), static_cast<std::size_t>(0));
}

TEST(GraphTest, AddingVerticesAndAccess) {
    StringGraph graph;
    const auto first = graph.add_vertex("X");
    const auto second = graph.add_vertex("Y");
    EXPECT_EQ(first, static_cast<std::size_t>(0));
    EXPECT_EQ(second, static_cast<std::size_t>(1));
    EXPECT_EQ(graph.at(second), std::string("Y"));
    graph.at(first) = "Z";
    const StringGraph& view = graph;
    EXPECT_EQ(view.at(first), std::string("Z"));
    EXPECT_TRUE(graph.has_vertex(first));
    EXPECT_FALSE(graph.has_vertex(99));
    EXPECT_FALSE(graph.empty());
    EXPECT_THROW(graph.at(99), VertexNotFoundException);
    EXPECT_THROW(view.at(99), VertexNotFoundException);
}

TEST(GraphTest, AddingEdgesAndPresence) {
    StringGraph graph = makeGraph();
    EXPECT_EQ(graph.edge_count(), static_cast<std::size_t>(4));
    EXPECT_TRUE(graph.has_edge(0, 1));
    EXPECT_TRUE(graph.has_edge(1, 0));
    EXPECT_FALSE(graph.has_edge(0, 3));
    EXPECT_FALSE(graph.has_edge(0, 99));
}

TEST(GraphTest, EdgeErrors) {
    StringGraph graph = makeGraph();
    EXPECT_THROW(graph.add_edge(0, 99), VertexNotFoundException);
    EXPECT_THROW(graph.add_edge(99, 0), VertexNotFoundException);
    EXPECT_THROW(graph.add_edge(1, 1), SelfLoopException);
    EXPECT_THROW(graph.add_edge(0, 1), DuplicateEdgeException);
    EXPECT_THROW(graph.add_edge(1, 0), DuplicateEdgeException);
    EXPECT_EQ(graph.edge_count(), static_cast<std::size_t>(4));
}

TEST(GraphTest, AllGraphExceptionsShareBase) {
    EXPECT_THROW(StringGraph().at(0), GraphException);
    try {
        StringGraph graph = makeGraph();
        graph.remove_edge(0, 3);
    } catch (const GraphException& error) {
        EXPECT_NE(std::string(error.what()).find("0 - 3"), std::string::npos);
    }
    EXPECT_THROW(throw InvalidIteratorException(), GraphException);
}

TEST(GraphTest, DegreesOfVerticesAndEdges) {
    const StringGraph graph = makeGraph();
    EXPECT_EQ(graph.degree(0), static_cast<std::size_t>(2));
    EXPECT_EQ(graph.degree(2), static_cast<std::size_t>(3));
    EXPECT_EQ(graph.degree(3), static_cast<std::size_t>(1));
    EXPECT_EQ(graph.edge_degree(0, 1), static_cast<std::size_t>(2));
    EXPECT_EQ(graph.edge_degree(1, 0), static_cast<std::size_t>(2));
    EXPECT_EQ(graph.edge_degree(0, 2), static_cast<std::size_t>(3));
    EXPECT_THROW(graph.degree(99), VertexNotFoundException);
    EXPECT_THROW(graph.edge_degree(0, 3), EdgeNotFoundException);
}

TEST(GraphTest, DegreesByIterators) {
    const StringGraph graph = makeGraph();
    EXPECT_EQ(graph.degree(graph.find_vertex(2)), static_cast<std::size_t>(3));
    EXPECT_EQ(graph.edge_degree(graph.find_edge(2, 3)), static_cast<std::size_t>(2));
}

TEST(GraphTest, RemovingVertexRemovesItsEdges) {
    StringGraph graph = makeGraph();
    graph.remove_vertex(2);
    EXPECT_FALSE(graph.has_vertex(2));
    EXPECT_EQ(graph.vertex_count(), static_cast<std::size_t>(3));
    EXPECT_EQ(graph.edge_count(), static_cast<std::size_t>(1));
    EXPECT_TRUE(graph.has_edge(0, 1));
    EXPECT_THROW(graph.remove_vertex(2), VertexNotFoundException);
}

TEST(GraphTest, RemovingEdge) {
    StringGraph graph = makeGraph();
    graph.remove_edge(1, 0);
    EXPECT_FALSE(graph.has_edge(0, 1));
    EXPECT_EQ(graph.edge_count(), static_cast<std::size_t>(3));
    EXPECT_THROW(graph.remove_edge(0, 1), EdgeNotFoundException);
    EXPECT_THROW(graph.remove_edge(5, 6), EdgeNotFoundException);
    EXPECT_THROW(graph.remove_edge(0, 99), EdgeNotFoundException);
}

TEST(GraphTest, ErasingVertexByIterator) {
    StringGraph graph = makeGraph();
    const auto next = graph.erase_vertex(graph.find_vertex(1));
    EXPECT_EQ(*next, std::string("C"));
    EXPECT_FALSE(graph.has_vertex(1));
    EXPECT_FALSE(graph.has_edge(0, 1));
    EXPECT_TRUE(graph.has_edge(0, 2));
    const auto last = graph.erase_vertex(graph.find_vertex(3));
    EXPECT_TRUE(last == graph.vertex_end());
    EXPECT_THROW(graph.erase_vertex(graph.vertex_end()), InvalidIteratorException);
}

TEST(GraphTest, ErasingEdgeByIterator) {
    StringGraph graph = makeGraph();
    const auto next = graph.erase_edge(graph.find_edge(0, 1));
    EXPECT_EQ(next->first, static_cast<std::size_t>(0));
    EXPECT_EQ(next->second, static_cast<std::size_t>(2));
    EXPECT_FALSE(graph.has_edge(0, 1));
    const auto last = graph.erase_edge(graph.find_edge(2, 3));
    EXPECT_TRUE(last == graph.edge_end());
    EXPECT_THROW(graph.erase_edge(graph.edge_end()), InvalidIteratorException);
}

TEST(GraphTest, FindingVerticesAndEdges) {
    StringGraph graph = makeGraph();
    EXPECT_TRUE(graph.find_vertex(99) == graph.vertex_end());
    EXPECT_EQ(*graph.find_vertex(1), std::string("B"));
    EXPECT_TRUE(graph.find_edge(0, 3) == graph.edge_end());
    EXPECT_EQ(graph.find_edge(1, 0)->second, static_cast<std::size_t>(1));
    const StringGraph& view = graph;
    EXPECT_TRUE(view.find_vertex(99) == view.vertex_end());
    EXPECT_TRUE(view.find_edge(0, 3) == view.edge_end());
    EXPECT_EQ(*view.find_vertex(2), std::string("C"));
}

TEST(GraphTest, CopyConstructorMakesIndependentCopy) {
    StringGraph original = makeGraph();
    StringGraph copy(original);
    EXPECT_TRUE(copy == original);
    copy.remove_vertex(0);
    copy.at(1) = "changed";
    EXPECT_EQ(original.vertex_count(), static_cast<std::size_t>(4));
    EXPECT_EQ(original.at(1), std::string("B"));
    EXPECT_TRUE(copy != original);
}

TEST(GraphTest, CopyAssignment) {
    const StringGraph original = makeGraph();
    StringGraph target;
    target.add_vertex("old");
    target = original;
    EXPECT_TRUE(target == original);
    StringGraph& self = target;
    target = self;
    EXPECT_TRUE(target == original);
    target.add_vertex("new");
    EXPECT_EQ(original.vertex_count(), static_cast<std::size_t>(4));
}

TEST(GraphTest, MoveSwapAndClear) {
    StringGraph first = makeGraph();
    StringGraph moved(std::move(first));
    EXPECT_EQ(moved.vertex_count(), static_cast<std::size_t>(4));
    StringGraph assigned;
    assigned = std::move(moved);
    EXPECT_EQ(assigned.edge_count(), static_cast<std::size_t>(4));
    StringGraph other;
    other.add_vertex("solo");
    assigned.swap(other);
    EXPECT_EQ(assigned.vertex_count(), static_cast<std::size_t>(1));
    EXPECT_EQ(other.vertex_count(), static_cast<std::size_t>(4));
    other.clear();
    EXPECT_TRUE(other.empty());
    EXPECT_EQ(other.edge_count(), static_cast<std::size_t>(0));
    EXPECT_EQ(other.add_vertex("again"), static_cast<std::size_t>(0));
}

TEST(GraphTest, EqualityAndOrdering) {
    const StringGraph first = makeGraph();
    StringGraph second = makeGraph();
    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(first >= second);
    EXPECT_FALSE(first < second);
    second.add_vertex("E");
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(second > first);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(second >= first);
    EXPECT_TRUE(first != second);
}

TEST(GraphTest, OrderingByEdgesWhenVerticesEqual) {
    StringGraph first = makeGraph();
    StringGraph second = makeGraph();
    first.remove_edge(0, 1);
    EXPECT_TRUE(second < first);
    EXPECT_FALSE(first < second);
}

TEST(GraphTest, StreamOutputUsesIterators) {
    std::ostringstream out;
    out << makeGraph();
    EXPECT_EQ(out.str(), std::string("Graph{vertices: [A, B, C, D], edges: [A-B, A-C, B-C, C-D]}"));
    std::ostringstream empty;
    empty << StringGraph();
    EXPECT_EQ(empty.str(), std::string("Graph{vertices: [], edges: []}"));
}

TEST(GraphTest, WorksWithOtherValueTypes) {
    Graph<int> numbers;
    const auto one = numbers.add_vertex(10);
    const auto two = numbers.add_vertex(20);
    numbers.add_edge(one, two);
    EXPECT_EQ(numbers.at(two), 20);
    Graph<int> copy(numbers);
    EXPECT_TRUE(copy == numbers);
    Graph<Student> students;
    const auto anna = students.add_vertex(Student("Анна", 1, 90, 0));
    const auto boris = students.add_vertex(Student("Борис", 2, 70, -5));
    students.add_edge(anna, boris);
    std::ostringstream out;
    out << students;
    EXPECT_NE(out.str().find("Анна(#1"), std::string::npos);
    EXPECT_TRUE(students.at(boris).isDebtor());
}
