#include <gtest/gtest.h>

#include <algorithm>
#include <iterator>
#include <string>
#include <type_traits>
#include <vector>

#include "lab4/Graph.h"

using namespace lab4;

namespace {
using StringGraph = Graph<std::string>;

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

template <typename Iterator>
std::vector<std::string> collectValues(Iterator first, Iterator last) {
    std::vector<std::string> result;
    for (; first != last; ++first) {
        result.push_back(*first);
    }
    return result;
}

template <typename Iterator>
std::vector<std::string> collectEdges(Iterator first, Iterator last) {
    std::vector<std::string> result;
    for (; first != last; ++first) {
        result.push_back(std::to_string(first->first) + "-" + std::to_string(first->second));
    }
    return result;
}

using Strings = std::vector<std::string>;
}  // namespace

TEST(IteratorCategoryTest, AllIteratorsAreBidirectional) {
    using bidirectional = std::bidirectional_iterator_tag;
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::vertex_iterator>::iterator_category, bidirectional>::value));
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::const_edge_iterator>::iterator_category, bidirectional>::value));
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::incident_iterator>::iterator_category, bidirectional>::value));
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::const_adjacent_iterator>::iterator_category, bidirectional>::value));
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::const_vertex_iterator>::reference, const std::string&>::value));
    EXPECT_TRUE((std::is_same<std::iterator_traits<StringGraph::vertex_iterator>::pointer, std::string*>::value));
}

TEST(VertexIteratorTest, ForwardAndBackward) {
    StringGraph graph = makeGraph();
    EXPECT_TRUE((collectValues(graph.vertex_begin(), graph.vertex_end()) == Strings{"A", "B", "C", "D"}));
    auto it = graph.vertex_end();
    --it;
    EXPECT_EQ(*it, std::string("D"));
    EXPECT_EQ(it.id(), static_cast<std::size_t>(3));
    auto previous = it--;
    EXPECT_EQ(*previous, std::string("D"));
    EXPECT_EQ(*it, std::string("C"));
}

TEST(VertexIteratorTest, PostIncrementArrowAndModification) {
    StringGraph graph = makeGraph();
    auto it = graph.vertex_begin();
    auto old = it++;
    EXPECT_EQ(*old, std::string("A"));
    EXPECT_EQ(it->size(), static_cast<std::size_t>(1));
    *it = "changed";
    EXPECT_EQ(graph.at(1), std::string("changed"));
    it->append("!");
    EXPECT_EQ(graph.at(1), std::string("changed!"));
}

TEST(VertexIteratorTest, ConstAndConversions) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    EXPECT_TRUE((collectValues(view.vertex_cbegin(), view.vertex_cend()) == Strings{"A", "B", "C", "D"}));
    StringGraph::const_vertex_iterator converted = graph.vertex_begin();
    EXPECT_TRUE(converted == graph.vertex_cbegin());
    EXPECT_TRUE(graph.vertex_begin() == view.vertex_begin());
    EXPECT_TRUE(graph.vertex_begin() != graph.vertex_end());
    auto constIt = view.vertex_begin();
    EXPECT_EQ(constIt->size(), static_cast<std::size_t>(1));
    auto old = constIt++;
    EXPECT_EQ(*old, std::string("A"));
    ++constIt;
    --constIt;
    EXPECT_EQ(*constIt, std::string("B"));
    --constIt;
    EXPECT_EQ(*constIt, std::string("A"));
}

TEST(VertexIteratorTest, ReverseIterators) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    EXPECT_TRUE((collectValues(graph.vertex_rbegin(), graph.vertex_rend()) == Strings{"D", "C", "B", "A"}));
    EXPECT_TRUE((collectValues(view.vertex_rbegin(), view.vertex_rend()) == Strings{"D", "C", "B", "A"}));
    EXPECT_TRUE((collectValues(view.vertex_crbegin(), view.vertex_crend()) == Strings{"D", "C", "B", "A"}));
}

TEST(VertexIteratorTest, EmptyGraphAndDefaultIterators) {
    StringGraph graph;
    EXPECT_TRUE(graph.vertex_begin() == graph.vertex_end());
    EXPECT_TRUE(graph.vertex_rbegin() == graph.vertex_rend());
    StringGraph::vertex_iterator first;
    StringGraph::vertex_iterator second;
    EXPECT_TRUE(first == second);
}

