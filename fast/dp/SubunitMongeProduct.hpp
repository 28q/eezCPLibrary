#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SubunitMongeProduct.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::fast {
namespace subunit_monge_detail {
using V = std::vector<int>;

// For permutations split the inner coordinate, recurse, then trace the
// frontier where the two minimization ranges exchange dominance.
inline V product(const V& p, const V& q) {
    const int n = int(p.size());
    if (n <= 1) return p;
    if (n <= 16) {
        // A reduced word for q by sorting its inverse permutation.
        // Multiplication by an adjacent transposition exchanges its two
        // labels only if this adds an inversion to the running permutation.
        std::array<int,16> a{}, b{};
        std::array<int,120> swaps{};
        int count = 0;
        for (int i = 0; i < n; ++i) {
            a[p[i]] = i;
            b[q[i]] = i;
        }
        for (int i = 1; i < n; ++i)
            for (int j = i; j > 0 && b[j] < b[j-1]; --j) {
                std::swap(b[j],b[j-1]);
                swaps[count++] = j;
            }
        while (count) {
            const int j = swaps[--count];
            if (a[j-1] < a[j]) std::swap(a[j-1],a[j]);
        }
        V answer(n);
        for (int i = 0; i < n; ++i) answer[a[i]] = i;
        return answer;
    }
    const int m = n/2;
    V pl(m), pr(n-m), ql(m), qr(n-m), cols(n), inverse(n), result(n);
    int l = 0, r = 0;
    for (int x : p) {
        if (x < m) pl[l++] = x;
        else pr[r++] = x-m;
    }
    for (int i = 0; i < n; ++i) inverse[q[i]] = i;
    l = r = 0;
    for (int j = 0; j < n; ++j) {
        const int i = inverse[j];
        if (i < m) {
            ql[i] = l;
            cols[l++] = j;
        } else {
            qr[i-m] = r;
            cols[m+r++] = j;
        }
    }
    const auto a = product(pl,ql), b = product(pr,qr);
    l = r = 0;
    for (int i = 0; i < n; ++i) {
        const int col = p[i] < m ? cols[a[l++]] : cols[m+b[r++]];
        result[i] = col;
        inverse[col] = i;
    }
    // diff = #right points (row < i, col < z)
    //      - #left  points (row >= i, col >= z).
    // It is monotone in both coordinates. Find the first z with diff >= 0.
    int z = n, diff = 0;
    for (int i = 0; i < n; ++i) {
        while (z > 0) {
            const int u = inverse[z-1];
            const int loss = (u < i) == (p[u] >= m);
            if (diff < loss) break;
            diff -= loss;
            --z;
        }
        const int j = result[i];
        if (p[i] < m) {
            result[i] = std::min(j,z-1);
            diff += j >= z;
        } else {
            result[i] = std::max(j,z-1);
            diff += j < z;
        }
    }
    return result;
}
} // namespace subunit_monge_detail

// The density vector p represents M(i,j) = #{r >= i : 0 <= p[r] < j}.
// Return the density of the min-plus product of M_p and M_q. Unmatched
// rows are -1; columns is the number of columns of the density of q.
inline std::vector<int> subunit_monge_product(const std::vector<int>& p,
                                              const std::vector<int>& q, int columns) {
    using V = std::vector<int>;
    if (columns < 0) throw std::invalid_argument("negative column count");
    const auto limit = std::size_t(std::numeric_limits<int>::max());
    if (p.size() > limit || q.size() > limit) throw std::length_error("density too large");
    const int n = int(p.size()), m = int(q.size());
    V rows(m,-1), col_owner(columns,-1);
    for (int i = 0; i < n; ++i) {
        const int j = p[i];
        if (j == -1) continue;
        if (j < 0 || j >= m || rows[j] >= 0) throw std::invalid_argument("invalid left density");
        rows[j] = i;
    }
    for (int i = 0; i < m; ++i) {
        const int j = q[i];
        if (j == -1) continue;
        if (j < 0 || j >= columns || col_owner[j] >= 0)
            throw std::invalid_argument("invalid right density");
        col_owner[j] = i;
    }
    // Drop empty outer rows/columns, then place dummy left rows first and
    // dummy right columns last. Neither contributes at any real boundary.
    V a, b(m), cols;
    a.reserve(m);
    for (int j = 0; j < m; ++j) if (rows[j] < 0) a.push_back(j);
    int first = int(a.size());
    for (int j : p) if (j >= 0) a.push_back(j);
    for (int j = 0; j < columns; ++j) if (col_owner[j] >= 0) {
        b[col_owner[j]] = int(cols.size());
        cols.push_back(j);
    }
    int k = int(cols.size());
    for (int i = 0; i < m; ++i) if (q[i] < 0) b[i] = k++;
    const auto c = subunit_monge_detail::product(a,b);
    V result(n,-1);
    for (int i = 0; i < n; ++i) if (p[i] >= 0) {
        const int j = c[first++];
        if (j < int(cols.size())) result[i] = cols[j];
    }
    return result;
}
} // namespace eez::fast
