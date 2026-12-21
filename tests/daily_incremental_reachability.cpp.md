---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IncrementalReachability.hpp
    title: "\u6709\u5411\u8FBA\u8FFD\u52A0\u3068\u30AA\u30F3\u30E9\u30A4\u30F3\u5230\
      \u9054\u53EF\u80FD\u6027 (IncrementalReachability)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalReachability.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class IncrementalReachability {\n    using Word=std::uint64_t;\n    using Id=std::size_t;\n\
    \    int n_;\n    Id width_;\n    std::vector<Word> bits_;\n    std::vector<int>\
    \ counts_;\n    Word pairs_=0;\n\n    void check(int v) const {\n        if(v<0\
    \ || v>=n_) throw std::out_of_range(\"incremental reachability vertex\");\n  \
    \  }\n    static Word bit(int v) {return Word{1}<<(v%64);}\n    Word* row(int\
    \ v) {return bits_.data()+static_cast<Id>(v)*width_;}\n    const Word* row(int\
    \ v) const {return bits_.data()+static_cast<Id>(v)*width_;}\n    bool has(int\
    \ u,int v) const {return (row(u)[v/64]&bit(v))!=0;}\n\npublic:\n    explicit IncrementalReachability(int\
    \ n,std::span<const std::pair<int,int>> initial={})\n        :n_(n),width_(n>0?static_cast<Id>(n)/64+Id(n%64!=0):0)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative reachability size\"\
    );\n        if(width_ && static_cast<Id>(n)>bits_.max_size()/width_)\n       \
    \     throw std::length_error(\"reachability bit matrix\");\n        bits_.resize(static_cast<Id>(n)*width_);\n\
    \        counts_.resize(n);\n        for(int v=0;v<n;++v) row(v)[v/64]|=bit(v);\n\
    \        for(auto [u,v]:initial) {check(u);check(v);row(u)[v/64]|=bit(v);}\n \
    \       if(!initial.empty()) for(int v=0;v<n;++v) {\n            const Word* from=row(v);\n\
    \            for(int u=0;u<n;++u) if(u!=v && has(u,v)) {\n                Word*\
    \ to=row(u);\n                for(Id j=0;j<width_;++j) to[j]|=from[j];\n     \
    \       }\n        }\n        for(int v=0;v<n;++v) {\n            for(Id j=0;j<width_;++j)\
    \ counts_[v]+=std::popcount(row(v)[j]);\n            pairs_+=counts_[v];\n   \
    \     }\n    }\n\n    // Each new path uses u->v once between an old predecessor\
    \ of u and an old successor of v.\n    Word add_edge(int u,int v) {\n        check(u);check(v);\n\
    \        if(has(u,v)) return 0;\n        const Word* from=row(v);\n        Word\
    \ added=0;\n        for(int s=0;s<n_;++s) if(has(s,u)) {\n            Word* to=row(s);\n\
    \            int delta=0;\n            for(Id j=0;j<width_;++j) {\n          \
    \      delta+=std::popcount(from[j]&~to[j]);\n                to[j]|=from[j];\n\
    \            }\n            counts_[s]+=delta;added+=delta;\n        }\n     \
    \   pairs_+=added;\n        return added;\n    }\n\n    bool reachable(int u,int\
    \ v) const {check(u);check(v);return has(u,v);}\n    int reachable_count_from(int\
    \ u) const {check(u);return counts_[u];}\n    Word reachable_pairs() const {return\
    \ pairs_;}\n\n    std::vector<int> reachable_vertices(int u) const {\n       \
    \ check(u);\n        std::vector<int> out;\n        out.reserve(counts_[u]);\n\
    \        for(Id j=0;j<width_;++j) for(Word s=row(u)[j];s;s&=s-1)\n           \
    \ out.push_back(static_cast<int>(64*j+std::countr_zero(s)));\n        return out;\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"tests/daily_incremental_reachability.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/daily_incremental_reachability.cpp\"\n#include\
    \ <random>\n#line 7 \"tests/daily_incremental_reachability.cpp\"\nusing namespace\
    \ eez::daily;\n\nint main() {\n    std::mt19937 rng(726351);\n    auto r=[&](unsigned\
    \ bound){return static_cast<int>(rng()%bound);};\n    for(int it=0;it<1450;++it)\
    \ {\n        const int n=1+r(28),m=r(30);\n        std::vector<std::pair<int,int>>\
    \ initial;\n        std::vector<std::vector<int>> g(n);\n        for(int i=0;i<m;++i)\
    \ {\n            int u=r(n),v=r(n);\n            initial.emplace_back(u,v);g[u].push_back(v);\n\
    \        }\n        IncrementalReachability reach(n,initial);\n        auto check=[&]()\
    \ {\n            std::uint64_t total=0;\n            for(int s=0;s<n;++s) {\n\
    \                std::vector<int> q{s},targets;\n                std::vector<bool>\
    \ seen(n);\n                seen[s]=true;\n                for(std::size_t i=0;i<q.size();++i)\
    \ for(int u:g[q[i]]) if(!seen[u]) {\n                    seen[u]=true;q.push_back(u);\n\
    \                }\n                for(int u=0;u<n;++u) {\n                 \
    \   assert(reach.reachable(s,u)==seen[u]);\n                    if(seen[u]) targets.push_back(u);\n\
    \                }\n                assert(reach.reachable_vertices(s)==targets);\n\
    \                assert(reach.reachable_count_from(s)==static_cast<int>(targets.size()));\n\
    \                total+=targets.size();\n            }\n            assert(reach.reachable_pairs()==total);\n\
    \            return total;\n        };\n        auto previous=check();\n     \
    \   for(int op=0;op<35;++op) {\n            const int u=r(n),v=r(n);\n       \
    \     g[u].push_back(v);\n            const auto delta=reach.add_edge(u,v),total=check();\n\
    \            assert(delta==total-previous);previous=total;\n        }\n    }\n\
    \    constexpr int n=4097;\n    IncrementalReachability chain(n);\n    for(int\
    \ u=n-2;u>=0;--u) assert(chain.add_edge(u,u+1)==static_cast<std::uint64_t>(n-u-1));\n\
    \    assert(chain.reachable_count_from(64)==n-64);\n    assert(chain.add_edge(n-1,0)==std::uint64_t(n)*(n-1)/2);\n\
    \    assert(chain.reachable_pairs()==std::uint64_t(n)*n);\n    assert(chain.add_edge(100,650)==0);\n\
    \    assert(IncrementalReachability(0).reachable_pairs()==0);\n}\n"
  code: "#include \"../daily/graph/IncrementalReachability.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <random>\n#include <utility>\n#include <vector>\n\
    using namespace eez::daily;\n\nint main() {\n    std::mt19937 rng(726351);\n \
    \   auto r=[&](unsigned bound){return static_cast<int>(rng()%bound);};\n    for(int\
    \ it=0;it<1450;++it) {\n        const int n=1+r(28),m=r(30);\n        std::vector<std::pair<int,int>>\
    \ initial;\n        std::vector<std::vector<int>> g(n);\n        for(int i=0;i<m;++i)\
    \ {\n            int u=r(n),v=r(n);\n            initial.emplace_back(u,v);g[u].push_back(v);\n\
    \        }\n        IncrementalReachability reach(n,initial);\n        auto check=[&]()\
    \ {\n            std::uint64_t total=0;\n            for(int s=0;s<n;++s) {\n\
    \                std::vector<int> q{s},targets;\n                std::vector<bool>\
    \ seen(n);\n                seen[s]=true;\n                for(std::size_t i=0;i<q.size();++i)\
    \ for(int u:g[q[i]]) if(!seen[u]) {\n                    seen[u]=true;q.push_back(u);\n\
    \                }\n                for(int u=0;u<n;++u) {\n                 \
    \   assert(reach.reachable(s,u)==seen[u]);\n                    if(seen[u]) targets.push_back(u);\n\
    \                }\n                assert(reach.reachable_vertices(s)==targets);\n\
    \                assert(reach.reachable_count_from(s)==static_cast<int>(targets.size()));\n\
    \                total+=targets.size();\n            }\n            assert(reach.reachable_pairs()==total);\n\
    \            return total;\n        };\n        auto previous=check();\n     \
    \   for(int op=0;op<35;++op) {\n            const int u=r(n),v=r(n);\n       \
    \     g[u].push_back(v);\n            const auto delta=reach.add_edge(u,v),total=check();\n\
    \            assert(delta==total-previous);previous=total;\n        }\n    }\n\
    \    constexpr int n=4097;\n    IncrementalReachability chain(n);\n    for(int\
    \ u=n-2;u>=0;--u) assert(chain.add_edge(u,u+1)==static_cast<std::uint64_t>(n-u-1));\n\
    \    assert(chain.reachable_count_from(64)==n-64);\n    assert(chain.add_edge(n-1,0)==std::uint64_t(n)*(n-1)/2);\n\
    \    assert(chain.reachable_pairs()==std::uint64_t(n)*n);\n    assert(chain.add_edge(100,650)==0);\n\
    \    assert(IncrementalReachability(0).reachable_pairs()==0);\n}\n"
  dependsOn:
  - daily/graph/IncrementalReachability.hpp
  isVerificationFile: false
  path: tests/daily_incremental_reachability.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_reachability.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_reachability.cpp
- /library/tests/daily_incremental_reachability.cpp.html
title: tests/daily_incremental_reachability.cpp
---