TEST(EdgeIteratorTest, ForwardInSortedOrder) {
    StringGraph graph = makeGraph();
    EXPECT_TRUE((collectEdges(graph.edge_begin(), graph.edge_end()) == Strings{"0-1", "0-2", "1-2", "2-3"}));
    EXPECT_EQ(std::distance(graph.edge_begin(), graph.edge_end()), 4);
}

TEST(EdgeIteratorTest, BackwardPostfixAndConversions) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    auto it = graph.edge_end();
    auto last = --it;
    EXPECT_EQ(last->second, static_cast<std::size_t>(3));
    auto old = it--;
    EXPECT_EQ(old->first, static_cast<std::size_t>(2));
    EXPECT_EQ((*it).first, static_cast<std::size_t>(1));
    auto forward = graph.edge_begin();
    auto before = forward++;
    EXPECT_EQ(before->second, static_cast<std::size_t>(1));
    StringGraph::const_edge_iterator converted = graph.edge_begin();
    EXPECT_TRUE(converted == view.edge_cbegin());
    EXPECT_TRUE(graph.edge_begin() == view.edge_begin());
    EXPECT_TRUE(graph.edge_begin() != graph.edge_end());
}

TEST(EdgeIteratorTest, ReverseAndConstReverse) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    EXPECT_TRUE((collectEdges(graph.edge_rbegin(), graph.edge_rend()) == Strings{"2-3", "1-2", "0-2", "0-1"}));
    EXPECT_TRUE((collectEdges(view.edge_rbegin(), view.edge_rend()) == Strings{"2-3", "1-2", "0-2", "0-1"}));
    EXPECT_TRUE((collectEdges(view.edge_crbegin(), view.edge_crend()) == Strings{"2-3", "1-2", "0-2", "0-1"}));
    StringGraph::edge_iterator defaultEdge;
    StringGraph::edge_iterator otherDefault;
    EXPECT_TRUE(defaultEdge == otherDefault);
}

TEST(IncidentIteratorTest, ForwardForEachVertex) {
    StringGraph graph = makeGraph();
    EXPECT_TRUE((collectEdges(graph.incident_begin(0), graph.incident_end(0)) == Strings{"0-1", "0-2"}));
    EXPECT_TRUE((collectEdges(graph.incident_begin(1), graph.incident_end(1)) == Strings{"0-1", "1-2"}));
    EXPECT_TRUE((collectEdges(graph.incident_begin(2), graph.incident_end(2)) == Strings{"0-2", "1-2", "2-3"}));
    EXPECT_TRUE((collectEdges(graph.incident_begin(3), graph.incident_end(3)) == Strings{"2-3"}));
}

TEST(IncidentIteratorTest, ReverseAndConst) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    EXPECT_TRUE((collectEdges(graph.incident_rbegin(2), graph.incident_rend(2)) == Strings{"2-3", "1-2", "0-2"}));
    EXPECT_TRUE((collectEdges(view.incident_rbegin(2), view.incident_rend(2)) == Strings{"2-3", "1-2", "0-2"}));
    EXPECT_TRUE((collectEdges(view.incident_crbegin(2), view.incident_crend(2)) == Strings{"2-3", "1-2", "0-2"}));
    EXPECT_TRUE((collectEdges(view.incident_cbegin(1), view.incident_cend(1)) == Strings{"0-1", "1-2"}));
    EXPECT_TRUE((collectEdges(view.incident_begin(1), view.incident_end(1)) == Strings{"0-1", "1-2"}));
}

TEST(IncidentIteratorTest, StepsOtherEndAndConversions) {
    StringGraph graph = makeGraph();
    auto it = graph.incident_begin(2);
    EXPECT_EQ(it.other(), static_cast<std::size_t>(0));
    auto old = it++;
    EXPECT_EQ(old->first, static_cast<std::size_t>(0));
    EXPECT_EQ(it.other(), static_cast<std::size_t>(1));
    ++it;
    EXPECT_EQ(it.other(), static_cast<std::size_t>(3));
    auto before = it--;
    EXPECT_EQ(before->second, static_cast<std::size_t>(3));
    EXPECT_EQ((*it).first, static_cast<std::size_t>(1));
    StringGraph::const_incident_iterator converted = graph.incident_begin(2);
    EXPECT_TRUE(converted == graph.incident_cbegin(2));
    EXPECT_TRUE(graph.incident_begin(2) != graph.incident_end(2));
}

