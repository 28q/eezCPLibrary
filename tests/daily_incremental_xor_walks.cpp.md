---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IncrementalXorWalks.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B XOR \u6B69\u9053\u7A7A\
      \u9593 (IncrementalXorWalks)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalXorWalks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalXorWalks.hpp.html\n\
    #include <bit>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral\
    \ Word>\nrequires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)\n\
    struct XorWalkSpace {\n    Word offset;\n    std::vector<Word> pivots; // Nonzero\
    \ echelon rows, in decreasing leading-bit order.\n\n    int rank() const { return\
    \ static_cast<int>(pivots.size()); }\n    Word minimum() const {\n        Word\
    \ x = offset;\n        for (Word w : pivots) if ((x^w) < x) x ^= w;\n        return\
    \ x;\n    }\n    Word maximum() const {\n        Word x = offset;\n        for\
    \ (Word w : pivots) if ((x^w) > x) x ^= w;\n        return x;\n    }\n    bool\
    \ contains(Word value) const {\n        Word x = value^offset;\n        for (Word\
    \ w : pivots) if ((x^w) < x) x ^= w;\n        return !x;\n    }\n    std::optional<Word>\
    \ kth(Word k) const {\n        int r = rank();\n        if (r < std::numeric_limits<Word>::digits\
    \ && (k>>r)) return std::nullopt;\n        Word x = offset;\n        for (Word\
    \ w : pivots) {\n            const int b = std::bit_width(w)-1;\n            if\
    \ (((x>>b)^(k>>--r))&Word{1}) x ^= w;\n        }\n        return x;\n    }\n};\n\
    \ntemplate<std::unsigned_integral Word>\nrequires (!std::same_as<Word,bool> &&\
    \ std::same_as<Word,std::remove_cv_t<Word>>)\nclass IncrementalXorWalks {\n  \
    \  std::vector<int> parent,size;\n    std::vector<Word> potential;\n    std::vector<std::vector<Word>>\
    \ basis;\n\n    static std::size_t checked(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative XOR walk graph size\");\n        return n;\n\
    \    }\n    std::pair<int,Word> find(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= parent.size())\n            throw std::out_of_range(\"XOR walk vertex\");\n\
    \        Word sum = 0;\n        while (parent[v] != v) { sum ^= potential[v];\
    \ v = parent[v]; }\n        return {v,sum};\n    }\n    static void add_row(std::vector<Word>&\
    \ rows,Word x) {\n        for (auto it = rows.begin(); x && it != rows.end();\
    \ ++it) {\n            const int a = std::bit_width(x),b = std::bit_width(*it);\n\
    \            if (a > b) { rows.insert(it,x); return; }\n            if (a == b)\
    \ x ^= *it;\n        }\n        if (x) rows.push_back(x);\n    }\n\npublic:\n\
    \    explicit IncrementalXorWalks(int n) : parent(checked(n)),size(n,1),potential(n),basis(n)\
    \ {\n        std::iota(parent.begin(),parent.end(),0);\n    }\n    void insert(int\
    \ u,int v,Word label) {\n        auto [a,x] = find(u);\n        auto [b,y] = find(v);\n\
    \        const Word relation = x^y^label;\n        if (a == b) { add_row(basis[a],relation);\
    \ return; }\n        if (size[a] < size[b]) std::swap(a,b);\n        parent[b]\
    \ = a;\n        size[a] += size[b];\n        potential[b] = relation;\n      \
    \  if (basis[a].size() < basis[b].size()) basis[a].swap(basis[b]);\n        for\
    \ (Word w : basis[b]) add_row(basis[a],w);\n        std::vector<Word>().swap(basis[b]);\n\
    \    }\n    // All XORs obtainable by arbitrary walks, including repeated edges.\n\
    \    std::optional<XorWalkSpace<Word>> query(int u,int v) const {\n        const\
    \ auto [a,x] = find(u);\n        const auto [b,y] = find(v);\n        if (a !=\
    \ b) return std::nullopt;\n        return XorWalkSpace<Word>{static_cast<Word>(x^y),basis[a]};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_incremental_xor_walks.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\
    int main() {\n    std::mt19937 rng(499763);\n    for(int trial=0;trial<4400;++trial)\
    \ {\n        int n=1+rng()%15;\n        IncrementalXorWalks<unsigned> x(n);\n\
    \        std::vector<std::vector<std::pair<int,unsigned>>> g(n);\n        for(int\
    \ q=0;q<54;++q) {\n            int a=rng()%n,b=rng()%n,w=rng()%32;\n         \
    \   x.insert(a,b,w);\n            g[a].emplace_back(b,w);g[b].emplace_back(a,w);\n\
    \            int u=rng()%n,v=rng()%n;\n            std::vector<std::array<bool,32>>\
    \ reach(n);\n            std::vector<std::pair<int,unsigned>> todo{ {u,0} };\n\
    \            reach[u][0]=true;\n            for(std::size_t i=0;i<todo.size();++i)\
    \ {\n                const auto [p,k]=todo[i];\n                for(auto [y,e]:g[p])if(!reach[y][k^e])\
    \ {\n                    reach[y][k^e]=true;todo.emplace_back(y,k^e);\n      \
    \          }\n            }\n            std::vector<unsigned> oracle;\n     \
    \       for(unsigned k=0;k<32;++k)if(reach[v][k])oracle.push_back(k);\n      \
    \      const auto s=x.query(u,v);\n            assert(bool(s)==!oracle.empty());\n\
    \            if(!s)continue;\n            assert((1u<<s->rank())==oracle.size());\n\
    \            assert(s->minimum()==oracle.front() && s->maximum()==oracle.back());\n\
    \            for(unsigned k=0;k<oracle.size();++k)assert(s->kth(k)==oracle[k]);\n\
    \            assert(!s->kth(oracle.size()));\n            for(unsigned k=0;k<32;++k)assert(s->contains(k)==reach[v][k]);\n\
    \        }\n    }\n    IncrementalXorWalks<std::uint64_t> full(2);\n    for(int\
    \ b=0;b<64;++b)full.insert(b%2,b%2,std::uint64_t{1}<<b);\n    assert(!full.query(0,1));\n\
    \    full.insert(0,1,7);\n    const auto all=full.query(0,1);\n    assert(all->rank()==64\
    \ && all->kth(~std::uint64_t{0})==~std::uint64_t{0});\n    assert(all->kth(1309836000051ULL)==1309836000051ULL);\n\
    \    IncrementalXorWalks<unsigned char> tiny(1);\n    tiny.insert(0,0,128);\n\
    \    assert(tiny.query(0,0)->kth(1)==128 && !tiny.query(0,0)->kth(2));\n    constexpr\
    \ int n=160000;\n    IncrementalXorWalks<unsigned> chain(n);\n    for(int v=1;v<n;++v)chain.insert(v-1,v,1);\n\
    \    assert(chain.query(0,n-1)->rank()==0 && chain.query(0,n-1)->minimum()==1);\n\
    \    chain.insert(0,n-1,1u<<31);\n    const auto s=chain.query(0,n-1);\n    assert(s->rank()==1\
    \ && s->minimum()==1 && s->maximum()==1u<<31);\n}\n"
  code: "#include \"../daily/graph/IncrementalXorWalks.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main() {\n\
    \    std::mt19937 rng(499763);\n    for(int trial=0;trial<4400;++trial) {\n  \
    \      int n=1+rng()%15;\n        IncrementalXorWalks<unsigned> x(n);\n      \
    \  std::vector<std::vector<std::pair<int,unsigned>>> g(n);\n        for(int q=0;q<54;++q)\
    \ {\n            int a=rng()%n,b=rng()%n,w=rng()%32;\n            x.insert(a,b,w);\n\
    \            g[a].emplace_back(b,w);g[b].emplace_back(a,w);\n            int u=rng()%n,v=rng()%n;\n\
    \            std::vector<std::array<bool,32>> reach(n);\n            std::vector<std::pair<int,unsigned>>\
    \ todo{ {u,0} };\n            reach[u][0]=true;\n            for(std::size_t i=0;i<todo.size();++i)\
    \ {\n                const auto [p,k]=todo[i];\n                for(auto [y,e]:g[p])if(!reach[y][k^e])\
    \ {\n                    reach[y][k^e]=true;todo.emplace_back(y,k^e);\n      \
    \          }\n            }\n            std::vector<unsigned> oracle;\n     \
    \       for(unsigned k=0;k<32;++k)if(reach[v][k])oracle.push_back(k);\n      \
    \      const auto s=x.query(u,v);\n            assert(bool(s)==!oracle.empty());\n\
    \            if(!s)continue;\n            assert((1u<<s->rank())==oracle.size());\n\
    \            assert(s->minimum()==oracle.front() && s->maximum()==oracle.back());\n\
    \            for(unsigned k=0;k<oracle.size();++k)assert(s->kth(k)==oracle[k]);\n\
    \            assert(!s->kth(oracle.size()));\n            for(unsigned k=0;k<32;++k)assert(s->contains(k)==reach[v][k]);\n\
    \        }\n    }\n    IncrementalXorWalks<std::uint64_t> full(2);\n    for(int\
    \ b=0;b<64;++b)full.insert(b%2,b%2,std::uint64_t{1}<<b);\n    assert(!full.query(0,1));\n\
    \    full.insert(0,1,7);\n    const auto all=full.query(0,1);\n    assert(all->rank()==64\
    \ && all->kth(~std::uint64_t{0})==~std::uint64_t{0});\n    assert(all->kth(1309836000051ULL)==1309836000051ULL);\n\
    \    IncrementalXorWalks<unsigned char> tiny(1);\n    tiny.insert(0,0,128);\n\
    \    assert(tiny.query(0,0)->kth(1)==128 && !tiny.query(0,0)->kth(2));\n    constexpr\
    \ int n=160000;\n    IncrementalXorWalks<unsigned> chain(n);\n    for(int v=1;v<n;++v)chain.insert(v-1,v,1);\n\
    \    assert(chain.query(0,n-1)->rank()==0 && chain.query(0,n-1)->minimum()==1);\n\
    \    chain.insert(0,n-1,1u<<31);\n    const auto s=chain.query(0,n-1);\n    assert(s->rank()==1\
    \ && s->minimum()==1 && s->maximum()==1u<<31);\n}\n"
  dependsOn:
  - daily/graph/IncrementalXorWalks.hpp
  isVerificationFile: false
  path: tests/daily_incremental_xor_walks.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_xor_walks.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_xor_walks.cpp
- /library/tests/daily_incremental_xor_walks.cpp.html
title: tests/daily_incremental_xor_walks.cpp
---
