#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/range_parallel_union.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html
#include <bit>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class RangeParallelUnion {
    int n_;
    std::vector<std::vector<int>> parent_;

    static int root(std::vector<int>& p, int x) {
        while (p[x] >= 0) {
            const int y = p[x];
            if (p[y] >= 0) p[x] = p[y];
            x = y;
        }
        return x;
    }

    template<class Hook>
    int unite_block(int a, int b, int level, Hook& on_merge) {
        auto& p = parent_[level];
        int x = root(p, a), y = root(p, b);
        if (x == y) return 0;
        if (p[x] > p[y]) std::swap(x, y);
        p[x] += p[y];
        p[y] = x;
        if (!level) {
            on_merge(x, y);
            return 1;
        }
        const int half = 1 << (level - 1);
        const int left = unite_block(a, b, level - 1, on_merge);
        return left + unite_block(a + half, b + half, level - 1, on_merge);
    }

public:
    explicit RangeParallelUnion(int n) : n_(n) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        for (int len = 1; len <= n;) {
            parent_.emplace_back(n - len + 1, -1);
            if (len > n / 2) break;
            len *= 2;
        }
    }

    int leader(int i) {
        if (i < 0 || i >= n_) throw std::out_of_range("vertex index");
        return root(parent_[0], i);
    }

    bool same(int a, int b) { return leader(a) == leader(b); }
    int size(int i) {
        const int r = leader(i);
        return -parent_[0][r];
    }

    // Merge a+i with b+i for 0 <= i < len; return the number of new vertex unions.
    // on_merge(winner, loser) runs after each new vertex union. It must not throw
    // or call merge on this structure. Old component data can be kept externally.
    template<class Hook>
    int merge(int a, int b, int len, Hook&& on_merge) {
        if (len < 0 || len > n_ || a < 0 || b < 0 || a > n_ - len || b > n_ - len)
            throw std::out_of_range("range or length");
        if (!len || a == b) return 0;
        const int level = std::bit_width(static_cast<unsigned>(len)) - 1;
        const int tail = len - (1 << level);
        const int first = unite_block(a, b, level, on_merge);
        return first + (tail ? unite_block(a + tail, b + tail, level, on_merge) : 0);
    }

    int merge(int a, int b, int len) {
        return merge(a, b, len, [](int, int) {});
    }
};
} // namespace eez::daily
