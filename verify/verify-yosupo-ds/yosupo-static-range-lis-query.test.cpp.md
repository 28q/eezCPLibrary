---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/dp/RangeLIS.hpp
    title: "\u9759\u7684\u306A\u533A\u9593 LIS / LNDS \u9577\u306E\u30AA\u30F3\u30E9\
      \u30A4\u30F3\u554F\u3044\u5408\u308F\u305B"
  - icon: ':heavy_check_mark:'
    path: fast/dp/SubunitMongeProduct.hpp
    title: "Subunit Monge \u884C\u5217\u306E min-plus \u7A4D\uFF08\u90E8\u5206\u7F6E\
      \u63DB\u8868\u73FE\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_lis_query
    links:
    - https://judge.yosupo.jp/problem/static_range_lis_query
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_lis_query\"\n\
    \n#line 2 \"fast/dp/RangeLIS.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/RangeLIS.hpp.html\n\
    #line 2 \"fast/dp/SubunitMongeProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::fast {\nnamespace subunit_monge_detail\
    \ {\nusing V = std::vector<int>;\n\n// For permutations split the inner coordinate,\
    \ recurse, then trace the\n// frontier where the two minimization ranges exchange\
    \ dominance.\ninline V product(const V& p, const V& q) {\n    const int n = int(p.size());\n\
    \    if (n <= 1) return p;\n    if (n <= 16) {\n        // A reduced word for\
    \ q by sorting its inverse permutation.\n        // Multiplication by an adjacent\
    \ transposition exchanges its two\n        // labels only if this adds an inversion\
    \ to the running permutation.\n        std::array<int,16> a{}, b{};\n        std::array<int,120>\
    \ swaps{};\n        int count = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \          a[p[i]] = i;\n            b[q[i]] = i;\n        }\n        for (int\
    \ i = 1; i < n; ++i)\n            for (int j = i; j > 0 && b[j] < b[j-1]; --j)\
    \ {\n                std::swap(b[j],b[j-1]);\n                swaps[count++] =\
    \ j;\n            }\n        while (count) {\n            const int j = swaps[--count];\n\
    \            if (a[j-1] < a[j]) std::swap(a[j-1],a[j]);\n        }\n        V\
    \ answer(n);\n        for (int i = 0; i < n; ++i) answer[a[i]] = i;\n        return\
    \ answer;\n    }\n    const int m = n/2;\n    V pl(m), pr(n-m), ql(m), qr(n-m),\
    \ cols(n), inverse(n), result(n);\n    int l = 0, r = 0;\n    for (int x : p)\
    \ {\n        if (x < m) pl[l++] = x;\n        else pr[r++] = x-m;\n    }\n   \
    \ for (int i = 0; i < n; ++i) inverse[q[i]] = i;\n    l = r = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        const int i = inverse[j];\n        if (i < m)\
    \ {\n            ql[i] = l;\n            cols[l++] = j;\n        } else {\n  \
    \          qr[i-m] = r;\n            cols[m+r++] = j;\n        }\n    }\n    const\
    \ auto a = product(pl,ql), b = product(pr,qr);\n    l = r = 0;\n    for (int i\
    \ = 0; i < n; ++i) {\n        const int col = p[i] < m ? cols[a[l++]] : cols[m+b[r++]];\n\
    \        result[i] = col;\n        inverse[col] = i;\n    }\n    // diff = #right\
    \ points (row < i, col < z)\n    //      - #left  points (row >= i, col >= z).\n\
    \    // It is monotone in both coordinates. Find the first z with diff >= 0.\n\
    \    int z = n, diff = 0;\n    for (int i = 0; i < n; ++i) {\n        while (z\
    \ > 0) {\n            const int u = inverse[z-1];\n            const int loss\
    \ = (u < i) == (p[u] >= m);\n            if (diff < loss) break;\n           \
    \ diff -= loss;\n            --z;\n        }\n        const int j = result[i];\n\
    \        if (p[i] < m) {\n            result[i] = std::min(j,z-1);\n         \
    \   diff += j >= z;\n        } else {\n            result[i] = std::max(j,z-1);\n\
    \            diff += j < z;\n        }\n    }\n    return result;\n}\n} // namespace\
    \ subunit_monge_detail\n\n// The density vector p represents M(i,j) = #{r >= i\
    \ : 0 <= p[r] < j}.\n// Return the density of the min-plus product of M_p and\
    \ M_q. Unmatched\n// rows are -1; columns is the number of columns of the density\
    \ of q.\ninline std::vector<int> subunit_monge_product(const std::vector<int>&\
    \ p,\n                                              const std::vector<int>& q,\
    \ int columns) {\n    using V = std::vector<int>;\n    if (columns < 0) throw\
    \ std::invalid_argument(\"negative column count\");\n    const auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (p.size() > limit || q.size() > limit) throw std::length_error(\"density\
    \ too large\");\n    const int n = int(p.size()), m = int(q.size());\n    V rows(m,-1),\
    \ col_owner(columns,-1);\n    for (int i = 0; i < n; ++i) {\n        const int\
    \ j = p[i];\n        if (j == -1) continue;\n        if (j < 0 || j >= m || rows[j]\
    \ >= 0) throw std::invalid_argument(\"invalid left density\");\n        rows[j]\
    \ = i;\n    }\n    for (int i = 0; i < m; ++i) {\n        const int j = q[i];\n\
    \        if (j == -1) continue;\n        if (j < 0 || j >= columns || col_owner[j]\
    \ >= 0)\n            throw std::invalid_argument(\"invalid right density\");\n\
    \        col_owner[j] = i;\n    }\n    // Drop empty outer rows/columns, then\
    \ place dummy left rows first and\n    // dummy right columns last. Neither contributes\
    \ at any real boundary.\n    V a, b(m), cols;\n    a.reserve(m);\n    for (int\
    \ j = 0; j < m; ++j) if (rows[j] < 0) a.push_back(j);\n    int first = int(a.size());\n\
    \    for (int j : p) if (j >= 0) a.push_back(j);\n    for (int j = 0; j < columns;\
    \ ++j) if (col_owner[j] >= 0) {\n        b[col_owner[j]] = int(cols.size());\n\
    \        cols.push_back(j);\n    }\n    int k = int(cols.size());\n    for (int\
    \ i = 0; i < m; ++i) if (q[i] < 0) b[i] = k++;\n    const auto c = subunit_monge_detail::product(a,b);\n\
    \    V result(n,-1);\n    for (int i = 0; i < n; ++i) if (p[i] >= 0) {\n     \
    \   const int j = c[first++];\n        if (j < int(cols.size())) result[i] = cols[j];\n\
    \    }\n    return result;\n}\n} // namespace eez::fast\n#line 5 \"fast/dp/RangeLIS.hpp\"\
    \n#include <bit>\n#line 7 \"fast/dp/RangeLIS.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#line 10 \"fast/dp/RangeLIS.hpp\"\n#include <numeric>\n#line 13\
    \ \"fast/dp/RangeLIS.hpp\"\n\nnamespace eez::fast {\n// Preprocess a fixed sequence.\
    \ Query the length of an increasing\n// subsequence of any half-open interval,\
    \ without reordering the queries.\nclass RangeLIS {\n    using V = std::vector<int>;\n\
    \    using Word = std::uint64_t;\n    struct Level {\n        int zeros = 0;\n\
    \        std::vector<Word> bits;\n        V prefix;\n        int ones(int p) const\
    \ {\n            const Word mask = (Word(1) << (p%64))-1;\n            return\
    \ prefix[p/64] + std::popcount(bits[p/64] & mask);\n        }\n    };\n    int\
    \ n;\n    std::vector<Level> levels;\n\n    // Density of max(0, j-i-LIS[i,j)).\
    \ Split by values, retaining position\n    // order, and embed each half with\
    \ identity points at all ignored positions.\n    static V density(const V& p)\
    \ {\n        const int m = int(p.size());\n        if (m <= 1) return V(m,-1);\n\
    \        V low,high,lo_pos,hi_pos;\n        for (int i = 0; i < m; ++i) {\n  \
    \          if (p[i] < m/2) {\n                low.push_back(p[i]);\n         \
    \       lo_pos.push_back(i);\n            } else {\n                high.push_back(p[i]-m/2);\n\
    \                hi_pos.push_back(i);\n            }\n        }\n        auto\
    \ lift = [m](const V& points, const V& pos) {\n            V ans(m);\n       \
    \     std::iota(ans.begin(),ans.end(),0);\n            for (std::size_t i = 0;\
    \ i < points.size(); ++i)\n                ans[pos[i]] = points[i] < 0 ? -1 :\
    \ pos[points[i]];\n            return ans;\n        };\n        const auto a =\
    \ lift(density(low),lo_pos);\n        const auto b = lift(density(high),hi_pos);\n\
    \        return subunit_monge_product(a,b,m);\n    }\n\n    // Wavelet matrix\
    \ of the density points; unmatched rows have label n.\n    void index(V p) {\n\
    \        for (auto& x : p) if (x < 0) x = n;\n        V tmp(n);\n        int h\
    \ = std::bit_width(static_cast<unsigned>(n));\n        levels.resize(h);\n   \
    \     for (auto& z : levels) {\n            const int mask = 1 << --h;\n     \
    \       z.bits.assign(n/64+1,0);\n            for (int i = 0; i < n; ++i) {\n\
    \                if (p[i]&mask) z.bits[i/64] |= Word(1) << (i%64);\n         \
    \       else ++z.zeros;\n            }\n            z.prefix.resize(z.bits.size());\n\
    \            for (std::size_t i = 1; i < z.bits.size(); ++i)\n               \
    \ z.prefix[i] = z.prefix[i-1]+std::popcount(z.bits[i-1]);\n            int left\
    \ = 0, right = z.zeros;\n            for (int x : p) tmp[(x&mask) ? right++ :\
    \ left++] = x;\n            p.swap(tmp);\n        }\n    }\n\npublic:\n    template<class\
    \ T, class Less = std::less<>>\n    explicit RangeLIS(const std::vector<T>& values,\
    \ bool nondecreasing = false, Less less = {}) {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence too large\");\n        n = int(values.size());\n\
    \        V order(n), p(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i, int j) {\n           \
    \ if (less(values[i],values[j])) return true;\n            if (less(values[j],values[i]))\
    \ return false;\n            return nondecreasing ? i < j : i > j;\n        });\n\
    \        for (int i = 0; i < n; ++i) p[order[i]] = i;\n        index(density(p));\n\
    \    }\n\n    int query(int l, int r) const {\n        if (l < 0 || l > r || r\
    \ > n) throw std::out_of_range(\"invalid interval\");\n        // Subtract the\
    \ number of points with row >= l and column < r.\n        int a = l, b = n, length\
    \ = r-l, h = int(levels.size());\n        for (const auto& z : levels) {\n   \
    \         const int x = z.ones(a), y = z.ones(b);\n            if ((r >> --h)&1)\
    \ {\n                length -= (b-y)-(a-x);\n                a = z.zeros+x;\n\
    \                b = z.zeros+y;\n            } else {\n                a -= x;\n\
    \                b -= y;\n            }\n        }\n        return length;\n \
    \   }\n};\n} // namespace eez::fast\n#line 4 \"verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, q;\n    if (!(std::cin >> n >> q)) return\
    \ 0;\n    std::vector<int> p(n);\n    for (int& value : p) std::cin >> value;\n\
    \    const eez::fast::RangeLIS index(p);\n    while (q--) {\n        int l, r;\n\
    \        std::cin >> l >> r;\n        std::cout << index.query(l,r) << '\\n';\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_lis_query\"\
    \n\n#include \"../../fast/dp/RangeLIS.hpp\"\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int> p(n);\n\
    \    for (int& value : p) std::cin >> value;\n    const eez::fast::RangeLIS index(p);\n\
    \    while (q--) {\n        int l, r;\n        std::cin >> l >> r;\n        std::cout\
    \ << index.query(l,r) << '\\n';\n    }\n}\n"
  dependsOn:
  - fast/dp/RangeLIS.hpp
  - fast/dp/SubunitMongeProduct.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
---