TEST(IncidentIteratorTest, IsolatedVertexAndErrors) {
    StringGraph graph = makeGraph();
    const auto lonely = graph.add_vertex("lonely");
    EXPECT_TRUE(graph.incident_begin(lonely) == graph.incident_end(lonely));
    EXPECT_THROW(graph.incident_begin(99), VertexNotFoundException);
    EXPECT_THROW(graph.incident_end(99), VertexNotFoundException);
    StringGraph::incident_iterator first;
    StringGraph::incident_iterator second;
    EXPECT_TRUE(first == second);
}

TEST(IncidentIteratorTest, ReflectsRemovedEdges) {
    StringGraph graph = makeGraph();
    graph.remove_edge(1, 2);
    EXPECT_TRUE((collectEdges(graph.incident_begin(2), graph.incident_end(2)) == Strings{"0-2", "2-3"}));
    EXPECT_EQ(std::distance(graph.incident_begin(2), graph.incident_end(2)), 2);
}

TEST(AdjacentIteratorTest, ForwardAndReverseValues) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    EXPECT_TRUE((collectValues(graph.adjacent_begin(2), graph.adjacent_end(2)) == Strings{"A", "B", "D"}));
    EXPECT_TRUE((collectValues(graph.adjacent_rbegin(2), graph.adjacent_rend(2)) == Strings{"D", "B", "A"}));
    EXPECT_TRUE((collectValues(view.adjacent_begin(0), view.adjacent_end(0)) == Strings{"B", "C"}));
    EXPECT_TRUE((collectValues(view.adjacent_cbegin(1), view.adjacent_cend(1)) == Strings{"A", "C"}));
    EXPECT_TRUE((collectValues(view.adjacent_rbegin(1), view.adjacent_rend(1)) == Strings{"C", "A"}));
    EXPECT_TRUE((collectValues(view.adjacent_crbegin(3), view.adjacent_crend(3)) == Strings{"C"}));
}

TEST(AdjacentIteratorTest, IdsArrowAndModification) {
    StringGraph graph = makeGraph();
    auto it = graph.adjacent_begin(3);
    EXPECT_EQ(it.id(), static_cast<std::size_t>(2));
    EXPECT_EQ(it->size(), static_cast<std::size_t>(1));
    *it = "renamed";
    EXPECT_EQ(graph.at(2), std::string("renamed"));
    auto old = it++;
    EXPECT_EQ(*old, std::string("renamed"));
    EXPECT_TRUE(it == graph.adjacent_end(3));
    auto before = it--;
    EXPECT_TRUE(before == graph.adjacent_end(3));
    --before;
    EXPECT_EQ(before.id(), static_cast<std::size_t>(2));
}

TEST(AdjacentIteratorTest, ConstConversionsAndEmpty) {
    StringGraph graph = makeGraph();
    const StringGraph& view = graph;
    StringGraph::const_adjacent_iterator converted = graph.adjacent_begin(0);
    EXPECT_TRUE(converted == view.adjacent_cbegin(0));
    EXPECT_EQ(converted->size(), static_cast<std::size_t>(1));
    auto old = converted++;
    EXPECT_EQ(*old, std::string("B"));
    EXPECT_TRUE(graph.adjacent_begin(0) != graph.adjacent_end(0));
    const auto lonely = graph.add_vertex("lonely");
    EXPECT_TRUE(graph.adjacent_begin(lonely) == graph.adjacent_end(lonely));
    StringGraph::adjacent_iterator first;
    StringGraph::adjacent_iterator second;
    EXPECT_TRUE(first == second);
}

TEST(AlgorithmsTest, StandardAlgorithmsWorkWithIterators) {
    StringGraph graph = makeGraph();
    const auto found = std::find(graph.vertex_begin(), graph.vertex_end(), std::string("C"));
    EXPECT_EQ(found.id(), static_cast<std::size_t>(2));
    EXPECT_EQ(std::count_if(graph.edge_begin(), graph.edge_end(),
                            [](const StringGraph::edge_type& e) { return e.first == 0; }),
              2);
    std::vector<std::string> copy;
    std::copy(graph.adjacent_begin(2), graph.adjacent_end(2), std::back_inserter(copy));
    EXPECT_EQ(copy.size(), static_cast<std::size_t>(3));
    std::for_each(graph.vertex_begin(), graph.vertex_end(), [](std::string& value) { value += "*"; });
    EXPECT_EQ(graph.at(0), std::string("A*"));
    EXPECT_EQ(std::distance(graph.vertex_rbegin(), graph.vertex_rend()), 4);
}
