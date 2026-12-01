#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <ostream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "GraphExceptions.h"

namespace lab4 {

/**
 * @brief Неориентированный граф без петель и кратных рёбер; в вершине хранится значение типа T.
 * @details Представление - упорядоченный список рёбер: все рёбра лежат в одном отсортированном по паре
 * (меньший номер, больший номер) списке. Вершины хранятся отдельно и имеют устойчивые номера (vertex_id).
 * Наружу представление не раскрывается: доступны только методы и итераторы.
 * Степень вершины - число инцидентных ей рёбер. Степень ребра - число рёбер, смежных с ним
 * (имеющих с ним общую вершину), то есть deg(u) + deg(v) - 2.
 * @tparam T тип значения, хранимого в вершине
 */
template <typename T>
class Graph {
public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using vertex_id = std::size_t;
    using edge_type = std::pair<vertex_id, vertex_id>;

private:
    using VertexMap = std::map<vertex_id, T>;
    using EdgeList = std::vector<edge_type>;
    using EdgePosition = typename EdgeList::const_iterator;

    static bool touches(const edge_type& edge, vertex_id vertex) { return edge.first == vertex || edge.second == vertex; }
    static edge_type canonical(vertex_id a, vertex_id b) { return a < b ? edge_type(a, b) : edge_type(b, a); }

public:
    /// Двунаправленный итератор по вершинам (разыменование даёт значение вершины).
    template <bool Const>
    class VertexIter {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = std::conditional_t<Const, const T*, T*>;
        using reference = std::conditional_t<Const, const T&, T&>;

        VertexIter() = default;
        template <bool OtherConst, typename = std::enable_if_t<Const && !OtherConst>>
        VertexIter(const VertexIter<OtherConst>& other) : base_(other.base_) {}

        reference operator*() const { return base_->second; }
        pointer operator->() const { return &base_->second; }
        vertex_id id() const { return base_->first; }
        VertexIter& operator++() {
            ++base_;
            return *this;
        }
        VertexIter operator++(int) {
            VertexIter previous = *this;
            ++base_;
            return previous;
        }
        VertexIter& operator--() {
            --base_;
            return *this;
        }
        VertexIter operator--(int) {
            VertexIter previous = *this;
            --base_;
            return previous;
        }
        friend bool operator==(const VertexIter& lhs, const VertexIter& rhs) { return lhs.base_ == rhs.base_; }
        friend bool operator!=(const VertexIter& lhs, const VertexIter& rhs) { return !(lhs == rhs); }

    private:
        using Base = std::conditional_t<Const, typename VertexMap::const_iterator, typename VertexMap::iterator>;
        explicit VertexIter(Base base) : base_(base) {}
        template <bool>
        friend class VertexIter;
        friend class Graph;

        Base base_{};
    };

    /// Двунаправленный итератор по рёбрам в порядке возрастания пары (меньший, больший номер).
    template <bool Const>
    class EdgeIter {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        EdgeIter() = default;
        template <bool OtherConst, typename = std::enable_if_t<Const && !OtherConst>>
        EdgeIter(const EdgeIter<OtherConst>& other) : base_(other.base_) {}

        reference operator*() const { return *base_; }
        pointer operator->() const { return &*base_; }
        EdgeIter& operator++() {
            ++base_;
            return *this;
        }
        EdgeIter operator++(int) {
            EdgeIter previous = *this;
            ++base_;
            return previous;
        }
        EdgeIter& operator--() {
            --base_;
            return *this;
        }
        EdgeIter operator--(int) {
            EdgeIter previous = *this;
            --base_;
            return previous;
        }
        friend bool operator==(const EdgeIter& lhs, const EdgeIter& rhs) { return lhs.base_ == rhs.base_; }
        friend bool operator!=(const EdgeIter& lhs, const EdgeIter& rhs) { return !(lhs == rhs); }

    private:
        explicit EdgeIter(EdgePosition base) : base_(base) {}
        template <bool>
        friend class EdgeIter;
        friend class Graph;

        EdgePosition base_{};
    };

