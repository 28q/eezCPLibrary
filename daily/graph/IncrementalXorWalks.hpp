#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalXorWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalXorWalks.hpp.html
#include <bit>
#include <concepts>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::unsigned_integral Word>
requires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)
struct XorWalkSpace {
    Word offset;
    std::vector<Word> pivots; // Nonzero echelon rows, in decreasing leading-bit order.

    int rank() const { return static_cast<int>(pivots.size()); }
    Word minimum() const {
        Word x = offset;
        for (Word w : pivots) if ((x^w) < x) x ^= w;
        return x;
    }
    Word maximum() const {
        Word x = offset;
        for (Word w : pivots) if ((x^w) > x) x ^= w;
        return x;
    }
    bool contains(Word value) const {
        Word x = value^offset;
        for (Word w : pivots) if ((x^w) < x) x ^= w;
        return !x;
    }
    std::optional<Word> kth(Word k) const {
        int r = rank();
        if (r < std::numeric_limits<Word>::digits && (k>>r)) return std::nullopt;
        Word x = offset;
        for (Word w : pivots) {
            const int b = std::bit_width(w)-1;
            if (((x>>b)^(k>>--r))&Word{1}) x ^= w;
        }
        return x;
    }
};

template<std::unsigned_integral Word>
requires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)
class IncrementalXorWalks {
    std::vector<int> parent,size;
    std::vector<Word> potential;
    std::vector<std::vector<Word>> basis;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative XOR walk graph size");
        return n;
    }
    std::pair<int,Word> find(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= parent.size())
            throw std::out_of_range("XOR walk vertex");
        Word sum = 0;
        while (parent[v] != v) { sum ^= potential[v]; v = parent[v]; }
        return {v,sum};
    }
    static void add_row(std::vector<Word>& rows,Word x) {
        for (auto it = rows.begin(); x && it != rows.end(); ++it) {
            const int a = std::bit_width(x),b = std::bit_width(*it);
            if (a > b) { rows.insert(it,x); return; }
            if (a == b) x ^= *it;
        }
        if (x) rows.push_back(x);
    }

public:
    explicit IncrementalXorWalks(int n) : parent(checked(n)),size(n,1),potential(n),basis(n) {
        std::iota(parent.begin(),parent.end(),0);
    }
    void insert(int u,int v,Word label) {
        auto [a,x] = find(u);
        auto [b,y] = find(v);
        const Word relation = x^y^label;
        if (a == b) { add_row(basis[a],relation); return; }
        if (size[a] < size[b]) std::swap(a,b);
        parent[b] = a;
        size[a] += size[b];
        potential[b] = relation;
        if (basis[a].size() < basis[b].size()) basis[a].swap(basis[b]);
        for (Word w : basis[b]) add_row(basis[a],w);
        std::vector<Word>().swap(basis[b]);
    }
    // All XORs obtainable by arbitrary walks, including repeated edges.
    std::optional<XorWalkSpace<Word>> query(int u,int v) const {
        const auto [a,x] = find(u);
        const auto [b,y] = find(v);
        if (a != b) return std::nullopt;
        return XorWalkSpace<Word>{static_cast<Word>(x^y),basis[a]};
    }
};

} // namespace eez::daily
