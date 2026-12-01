#include "graph.hpp"
#include <algorithm>
#include <stdexcept>
#include <limits>
namespace {
void validate(std::size_t u, std::size_t n) {
    if (u >= n) throw std::out_of_range("invalid vertex");
}
bool erase_one(std::vector<std::size_t>& a, std::size_t v) {
    auto it = std::find(a.begin(), a.end(), v);
    if (it == a.end()) return false;
    *it = a.back();
    a.pop_back();
    return true;
}
}
AdjacencyMatrixGraph::AdjacencyMatrixGraph(std::size_t n, bool directed)
    : n_(n), directed_(directed), matrix_() {
    if (n && n > std::numeric_limits<std::size_t>::max()/n)
        throw std::length_error("matrix dimensions overflow");
    matrix_.resize(n*n, 0);
}
std::size_t AdjacencyMatrixGraph::vertex_count() const noexcept { return n_; }
std::size_t AdjacencyMatrixGraph::edge_count() const noexcept { return edges_; }
void AdjacencyMatrixGraph::check(std::size_t u) const { validate(u,n_); }
AdjacencyListGraph::AdjacencyListGraph(std::size_t n, bool directed)
    : directed_(directed), adj_(n) {}
std::size_t AdjacencyListGraph::vertex_count() const noexcept { return adj_.size(); }
std::size_t AdjacencyListGraph::edge_count() const noexcept { return edges_; }
void AdjacencyListGraph::check(std::size_t u) const { validate(u,adj_.size()); }
bool AdjacencyMatrixGraph::has_edge(std::size_t u,std::size_t v) const {
    check(u); check(v);
    // TODO 1: Read row-major matrix cell.
    return matrix_[u * n_ + v] != 0;
}
bool AdjacencyMatrixGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 2: Reject duplicate, set cell(s), increment logical edge count.
    if (matrix_[u * n_ + v] != 0) return false;
    matrix_[u * n_ + v] = 1;
    if (!directed_) matrix_[v * n_ + u] = 1;
    ++edges_;
    return true;
}
bool AdjacencyMatrixGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 3: Clear cell(s) only when edge exists.
    if (matrix_[u * n_ + v] == 0) return false;
    matrix_[u * n_ + v] = 0;
    if (!directed_) matrix_[v * n_ + u] = 0;
    --edges_;
    return true;
}
std::vector<std::size_t> AdjacencyMatrixGraph::neighbors(std::size_t u) const {
    check(u);
    // TODO 4: Scan row in ascending vertex order.
    std::vector<std::size_t> out;
    for (std::size_t v = 0; v < n_; ++v) {
        if (matrix_[u * n_ + v] != 0) out.push_back(v);
    }
    return out;
}
bool AdjacencyListGraph::has_edge(std::size_t u,std::size_t v) const {
    check(u); check(v);
    // TODO 5: Search adj_[u].
    return std::find(adj_[u].begin(), adj_[u].end(), v) != adj_[u].end();
}
bool AdjacencyListGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 6: No duplicates; add symmetric link when undirected; count once.
    if (std::find(adj_[u].begin(), adj_[u].end(), v) != adj_[u].end()) return false;
    adj_[u].push_back(v);
    if (!directed_ && u != v) adj_[v].push_back(u);
    ++edges_;
    return true;
}
bool AdjacencyListGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 7: Remove from bucket(s) and decrement count once.
    if (!erase_one(adj_[u], v)) return false;
    if (!directed_ && u != v) erase_one(adj_[v], u);
    --edges_;
    return true;
}
std::vector<std::size_t> AdjacencyListGraph::neighbors(std::size_t u) const {
    check(u);
    // TODO 8: Return sorted copy without exposing internal bucket.
    std::vector<std::size_t> out = adj_[u];
    std::sort(out.begin(), out.end());
    return out;
}
