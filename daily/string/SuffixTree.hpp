#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixTree.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class SuffixTree {
public:
    struct Node {
        int parent, depth, edge_begin, suffix_start, rank_begin, rank_end;
        std::vector<int> children;
    };
private:
    std::vector<Node> nodes_;
    std::vector<int> sa_, terminal_;
    static int checked_size(std::size_t n) {
        if (n > std::size_t(std::numeric_limits<int>::max() / 2 - 1))
            throw std::length_error("suffix tree too large");
        return int(n);
    }
    void build(const SuffixIndex& index, int n) {
        sa_.reserve(std::size_t(n) + 1);
        sa_.push_back(n);
        const auto nonempty = index.suffix_array(), lcp = index.adjacent_lcp();
        sa_.insert(sa_.end(), nonempty.begin(), nonempty.end());
        terminal_.resize(std::size_t(n) + 1);
        nodes_.push_back({-1, 0, 0, n, 0, 1, {}});
        terminal_[n] = 0;
        std::vector<int> path{0};
        for (int rank = 1; rank <= n; ++rank) {
            const int common = rank >= 2 ? lcp[rank - 2] : 0;
            while (nodes_[path.back()].depth > common) path.pop_back();
            int p = path.back();
            if (nodes_[p].depth < common) {
                const int child = nodes_[p].children.back(), mid = int(nodes_.size());
                const int edge = nodes_[child].edge_begin, offset = common - nodes_[p].depth;
                nodes_[p].children.back() = mid;
                nodes_[child].parent = mid;
                nodes_[child].edge_begin += offset;
                nodes_.push_back({p, common, edge, -1, n + 1, 0, {child}});
                p = mid;
                path.push_back(mid);
            }
            const int start = sa_[rank], leaf = int(nodes_.size());
            const int edge = start + nodes_[p].depth;
            nodes_[p].children.push_back(leaf);
            nodes_.push_back({p, n - start, edge, start, rank, rank + 1, {}});
            path.push_back(leaf);
            terminal_[start] = leaf;
        }
        std::vector<int> order{0};
        for (std::size_t p = 0; p < order.size(); ++p)
            for (int child : nodes_[order[p]].children) order.push_back(child);
        for (std::size_t i = order.size(); i > 1; --i) {
            const auto& node = nodes_[order[i - 1]];
            auto& parent = nodes_[node.parent];
            parent.rank_begin = std::min(parent.rank_begin, node.rank_begin);
            parent.rank_end = std::max(parent.rank_end, node.rank_end);
        }
    }
public:
    explicit SuffixTree(std::string_view s) {
        const int n = checked_size(s.size());
        build(SuffixIndex(s), n);
    }
    template<std::integral T, std::size_t E>
    explicit SuffixTree(std::span<T, E> s) {
        const int n = checked_size(s.size());
        build(SuffixIndex(s), n);
    }
    std::span<const Node> nodes() const { return nodes_; }
    std::span<const int> suffix_array() const { return sa_; }
    int suffix_node(int pos) const { return terminal_.at(pos); }
    std::pair<int, int> edge(int v) const {
        const auto& x = nodes_.at(v);
        if (v == 0) return {0, 0};
        return {x.edge_begin, x.edge_begin + (x.depth - nodes_[x.parent].depth)};
    }
};

} // namespace eez::daily