    /// Двунаправленный итератор по рёбрам, инцидентным заданной вершине.
    template <bool Const>
    class IncidentIter {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        IncidentIter() = default;
        template <bool OtherConst, typename = std::enable_if_t<Const && !OtherConst>>
        IncidentIter(const IncidentIter<OtherConst>& other)
            : first_(other.first_), last_(other.last_), current_(other.current_), vertex_(other.vertex_) {}

        reference operator*() const { return *current_; }
        pointer operator->() const { return &*current_; }
        vertex_id other() const { return current_->first == vertex_ ? current_->second : current_->first; }
        IncidentIter& operator++() {
            do {
                ++current_;
            } while (current_ != last_ && !touches(*current_, vertex_));
            return *this;
        }
        IncidentIter operator++(int) {
            IncidentIter previous = *this;
            ++*this;
            return previous;
        }
        IncidentIter& operator--() {
            do {
                --current_;
            } while (current_ != first_ && !touches(*current_, vertex_));
            return *this;
        }
        IncidentIter operator--(int) {
            IncidentIter previous = *this;
            --*this;
            return previous;
        }
        friend bool operator==(const IncidentIter& lhs, const IncidentIter& rhs) { return lhs.current_ == rhs.current_; }
        friend bool operator!=(const IncidentIter& lhs, const IncidentIter& rhs) { return !(lhs == rhs); }

    private:
        IncidentIter(EdgePosition first, EdgePosition last, EdgePosition current, vertex_id vertex)
            : first_(first), last_(last), current_(current), vertex_(vertex) {}
        template <bool>
        friend class IncidentIter;
        friend class Graph;

        EdgePosition first_{};
        EdgePosition last_{};
        EdgePosition current_{};
        vertex_id vertex_ = 0;
    };

    /// Двунаправленный итератор по вершинам, смежным заданной вершине (разыменование даёт значение вершины).
    template <bool Const>
    class AdjacentIter {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = std::conditional_t<Const, const T*, T*>;
        using reference = std::conditional_t<Const, const T&, T&>;

        AdjacentIter() = default;
        template <bool OtherConst, typename = std::enable_if_t<Const && !OtherConst>>
        AdjacentIter(const AdjacentIter<OtherConst>& other) : incident_(other.incident_), vertices_(other.vertices_) {}

        reference operator*() const { return vertices_->at(incident_.other()); }
        pointer operator->() const { return &vertices_->at(incident_.other()); }
        vertex_id id() const { return incident_.other(); }
        AdjacentIter& operator++() {
            ++incident_;
            return *this;
        }
        AdjacentIter operator++(int) {
            AdjacentIter previous = *this;
            ++incident_;
            return previous;
        }
        AdjacentIter& operator--() {
            --incident_;
            return *this;
        }
        AdjacentIter operator--(int) {
            AdjacentIter previous = *this;
            --incident_;
            return previous;
        }
        friend bool operator==(const AdjacentIter& lhs, const AdjacentIter& rhs) { return lhs.incident_ == rhs.incident_; }
        friend bool operator!=(const AdjacentIter& lhs, const AdjacentIter& rhs) { return !(lhs == rhs); }

    private:
        using MapPointer = std::conditional_t<Const, const VertexMap*, VertexMap*>;
        AdjacentIter(IncidentIter<Const> incident, MapPointer vertices) : incident_(incident), vertices_(vertices) {}
        template <bool>
        friend class AdjacentIter;
        friend class Graph;

        IncidentIter<Const> incident_;
        MapPointer vertices_ = nullptr;
    };

    using vertex_iterator = VertexIter<false>;
    using const_vertex_iterator = VertexIter<true>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;
    using edge_iterator = EdgeIter<false>;
    using const_edge_iterator = EdgeIter<true>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;
    using incident_iterator = IncidentIter<false>;
    using const_incident_iterator = IncidentIter<true>;
    using reverse_incident_iterator = std::reverse_iterator<incident_iterator>;
    using const_reverse_incident_iterator = std::reverse_iterator<const_incident_iterator>;
    using adjacent_iterator = AdjacentIter<false>;
    using const_adjacent_iterator = AdjacentIter<true>;
    using reverse_adjacent_iterator = std::reverse_iterator<adjacent_iterator>;
    using const_reverse_adjacent_iterator = std::reverse_iterator<const_adjacent_iterator>;

