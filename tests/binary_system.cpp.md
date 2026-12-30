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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/BinarySystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html\n\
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
    \ eez::fast\n#line 2 \"tests/binary_system.cpp\"\n#include <cassert>\n#include\
    \ <random>\nusing B=eez::fast::BinarySystem;using R=B::Row;using Mat=std::vector<R>;\n\
    int words(int n){return (n+63)/64;}\nbool get(const R&a,int p){return (a[p/64]>>(p%64))&1;}\n\
    void set(R&a,int p){a[p/64]|=std::uint64_t(1)<<(p%64);}\nint dot(const R&a,const\
    \ R&b,size_t off=0){std::uint64_t z=0;for(size_t i=0;i<b.size();++i)z^=a[off+i]&b[i];return\
    \ std::popcount(z)&1;}\nstruct Naive{\n int n,m,w,r=0;Mat a;std::vector<int> pos;\n\
    \ Naive(int n0,const Mat& input,const R* rhs=nullptr):n(n0),m(input.size()),w(words(n)),a(input){\n\
    \  for(int i=0;i<m;++i){a[i].resize(w+(rhs?1:words(m)));if(rhs)a[i][w]=get(*rhs,i);else\
    \ a[i][w+i/64]=std::uint64_t(1)<<(i%64);}\n  for(int j=0;j<n&&r<m;++j){\n   int\
    \ p=r;while(p<m&&!get(a[p],j))++p;if(p==m)continue;\n   std::swap(a[p],a[r]);pos.push_back(j);\n\
    \   for(int z=0;z<m;++z)if(z!=r&&get(a[z],j))for(int k=j/64;k<int(a[z].size());++k)a[z][k]^=a[r][k];\n\
    \   ++r;\n  }\n }\n std::pair<bool,R> solve(const R& rhs,bool inline_rhs=false)const{\n\
    \  R x(w);for(int i=0;i<m;++i){int b=inline_rhs?a[i][w]:dot(a[i],rhs,w);\n   if(i>=r){if(b)return\
    \ {false,{}};}else if(b)set(x,pos[i]);\n  }\n  return {true,x};\n }\n};\nint main(){\n\
    \ std::mt19937_64 rng(523117);\n for(int tc=0;tc<800;++tc){\n  int n=rng()%155,m=rng()%132;\n\
    \  Mat a(m,R(words(n)));\n  for(int i=0;i<m;++i){\n   if(i&&tc%3==0){a[i]=a[i/2];continue;}\n\
    \   for(auto&x:a[i])x=rng();\n   if(n%64)a[i].back()&=(std::uint64_t(1)<<(n%64))-1;\n\
    \  }\n  B f(n,a,1+rng()%10);Naive ref(n,a);\n  assert(f.rank()==ref.r);\n  auto\
    \ ker=f.kernel();\n  assert(ker.size()==std::size_t(n-ref.r));\n  for(const auto&\
    \ x:ker)for(const auto& row:a)assert(dot(row,x)==0);\n  Naive indep(n,ker);\n\
    \  assert(indep.r==int(ker.size()));\n  for(int q=0;q<9;++q){\n   R rhs(words(m)),w(words(n));\n\
    \   for(auto&x:w)x=rng();\n   if(n%64)w.back()&=(std::uint64_t(1)<<(n%64))-1;\n\
    \   for(int i=0;i<m;++i)if(q%2?dot(a[i],w):bool(rng()%2))set(rhs,i);\n   auto\
    \ result=f.solve(rhs);auto expected=ref.solve(rhs);\n   assert(result.feasible==expected.first);\n\
    \   if(result.feasible){\n    assert(result.solution==expected.second&&result.obstruction.empty());\n\
    \    for(int j=0;j<m;++j)assert(dot(a[j],result.solution)==get(rhs,j));\n   }else{\n\
    \    assert(result.solution.empty()&&dot(result.obstruction,rhs));\n    R z(words(n));for(int\
    \ j=0;j<m;++j)if(get(result.obstruction,j))\n     for(int k=0;k<words(n);++k)z[k]^=a[j][k];\n\
    \    assert(z==R(words(n)));\n   }\n  }\n  auto inv=f.inverse();\n  assert(bool(inv)==(n==m&&ref.r==n));\n\
    \ }\n int n=129;\n Mat upper(n,R(words(n)));\n for(int i=0;i<n;++i){set(upper[i],i);for(int\
    \ j=i+1;j<n;++j)if(rng()%2)set(upper[i],j);}\n auto inverse=B(n,upper).inverse();assert(inverse);\n\
    \ for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n  bool a0=false;for(int k=0;k<n;++k)a0^=get(upper[i],k)&&get((*inverse)[k],j);\n\
    \  assert(a0==(i==j));\n }\n int bad=0;\n try{(void)B(2,{{4}});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)B(64,{{1,0}});}catch(const std::invalid_argument&){++bad;}\n try{(void)B(1,{},11);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)B(1,{{1}}).solve({2});}catch(const\
    \ std::invalid_argument&){++bad;}\n assert(bad==4);\n}\n"
  code: "#include \"../fast/linear-algebra/BinarySystem.hpp\"\n#include <cassert>\n\
    #include <random>\nusing B=eez::fast::BinarySystem;using R=B::Row;using Mat=std::vector<R>;\n\
    int words(int n){return (n+63)/64;}\nbool get(const R&a,int p){return (a[p/64]>>(p%64))&1;}\n\
    void set(R&a,int p){a[p/64]|=std::uint64_t(1)<<(p%64);}\nint dot(const R&a,const\
    \ R&b,size_t off=0){std::uint64_t z=0;for(size_t i=0;i<b.size();++i)z^=a[off+i]&b[i];return\
    \ std::popcount(z)&1;}\nstruct Naive{\n int n,m,w,r=0;Mat a;std::vector<int> pos;\n\
    \ Naive(int n0,const Mat& input,const R* rhs=nullptr):n(n0),m(input.size()),w(words(n)),a(input){\n\
    \  for(int i=0;i<m;++i){a[i].resize(w+(rhs?1:words(m)));if(rhs)a[i][w]=get(*rhs,i);else\
    \ a[i][w+i/64]=std::uint64_t(1)<<(i%64);}\n  for(int j=0;j<n&&r<m;++j){\n   int\
    \ p=r;while(p<m&&!get(a[p],j))++p;if(p==m)continue;\n   std::swap(a[p],a[r]);pos.push_back(j);\n\
    \   for(int z=0;z<m;++z)if(z!=r&&get(a[z],j))for(int k=j/64;k<int(a[z].size());++k)a[z][k]^=a[r][k];\n\
    \   ++r;\n  }\n }\n std::pair<bool,R> solve(const R& rhs,bool inline_rhs=false)const{\n\
    \  R x(w);for(int i=0;i<m;++i){int b=inline_rhs?a[i][w]:dot(a[i],rhs,w);\n   if(i>=r){if(b)return\
    \ {false,{}};}else if(b)set(x,pos[i]);\n  }\n  return {true,x};\n }\n};\nint main(){\n\
    \ std::mt19937_64 rng(523117);\n for(int tc=0;tc<800;++tc){\n  int n=rng()%155,m=rng()%132;\n\
    \  Mat a(m,R(words(n)));\n  for(int i=0;i<m;++i){\n   if(i&&tc%3==0){a[i]=a[i/2];continue;}\n\
    \   for(auto&x:a[i])x=rng();\n   if(n%64)a[i].back()&=(std::uint64_t(1)<<(n%64))-1;\n\
    \  }\n  B f(n,a,1+rng()%10);Naive ref(n,a);\n  assert(f.rank()==ref.r);\n  auto\
    \ ker=f.kernel();\n  assert(ker.size()==std::size_t(n-ref.r));\n  for(const auto&\
    \ x:ker)for(const auto& row:a)assert(dot(row,x)==0);\n  Naive indep(n,ker);\n\
    \  assert(indep.r==int(ker.size()));\n  for(int q=0;q<9;++q){\n   R rhs(words(m)),w(words(n));\n\
    \   for(auto&x:w)x=rng();\n   if(n%64)w.back()&=(std::uint64_t(1)<<(n%64))-1;\n\
    \   for(int i=0;i<m;++i)if(q%2?dot(a[i],w):bool(rng()%2))set(rhs,i);\n   auto\
    \ result=f.solve(rhs);auto expected=ref.solve(rhs);\n   assert(result.feasible==expected.first);\n\
    \   if(result.feasible){\n    assert(result.solution==expected.second&&result.obstruction.empty());\n\
    \    for(int j=0;j<m;++j)assert(dot(a[j],result.solution)==get(rhs,j));\n   }else{\n\
    \    assert(result.solution.empty()&&dot(result.obstruction,rhs));\n    R z(words(n));for(int\
    \ j=0;j<m;++j)if(get(result.obstruction,j))\n     for(int k=0;k<words(n);++k)z[k]^=a[j][k];\n\
    \    assert(z==R(words(n)));\n   }\n  }\n  auto inv=f.inverse();\n  assert(bool(inv)==(n==m&&ref.r==n));\n\
    \ }\n int n=129;\n Mat upper(n,R(words(n)));\n for(int i=0;i<n;++i){set(upper[i],i);for(int\
    \ j=i+1;j<n;++j)if(rng()%2)set(upper[i],j);}\n auto inverse=B(n,upper).inverse();assert(inverse);\n\
    \ for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n  bool a0=false;for(int k=0;k<n;++k)a0^=get(upper[i],k)&&get((*inverse)[k],j);\n\
    \  assert(a0==(i==j));\n }\n int bad=0;\n try{(void)B(2,{{4}});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)B(64,{{1,0}});}catch(const std::invalid_argument&){++bad;}\n try{(void)B(1,{},11);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)B(1,{{1}}).solve({2});}catch(const\
    \ std::invalid_argument&){++bad;}\n assert(bad==4);\n}\n"
  dependsOn:
  - fast/linear-algebra/BinarySystem.hpp
  isVerificationFile: false
  path: tests/binary_system.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/binary_system.cpp
layout: document
redirect_from:
- /library/tests/binary_system.cpp
- /library/tests/binary_system.cpp.html
title: tests/binary_system.cpp
---
