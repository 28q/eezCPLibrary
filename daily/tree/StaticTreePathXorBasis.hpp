#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/StaticTreePathXorBasis.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/StaticTreePathXorBasis.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "../linear-algebra/XorBasis.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::unsigned_integral Word = std::uint64_t>
requires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)
class StaticTreePathXorBasis {
    static constexpr int bits = std::numeric_limits<Word>::digits;
    struct Prefix {
        std::array<Word,bits> pivot{};
        std::array<int,bits> depth{};
        void insert(Word x,int d) {
            while (x) {
                const int b = std::bit_width(x)-1;
                if (!pivot[b]) { pivot[b] = x; depth[b] = d; return; }
                if (d > depth[b]) { std::swap(x,pivot[b]); std::swap(d,depth[b]); }
                x ^= pivot[b];
            }
        }
    };
    static int checked_size(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("tree XOR path size");
        return static_cast<int>(n);
    }

    HeavyLightDecomposition tree;
    std::vector<Word> values;
    std::vector<int> checkpoint;
    std::vector<Prefix> states;

    Prefix prefix(int v) const {
        int c = v;
        while (checkpoint[c] < 0) c = tree.parent(c);
        auto basis = states[checkpoint[c]];
        // Depth-aware insertion permits inserting the replay segment backwards.
        for (; v != c; v = tree.parent(v)) basis.insert(values[v],tree.depth(v));
        return basis;
    }

public:
    StaticTreePathXorBasis(std::span<const Word> input,
                           std::span<const std::pair<int,int>> edges,
                           int root = 0,int stride = 16)
        : tree(checked_size(input.size()),edges,root),
          values(input.begin(),input.end()), checkpoint(input.size(),-1) {
        if (stride < 1) throw std::invalid_argument("invalid tree XOR checkpoint stride");
        const int n = tree.size();
        if (!n) return;
        std::vector<int> height(n);
        for (int i = n; i-- > 1;) {
            const int v = tree.vertex_at(i), p = tree.parent(v);
            height[p] = std::max(height[p],height[v]+1);
        }
        states.reserve(1+static_cast<std::size_t>(n)/stride);
        Prefix first;
        first.insert(values[root],0);
        states.push_back(first);
        checkpoint[root] = 0;
        for (int i = 1; i < n; ++i) {
            const int v = tree.vertex_at(i), d = tree.depth(v);
            if (d%stride != 0 || height[v] < stride) continue;
            auto basis = prefix(tree.parent(v));
            basis.insert(values[v],d);
            checkpoint[v] = static_cast<int>(states.size());
            states.push_back(basis);
        }
    }

    int size() const { return tree.size(); }
    XorBasis<Word> query(int u,int v) const {
        const int ancestor = tree.lca(u,v), bound = tree.depth(ancestor);
        XorBasis<Word> result;
        const auto add = [&](int x,int lower) {
            auto b = prefix(x);
            for (int i = 0; i < bits; ++i)
                if (b.pivot[i] && b.depth[i] >= lower) result.insert(b.pivot[i]);
        };
        add(u,bound);
        if (v != ancestor) add(v,bound+1);
        return result;
    }
};

} // namespace eez::daily