    /// Создаёт пустой граф.
    Graph() = default;
    /// Конструктор копирования (глубокая копия вершин и рёбер).
    Graph(const Graph& other) : vertices_(other.vertices_), edges_(other.edges_), next_id_(other.next_id_) {}
    Graph(Graph&& other) = default;
    ~Graph() = default;
    /// Присваивание копированием (через копию и обмен).
    Graph& operator=(const Graph& other) {
        Graph copy(other);
        swap(copy);
        return *this;
    }
    Graph& operator=(Graph&& other) = default;

    void swap(Graph& other) {
        vertices_.swap(other.vertices_);
        edges_.swap(other.edges_);
        std::swap(next_id_, other.next_id_);
    }
    bool empty() const { return vertices_.empty(); }
    void clear() {
        vertices_.clear();
        edges_.clear();
        next_id_ = 0;
    }

    size_type vertex_count() const { return vertices_.size(); }
    size_type edge_count() const { return edges_.size(); }
    bool has_vertex(vertex_id id) const { return vertices_.count(id) != 0; }
    bool has_edge(vertex_id a, vertex_id b) const {
        return std::binary_search(edges_.begin(), edges_.end(), canonical(a, b));
    }
    size_type degree(vertex_id id) const {
        require_vertex(id);
        return static_cast<size_type>(
            std::count_if(edges_.begin(), edges_.end(), [id](const edge_type& edge) { return touches(edge, id); }));
    }
    size_type degree(const_vertex_iterator position) const { return degree(position.id()); }
    size_type edge_degree(vertex_id a, vertex_id b) const {
        if (!has_edge(a, b)) {
            throw EdgeNotFoundException(a, b);
        }
        return degree(a) + degree(b) - 2;
    }
    size_type edge_degree(const_edge_iterator position) const { return edge_degree(position->first, position->second); }

    reference at(vertex_id id) { return find_or_throw(vertices_, id); }
    const_reference at(vertex_id id) const { return find_or_throw(vertices_, id); }

    /// Добавляет вершину и возвращает её номер.
    vertex_id add_vertex(const T& value) {
        const vertex_id id = next_id_++;
        vertices_.emplace(id, value);
        return id;
    }
    /// Добавляет ребро; бросает исключение, если вершины нет, ребро уже есть или это петля.
    void add_edge(vertex_id a, vertex_id b) {
        require_vertex(a);
        require_vertex(b);
        if (a == b) {
            throw SelfLoopException(a);
        }
        const edge_type edge = canonical(a, b);
        auto position = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (position != edges_.end() && *position == edge) {
            throw DuplicateEdgeException(a, b);
        }
        edges_.insert(position, edge);
    }
    void remove_vertex(vertex_id id) {
        require_vertex(id);
        remove_edges_of(id);
        vertices_.erase(id);
    }
    void remove_edge(vertex_id a, vertex_id b) {
        const edge_type edge = canonical(a, b);
        auto position = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (position == edges_.end() || *position != edge) {
            throw EdgeNotFoundException(a, b);
        }
        edges_.erase(position);
    }
    /// Удаляет вершину (и её рёбра) по итератору; возвращает итератор на следующую вершину.
    vertex_iterator erase_vertex(const_vertex_iterator position) {
        if (position == vertex_cend()) {
            throw InvalidIteratorException();
        }
        remove_edges_of(position.id());
        return vertex_iterator(vertices_.erase(position.base_));
    }
    /// Удаляет ребро по итератору; возвращает итератор на следующее ребро.
    edge_iterator erase_edge(const_edge_iterator position) {
        if (position == edge_cend()) {
            throw InvalidIteratorException();
        }
        return edge_iterator(edges_.erase(position.base_));
    }

    vertex_iterator find_vertex(vertex_id id) { return vertex_iterator(vertices_.find(id)); }
    const_vertex_iterator find_vertex(vertex_id id) const { return const_vertex_iterator(vertices_.find(id)); }
    edge_iterator find_edge(vertex_id a, vertex_id b) { return edge_iterator(position_of(a, b)); }
    const_edge_iterator find_edge(vertex_id a, vertex_id b) const { return const_edge_iterator(position_of(a, b)); }

