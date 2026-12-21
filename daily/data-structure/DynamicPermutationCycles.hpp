#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPermutationCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPermutationCycles.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicPermutationCycles {
    static constexpr int nil = -1;
    struct Node { std::uint64_t priority; int left = nil, right = nil, parent = nil, size = 1; };
    std::vector<Node> nodes_;
    int count_ = 0;
    int len(int u) const { return u == nil ? 0 : nodes_[u].size; }
    void root(int u) { if (u != nil) nodes_[u].parent = nil; }
    void pull(int u) {
        auto& a = nodes_[u];
        a.size = 1 + len(a.left) + len(a.right);
        if (a.left != nil) nodes_[a.left].parent = u;
        if (a.right != nil) nodes_[a.right].parent = u;
    }
    int merge(int a,int b) {
        if (a == nil || b == nil) { int u = a == nil ? b : a; root(u); return u; }
        if (nodes_[a].priority < nodes_[b].priority) {
            nodes_[a].right = merge(nodes_[a].right,b);
            pull(a); root(a); return a;
        }
        nodes_[b].left = merge(a,nodes_[b].left);
        pull(b); root(b); return b;
    }
    std::pair<int,int> split(int u,int k) {
        if (u == nil) return {nil,nil};
        int before = len(nodes_[u].left);
        if (k <= before) {
            auto [a,b] = split(nodes_[u].left,k);
            nodes_[u].left = b; pull(u); root(u);
            return {a,u};
        }
        auto [a,b] = split(nodes_[u].right,k-before-1);
        nodes_[u].right = a; pull(u); root(u);
        return {u,b};
    }
    std::pair<int,int> root_rank(int u) const {
        int rank = len(nodes_[u].left);
        while (nodes_[u].parent != nil) {
            const int p = nodes_[u].parent;
            if (nodes_[p].right == u) rank += 1 + len(nodes_[p].left);
            u = p;
        }
        return {u,rank};
    }
    int rotate_after(int tree,int rank) {
        auto [left,right] = split(tree,rank+1);
        return merge(right,left);
    }
    int select(int u,int i) const {
        while (true) {
            int l = nodes_[u].left, before = len(l);
            if (i == before) return u;
            if (i < before) u = l;
            else { i -= before+1; u = nodes_[u].right; }
        }
    }
    void vertex(int x) const {
        if (x < 0 || static_cast<std::size_t>(x) >= nodes_.size())
            throw std::out_of_range("DynamicPermutationCycles vertex");
    }
    static std::uint64_t mix(std::uint64_t x) {
        x = (x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x = (x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }

public:
    explicit DynamicPermutationCycles(const std::vector<int>& permutation,
                                      std::uint64_t seed = 0x1629a557baf0a63dULL) {
        if (permutation.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("DynamicPermutationCycles size");
        std::vector<bool> seen(permutation.size());
        for (int x : permutation) {
            if (x < 0 || static_cast<std::size_t>(x) >= seen.size() || seen[x])
                throw std::invalid_argument("DynamicPermutationCycles invalid permutation");
            seen[x] = true;
        }
        nodes_.reserve(permutation.size());
        for (std::size_t i = 0; i < permutation.size(); ++i)
            nodes_.push_back({mix(seed += 0x9e3779b97f4a7c15ULL)});
        seen.assign(seen.size(),false);
        for (int i = 0; i < static_cast<int>(permutation.size()); ++i) if (!seen[i]) {
            ++count_;
            int tree = nil, u = i;
            do {
                seen[u] = true; tree = merge(tree,u); u = permutation[u];
            } while (u != i);
        }
    }
    int cycle_count() const { return count_; }
    int cycle_size(int u) const { vertex(u); return len(root_rank(u).first); }
    bool same_cycle(int u,int v) const { vertex(u); vertex(v); return root_rank(u).first == root_rank(v).first; }
    int successor(int u,std::uint64_t k = 1) const {
        vertex(u);
        auto [t,r] = root_rank(u);
        return select(t,static_cast<int>((std::uint64_t(r) + k % std::uint64_t(len(t))) % std::uint64_t(len(t))));
    }
    void swap_successors(int u,int v) {
        vertex(u); vertex(v);
        if (u == v) return;
        auto [a,i] = root_rank(u);
        auto [b,j] = root_rank(v);
        a = rotate_after(a,i);
        if (root_rank(v).first == a) {
            split(a,root_rank(v).second+1); ++count_;
        } else {
            merge(a,rotate_after(b,j)); --count_;
        }
    }
};

} // namespace eez::daily
