#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/RangeLIS.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/RangeLIS.hpp.html
#include "SubunitMongeProduct.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::fast {
// Preprocess a fixed sequence. Query the length of an increasing
// subsequence of any half-open interval, without reordering the queries.
class RangeLIS {
    using V = std::vector<int>;
    using Word = std::uint64_t;
    struct Level {
        int zeros = 0;
        std::vector<Word> bits;
        V prefix;
        int ones(int p) const {
            const Word mask = (Word(1) << (p%64))-1;
            return prefix[p/64] + std::popcount(bits[p/64] & mask);
        }
    };
    int n;
    std::vector<Level> levels;

    // Density of max(0, j-i-LIS[i,j)). Split by values, retaining position
    // order, and embed each half with identity points at all ignored positions.
    static V density(const V& p) {
        const int m = int(p.size());
        if (m <= 1) return V(m,-1);
        V low,high,lo_pos,hi_pos;
        for (int i = 0; i < m; ++i) {
            if (p[i] < m/2) {
                low.push_back(p[i]);
                lo_pos.push_back(i);
            } else {
                high.push_back(p[i]-m/2);
                hi_pos.push_back(i);
            }
        }
        auto lift = [m](const V& points, const V& pos) {
            V ans(m);
            std::iota(ans.begin(),ans.end(),0);
            for (std::size_t i = 0; i < points.size(); ++i)
                ans[pos[i]] = points[i] < 0 ? -1 : pos[points[i]];
            return ans;
        };
        const auto a = lift(density(low),lo_pos);
        const auto b = lift(density(high),hi_pos);
        return subunit_monge_product(a,b,m);
    }

    // Wavelet matrix of the density points; unmatched rows have label n.
    void index(V p) {
        for (auto& x : p) if (x < 0) x = n;
        V tmp(n);
        int h = std::bit_width(static_cast<unsigned>(n));
        levels.resize(h);
        for (auto& z : levels) {
            const int mask = 1 << --h;
            z.bits.assign(n/64+1,0);
            for (int i = 0; i < n; ++i) {
                if (p[i]&mask) z.bits[i/64] |= Word(1) << (i%64);
                else ++z.zeros;
            }
            z.prefix.resize(z.bits.size());
            for (std::size_t i = 1; i < z.bits.size(); ++i)
                z.prefix[i] = z.prefix[i-1]+std::popcount(z.bits[i-1]);
            int left = 0, right = z.zeros;
            for (int x : p) tmp[(x&mask) ? right++ : left++] = x;
            p.swap(tmp);
        }
    }

public:
    template<class T, class Less = std::less<>>
    explicit RangeLIS(const std::vector<T>& values, bool nondecreasing = false, Less less = {}) {
        if (values.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("sequence too large");
        n = int(values.size());
        V order(n), p(n);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int i, int j) {
            if (less(values[i],values[j])) return true;
            if (less(values[j],values[i])) return false;
            return nondecreasing ? i < j : i > j;
        });
        for (int i = 0; i < n; ++i) p[order[i]] = i;
        index(density(p));
    }

    int query(int l, int r) const {
        if (l < 0 || l > r || r > n) throw std::out_of_range("invalid interval");
        // Subtract the number of points with row >= l and column < r.
        int a = l, b = n, length = r-l, h = int(levels.size());
        for (const auto& z : levels) {
            const int x = z.ones(a), y = z.ones(b);
            if ((r >> --h)&1) {
                length -= (b-y)-(a-x);
                a = z.zeros+x;
                b = z.zeros+y;
            } else {
                a -= x;
                b -= y;
            }
        }
        return length;
    }
};
} // namespace eez::fast