    vertex_iterator vertex_begin() { return vertex_iterator(vertices_.begin()); }
    vertex_iterator vertex_end() { return vertex_iterator(vertices_.end()); }
    const_vertex_iterator vertex_begin() const { return const_vertex_iterator(vertices_.begin()); }
    const_vertex_iterator vertex_end() const { return const_vertex_iterator(vertices_.end()); }
    const_vertex_iterator vertex_cbegin() const { return vertex_begin(); }
    const_vertex_iterator vertex_cend() const { return vertex_end(); }
    reverse_vertex_iterator vertex_rbegin() { return reverse_vertex_iterator(vertex_end()); }
    reverse_vertex_iterator vertex_rend() { return reverse_vertex_iterator(vertex_begin()); }
    const_reverse_vertex_iterator vertex_rbegin() const { return const_reverse_vertex_iterator(vertex_end()); }
    const_reverse_vertex_iterator vertex_rend() const { return const_reverse_vertex_iterator(vertex_begin()); }
    const_reverse_vertex_iterator vertex_crbegin() const { return vertex_rbegin(); }
    const_reverse_vertex_iterator vertex_crend() const { return vertex_rend(); }

    edge_iterator edge_begin() { return edge_iterator(edges_.begin()); }
    edge_iterator edge_end() { return edge_iterator(edges_.end()); }
    const_edge_iterator edge_begin() const { return const_edge_iterator(edges_.begin()); }
    const_edge_iterator edge_end() const { return const_edge_iterator(edges_.end()); }
    const_edge_iterator edge_cbegin() const { return edge_begin(); }
    const_edge_iterator edge_cend() const { return edge_end(); }
    reverse_edge_iterator edge_rbegin() { return reverse_edge_iterator(edge_end()); }
    reverse_edge_iterator edge_rend() { return reverse_edge_iterator(edge_begin()); }
    const_reverse_edge_iterator edge_rbegin() const { return const_reverse_edge_iterator(edge_end()); }
    const_reverse_edge_iterator edge_rend() const { return const_reverse_edge_iterator(edge_begin()); }
    const_reverse_edge_iterator edge_crbegin() const { return edge_rbegin(); }
    const_reverse_edge_iterator edge_crend() const { return edge_rend(); }

    incident_iterator incident_begin(vertex_id id) { return incident_first<false>(id); }
    incident_iterator incident_end(vertex_id id) { return incident_last<false>(id); }
    const_incident_iterator incident_begin(vertex_id id) const { return incident_first<true>(id); }
    const_incident_iterator incident_end(vertex_id id) const { return incident_last<true>(id); }
    const_incident_iterator incident_cbegin(vertex_id id) const { return incident_begin(id); }
    const_incident_iterator incident_cend(vertex_id id) const { return incident_end(id); }
    reverse_incident_iterator incident_rbegin(vertex_id id) { return reverse_incident_iterator(incident_end(id)); }
    reverse_incident_iterator incident_rend(vertex_id id) { return reverse_incident_iterator(incident_begin(id)); }
    const_reverse_incident_iterator incident_rbegin(vertex_id id) const {
        return const_reverse_incident_iterator(incident_end(id));
    }
    const_reverse_incident_iterator incident_rend(vertex_id id) const {
        return const_reverse_incident_iterator(incident_begin(id));
    }
    const_reverse_incident_iterator incident_crbegin(vertex_id id) const { return incident_rbegin(id); }
    const_reverse_incident_iterator incident_crend(vertex_id id) const { return incident_rend(id); }

