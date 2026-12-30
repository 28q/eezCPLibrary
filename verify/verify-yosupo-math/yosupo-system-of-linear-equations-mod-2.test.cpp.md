---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/BinarySystem.hpp
    title: "\u4E8C\u5143\u4F53 GF(2) \u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\
      \u30FB\u6838\u30FB\u9006\u884C\u5217\uFF08\u30D3\u30C3\u30C8\u8A70\u3081\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2
    links:
    - https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2\"\
    \n#line 2 \"fast/linear-algebra/BinarySystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Packed matrix over F_2. Bit j\
    \ of a row lives at word j/64, bit j%64.\n// Store U with U*A reduced; a zero\
    \ row can then certify inconsistency.\nclass BinarySystem {\npublic:\n    using\
    \ Row = std::vector<std::uint64_t>;\n    struct Answer { bool feasible; Row solution,\
    \ obstruction; };\n\nprivate:\n    int n_, m_, rank_ = 0, width_;\n    std::vector<Row>\
    \ a_;\n    std::vector<int> pivot_;\n\n    static int words(int n) { return n/64\
    \ + (n%64 != 0); }\n    static void check(const Row& row, int n) {\n        if\
    \ (row.size() != std::size_t(words(n)) ||\n            (n%64 && (row.back() >>\
    \ (n%64)) != 0))\n            throw std::invalid_argument(\"packed binary vector\"\
    );\n    }\n    static void set(Row& row, int j) {\n        row[j/64] |= std::uint64_t(1)\
    \ << (j%64);\n    }\n    static bool get(const Row& row, int j) {\n        return\
    \ ((row[j/64] >> (j%64)) & 1) != 0;\n    }\n    static void add(Row& a, const\
    \ Row& b, int start) {\n        for (int j = start; j < int(a.size()); ++j) a[j]\
    \ ^= b[j];\n    }\n    Row transform(int i) const {\n        return {a_[i].begin()+width_,\
    \ a_[i].end()};\n    }\n\n    // At entry, rows rank_..m_ vanish in all preceding\
    \ columns.\n    // A panel never straddles a word. Select a maximal independent\n\
    \    // set of its short masks before touching the long rows.\n    void eliminate(int\
    \ bits) {\n        const int size = 1 << bits, total = width_+words(m_);\n   \
    \     std::vector<int> span(size), index(size);\n        std::vector<Row> table;\n\
    \        for (int col = 0; col < n_ && rank_ < m_;) {\n            const int word\
    \ = col/64, shift = col%64;\n            const int b = std::min({bits, n_-col,\
    \ 64-shift});\n            const int limit = 1 << b;\n            auto mask =\
    \ [&](int i) {\n                return int((a_[i][word] >> shift) & std::uint64_t(limit-1));\n\
    \            };\n            std::fill_n(index.begin(), limit, -1);\n        \
    \    index[0] = 0;\n            int p = 0;\n            for (int i = rank_; i\
    \ < m_ && p < b; ++i) {\n                int x = mask(i);\n                if\
    \ (index[x] >= 0) continue;\n                int old = 1 << p;\n             \
    \   for (int j = 0; j < old; ++j) {\n                    span[old+j] = span[j]^x;\n\
    \                    index[span[old+j]] = old+j;\n                }\n        \
    \        a_[rank_+p].swap(a_[i]);\n                ++p;\n            }\n     \
    \       if (!p) { col += b; continue; }\n\n            // Only p independent rows\
    \ need conventional elimination.\n            int done = 0, active = 0;\n    \
    \        for (int j = 0; j < b && done < p; ++j) {\n                const int\
    \ bit = 1 << j;\n                int i = rank_+done;\n                while (i\
    \ < rank_+p && !(mask(i)&bit)) ++i;\n                if (i == rank_+p) continue;\n\
    \                const int r = rank_+done++;\n                a_[r].swap(a_[i]);\n\
    \                for (int v = rank_; v < rank_+p; ++v)\n                    if\
    \ (v != r && (mask(v)&bit)) add(a_[v], a_[r], word);\n                pivot_[col+j]\
    \ = r;\n                active |= bit;\n            }\n\n            // The identity\
    \ submatrix at the active columns gives\n            // coefficients in this new\
    \ basis by direct bit extraction.\n            const int rows = 1 << p;\n    \
    \        while (int(table.size()) < rows) table.emplace_back(total, 0);\n    \
    \        for (int h = 1; h < rows; ++h) {\n                int j = std::countr_zero(unsigned(h)),\
    \ prev = h&(h-1);\n                span[h] = span[prev] | (mask(rank_+j)&active);\n\
    \                index[span[h]] = h;\n                const auto& y = a_[rank_+j];\n\
    \                for (int v = word; v < total; ++v)\n                    table[h][v]\
    \ = table[prev][v] ^ y[v];\n            }\n            for (int i = 0; i < m_;\
    \ ++i) {\n                if (rank_ <= i && i < rank_+p) continue;\n         \
    \       int h = index[mask(i)&active];\n                if (h) add(a_[i], table[h],\
    \ word);\n            }\n            rank_ += p;\n            col += b;\n    \
    \    }\n    }\n\npublic:\n    BinarySystem(int columns, const std::vector<Row>&\
    \ rows, int panel_bits = 8)\n        : n_(columns), m_(0), width_(0) {\n     \
    \   if (n_ < 0 || panel_bits < 1 || panel_bits > 10)\n            throw std::invalid_argument(\"\
    binary matrix shape or panel size\");\n        if (rows.size() > INT_MAX) throw\
    \ std::length_error(\"too many binary equations\");\n        m_ = int(rows.size());\n\
    \        width_ = words(n_);\n        for (const auto& r : rows) check(r,n_);\n\
    \        pivot_.assign(n_, -1);\n        a_.reserve(m_);\n        for (int i =\
    \ 0; i < m_; ++i) {\n            a_.emplace_back(width_+words(m_), 0);\n     \
    \       std::copy(rows[i].begin(), rows[i].end(), a_.back().begin());\n      \
    \      a_.back()[width_+i/64] |= std::uint64_t(1) << (i%64);\n        }\n    \
    \    eliminate(panel_bits);\n    }\n    int rank() const { return rank_; }\n\n\
    \    Answer solve(const Row& rhs) const {\n        check(rhs, m_);\n        std::vector<unsigned\
    \ char> reduced(rank_);\n        for (int i = m_-1; i >= 0; --i) {\n         \
    \   std::uint64_t x = 0;\n            for (int j = 0; j < words(m_); ++j)\n  \
    \              x ^= a_[i][width_+j] & rhs[j];\n            int bit = std::popcount(x)&1;\n\
    \            if (i < rank_) reduced[i] = static_cast<unsigned char>(bit);\n  \
    \          else if (bit) return {false, {}, transform(i)};\n        }\n      \
    \  Row x(width_, 0);\n        for (int j = 0; j < n_; ++j)\n            if (pivot_[j]\
    \ >= 0 && reduced[pivot_[j]]) set(x, j);\n        return {true, std::move(x),\
    \ {}};\n    }\n\n    std::vector<Row> kernel() const {\n        std::vector<Row>\
    \ out;\n        out.reserve(n_-rank_);\n        for (int free = 0; free < n_;\
    \ ++free) if (pivot_[free] < 0) {\n            Row x(width_, 0);\n           \
    \ set(x, free);\n            for (int j = 0; j < n_; ++j)\n                if\
    \ (pivot_[j] >= 0 && get(a_[pivot_[j]], free)) set(x, j);\n            out.push_back(std::move(x));\n\
    \        }\n        return out;\n    }\n\n    std::optional<std::vector<Row>>\
    \ inverse() const {\n        if (rank_ != n_ || m_ != n_) return std::nullopt;\n\
    \        std::vector<Row> inv;\n        inv.reserve(n_);\n        for (int i :\
    \ pivot_) inv.push_back(transform(i));\n        return inv;\n    }\n};\n} // namespace\
    \ eez::fast\n#line 3 \"verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp\"\
    \n#include <iostream>\n#include <string>\nusing R=std::vector<std::uint64_t>;\n\
    R read(int n){R r((n+63)/64);std::string s;if(n)std::cin>>s;for(int i=0;i<n;++i)if(s[i]=='1')r[i/64]|=std::uint64_t(1)<<(i%64);return\
    \ r;}\nvoid print(const R& r,int n){for(int i=0;i<n;++i)std::cout<<char('0'+((r[i/64]>>(i%64))&1));std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n))return\
    \ 0;\n#ifdef INVERSE\n m=n;\n#else\n std::cin>>m;\n#endif\n std::vector<R> a(n);for(auto&\
    \ r:a)r=read(m);eez::fast::BinarySystem f(m,a);\n#ifdef INVERSE\n auto b=f.inverse();if(!b){std::cout<<-1<<'\\\
    n';return 0;}for(auto& r:*b)print(r,n);\n#else\n auto z=f.solve(read(n));if(!z.feasible){std::cout<<-1<<'\\\
    n';return 0;}\n auto b=f.kernel();std::cout<<b.size()<<'\\n';print(z.solution,m);for(auto&\
    \ r:b)print(r,m);\n#endif\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2\"\
    \n#include \"../../fast/linear-algebra/BinarySystem.hpp\"\n#include <iostream>\n\
    #include <string>\nusing R=std::vector<std::uint64_t>;\nR read(int n){R r((n+63)/64);std::string\
    \ s;if(n)std::cin>>s;for(int i=0;i<n;++i)if(s[i]=='1')r[i/64]|=std::uint64_t(1)<<(i%64);return\
    \ r;}\nvoid print(const R& r,int n){for(int i=0;i<n;++i)std::cout<<char('0'+((r[i/64]>>(i%64))&1));std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n))return\
    \ 0;\n#ifdef INVERSE\n m=n;\n#else\n std::cin>>m;\n#endif\n std::vector<R> a(n);for(auto&\
    \ r:a)r=read(m);eez::fast::BinarySystem f(m,a);\n#ifdef INVERSE\n auto b=f.inverse();if(!b){std::cout<<-1<<'\\\
    n';return 0;}for(auto& r:*b)print(r,n);\n#else\n auto z=f.solve(read(n));if(!z.feasible){std::cout<<-1<<'\\\
    n';return 0;}\n auto b=f.kernel();std::cout<<b.size()<<'\\n';print(z.solution,m);for(auto&\
    \ r:b)print(r,m);\n#endif\n}\n"
  dependsOn:
  - fast/linear-algebra/BinarySystem.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp.html
title: verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
---