    adjacent_iterator adjacent_begin(vertex_id id) { return adjacent_iterator(incident_first<false>(id), &vertices_); }
    adjacent_iterator adjacent_end(vertex_id id) { return adjacent_iterator(incident_last<false>(id), &vertices_); }
    const_adjacent_iterator adjacent_begin(vertex_id id) const {
        return const_adjacent_iterator(incident_first<true>(id), &vertices_);
    }
    const_adjacent_iterator adjacent_end(vertex_id id) const {
        return const_adjacent_iterator(incident_last<true>(id), &vertices_);
    }
    const_adjacent_iterator adjacent_cbegin(vertex_id id) const { return adjacent_begin(id); }
    const_adjacent_iterator adjacent_cend(vertex_id id) const { return adjacent_end(id); }
    reverse_adjacent_iterator adjacent_rbegin(vertex_id id) { return reverse_adjacent_iterator(adjacent_end(id)); }
    reverse_adjacent_iterator adjacent_rend(vertex_id id) { return reverse_adjacent_iterator(adjacent_begin(id)); }
    const_reverse_adjacent_iterator adjacent_rbegin(vertex_id id) const {
        return const_reverse_adjacent_iterator(adjacent_end(id));
    }
    const_reverse_adjacent_iterator adjacent_rend(vertex_id id) const {
        return const_reverse_adjacent_iterator(adjacent_begin(id));
    }
    const_reverse_adjacent_iterator adjacent_crbegin(vertex_id id) const { return adjacent_rbegin(id); }
    const_reverse_adjacent_iterator adjacent_crend(vertex_id id) const { return adjacent_rend(id); }

    /// Графы равны, если совпадают номера и значения вершин и набор рёбер.
    friend bool operator==(const Graph& lhs, const Graph& rhs) {
        return lhs.vertices_ == rhs.vertices_ && lhs.edges_ == rhs.edges_;
    }
    friend bool operator!=(const Graph& lhs, const Graph& rhs) { return !(lhs == rhs); }
    /// Порядок - лексикографический: сначала по вершинам, затем по рёбрам.
    friend bool operator<(const Graph& lhs, const Graph& rhs) {
        return std::tie(lhs.vertices_, lhs.edges_) < std::tie(rhs.vertices_, rhs.edges_);
    }
    friend bool operator>(const Graph& lhs, const Graph& rhs) { return rhs < lhs; }
    friend bool operator<=(const Graph& lhs, const Graph& rhs) { return !(rhs < lhs); }
    friend bool operator>=(const Graph& lhs, const Graph& rhs) { return !(lhs < rhs); }

private:
    template <typename Map>
    static auto& find_or_throw(Map& vertices, vertex_id id) {
        auto found = vertices.find(id);
        if (found == vertices.end()) {
            throw VertexNotFoundException(id);
        }
        return found->second;
    }
    void require_vertex(vertex_id id) const {
        if (!has_vertex(id)) {
            throw VertexNotFoundException(id);
        }
    }
    void remove_edges_of(vertex_id id) {
        edges_.erase(std::remove_if(edges_.begin(), edges_.end(), [id](const edge_type& e) { return touches(e, id); }),
                     edges_.end());
    }
    EdgePosition position_of(vertex_id a, vertex_id b) const {
        const edge_type edge = canonical(a, b);
        auto position = std::lower_bound(edges_.begin(), edges_.end(), edge);
        return (position != edges_.end() && *position == edge) ? position : edges_.end();
    }
    template <bool Const>
    IncidentIter<Const> incident_first(vertex_id id) const {
        require_vertex(id);
        auto first = std::find_if(edges_.begin(), edges_.end(), [id](const edge_type& e) { return touches(e, id); });
        return IncidentIter<Const>(edges_.begin(), edges_.end(), first, id);
    }
    template <bool Const>
    IncidentIter<Const> incident_last(vertex_id id) const {
        require_vertex(id);
        return IncidentIter<Const>(edges_.begin(), edges_.end(), edges_.end(), id);
    }

    VertexMap vertices_;
    EdgeList edges_;
    vertex_id next_id_ = 0;
};

/// Текстовое представление графа, построенное итераторами и std::for_each.
template <typename T>
std::ostream& operator<<(std::ostream& out, const Graph<T>& graph) {
    bool first = true;
    out << "Graph{vertices: [";
    std::for_each(graph.vertex_cbegin(), graph.vertex_cend(), [&](const T& value) {
        out << (first ? "" : ", ") << value;
        first = false;
    });
    out << "], edges: [";
    first = true;
    std::for_each(graph.edge_cbegin(), graph.edge_cend(), [&](const typename Graph<T>::edge_type& edge) {
        out << (first ? "" : ", ") << graph.at(edge.first) << "-" << graph.at(edge.second);
        first = false;
    });
    return out << "]}";
}

}  // namespace lab4
