---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LeftNeighborCopyPlan.hpp
    title: "\u5DE6\u96A3\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3057\u3066\u5217\u3092\
      \u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LeftNeighborCopyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One operation writes a[i] =\
    \ a[i-1] for 1 <= i < N. A sweep copies\n// left-to-right to destinations source+1,...,last,\
    \ at unit cost per write.\nstruct LeftNeighborCopyPlan {\n    struct Sweep { std::size_t\
    \ source, last; };\n    std::uint64_t count=0;\n    std::vector<Sweep> sweeps;\
    \ // execution order, sources strictly decreasing\n    template<class Visit>\n\
    \    void for_each_copy(Visit visit) const {\n        for(auto [source,last]:sweeps)\n\
    \            for(auto i=source;i<last;) visit(++i);\n    }\n};\n\nnamespace left_neighbor_copy_detail\
    \ {\ntemplate<class Seq,class Eq,class Emit>\nbool scan(const Seq& p,const Seq&\
    \ q,Eq& eq,Emit emit) {\n    using S=std::size_t;\n    const S n=p.size();if(n!=q.size())return\
    \ false;\n    S upper=n,active=n,right=0; // upper is an exclusive bound on candidate\
    \ origins\n    for(S w=n;w;--w) {\n        upper=std::min(upper,w);\n        while(upper\
    \ && !eq(p[upper-1],q[w-1])) --upper;\n        if(!upper)return false;\n     \
    \   const S src=upper-1;\n        if(src!=active) {\n            if(active<right)emit(active,right);\n\
    \            active=src;right=w-1;\n        }\n    }\n    if(active<right)emit(active,right);\n\
    \    return true;\n}\ntemplate<bool Keep,class Seq,class Eq>\nstd::optional<LeftNeighborCopyPlan>\
    \ solve(const Seq& p,const Seq& q,Eq& eq) {\n    LeftNeighborCopyPlan plan;\n\
    \    bool overflow=false;\n    const bool feasible=scan(p,q,eq,[&](std::size_t\
    \ s,std::size_t r) {\n        const auto d=r-s;\n        if(d>std::numeric_limits<std::uint64_t>::max()-plan.count)\
    \ overflow=true;\n        else plan.count+=static_cast<std::uint64_t>(d);\n  \
    \      if constexpr(Keep) plan.sweeps.push_back({s,r});\n    });\n    if(!feasible)return\
    \ std::nullopt;\n    if(overflow)throw std::overflow_error(\"left-neighbor copy\
    \ count exceeds uint64\");\n    return plan;\n}\n} // namespace left_neighbor_copy_detail\n\
    \ntemplate<class Seq,class Eq=std::equal_to<>>\nbool left_neighbor_copy_reachable(const\
    \ Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::scan(p,q,eq,[](auto,auto){});\n\
    }\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<std::uint64_t>\
    \ left_neighbor_copy_count(const Seq& p,const Seq& q,Eq eq={}) {\n    const auto\
    \ h=left_neighbor_copy_detail::solve<false>(p,q,eq);\n    if(!h)return std::nullopt;\n\
    \    return h->count;\n}\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<LeftNeighborCopyPlan>\
    \ left_neighbor_copy_plan(const Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::solve<true>(p,q,eq);\n\
    }\n} // namespace eez::daily\n#line 2 \"tests/daily_left_neighbor_copy_plan.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <string>\n#line 10 \"tests/daily_left_neighbor_copy_plan.cpp\"\
    \nusing namespace eez::daily;\nusing V=std::vector<int>;\nusing S=std::size_t;\n\
    \n// Directed BFS of physical value sequences. The oracle neither tags origins\n\
    // nor uses monotonicity, a greedy matcher, or the compressed-sweep proof.\nstd::map<V,int>\
    \ bfs(const V& p) {\n    std::map<V,int>d{{p,0}};std::queue<V> q;q.push(p);\n\
    \    while(!q.empty()) {\n        auto a=q.front();q.pop();int nd=d.at(a)+1;\n\
    \        for(S i=1;i<a.size();++i) if(a[i]!=a[i-1]) {\n            auto b=a;b[i]=b[i-1];\n\
    \            if(d.emplace(b,nd).second)q.push(b);\n        }\n    }\n    return\
    \ d;\n}\nvoid replay(V p,const V& q,const LeftNeighborCopyPlan& h) {\n    std::uint64_t\
    \ count=0;S prev=p.size(),last=p.size();\n    for(auto s:h.sweeps) {\n       \
    \ assert(s.source<prev && s.last<last && s.source<s.last && s.last<p.size());\n\
    \        prev=s.source;last=s.last;\n    }\n    h.for_each_copy([&](S i){assert(i>0\
    \ && i<p.size() && p[i]!=p[i-1]);p[i]=p[i-1];++count;});\n    assert(count==h.count\
    \ && p==q);\n}\n// A second, deliberately slower oracle enumerates every admissible\
    \ origin at\n// each position. Continue the previous origin for cost 1, or start\
    \ using a\n// higher original index k and pay the whole distance i-k to reach\
    \ this cell.\nint origin_dp(const V& p,const V& q) {\n    if(p.empty())return\
    \ 0;\n    constexpr int inf=1000000;std::vector<int> d(p.size(),inf);\n    if(p[0]==q[0])d[0]=0;\n\
    \    for(S i=1;i<p.size();++i) {\n        std::vector<int> e(p.size(),inf);int\
    \ earlier=inf;\n        for(S k=0;k<=i;++k){\n            if(p[k]==q[i])e[k]=std::min(d[k]+1,earlier+int(i-k));\n\
    \            earlier=std::min(earlier,d[k]);\n        }\n        d.swap(e);\n\
    \    }\n    return std::min(inf,*std::min_element(d.begin(),d.end()));\n}\nint\
    \ main() {\n    S pairs=0,witnesses=0;\n    for(int k:{2,3})for(int n=0,m=1;n<=(k==2?8:6);++n,m*=k)\
    \ {\n        std::vector<V> words(m,V(n));\n        for(int v=0;v<m;++v){int t=v;for(int\
    \ j=0;j<n;++j){words[v][j]=t%k;t/=k;}}\n        for(auto& p:words) {\n       \
    \     auto d=bfs(p);\n            for(auto& q:words) {\n                auto it=d.find(q);bool\
    \ ok=it!=d.end();++pairs;\n                assert(left_neighbor_copy_reachable(p,q)==ok);\n\
    \                auto count=left_neighbor_copy_count(p,q);auto h=left_neighbor_copy_plan(p,q);\n\
    \                assert(bool(count)==ok && bool(h)==ok);if(!ok)continue;\n   \
    \             ++witnesses;assert(*count==std::uint64_t(it->second) && h->count==*count);replay(p,q,*h);\n\
    \            }\n        }\n    }\n    {\n        V p{0,1,0,0},q{0,0,0,1};\n  \
    \      auto h=left_neighbor_copy_plan(p,q);assert(h && h->count==4);replay(p,q,*h);\n\
    \        assert(!left_neighbor_copy_count(q,p) && !left_neighbor_copy_plan(V{},p));\n\
    \        auto eq=[](char x,char y){return (x|32)==(y|32);};\n        assert(left_neighbor_copy_count(std::string(\"\
    aBaA\"),std::string(\"AaaB\"),eq)==4);\n    }\n    {\n        std::mt19937 rng(2113);\n\
    \        for(int trial=0;trial<1500;++trial) {\n            const S n=1+rng()%80;V\
    \ a(n),b;\n            for(auto& x:a)x=int(rng()%5);\n            b=a;\n     \
    \       if(trial%3) {\n                for(S k=0;k<10*n && n>1;++k) {S i=1+rng()%(n-1);b[i]=b[i-1];}\n\
    \            } else {\n                for(auto& x:b)x=int(rng()%5);\n       \
    \     }\n            auto w=left_neighbor_copy_plan(a,b);int exact=origin_dp(a,b);\n\
    \            assert(bool(w)==(exact<1000000));\n            if(w){assert(w->count==std::uint64_t(exact));replay(a,b,*w);}\n\
    \        }\n    }\n    {\n        // N=200k distinct input with quadratic optimal\
    \ expansion. Check range\n        // writes backwards by assigning only still-unpainted\
    \ positions (DSU).\n        constexpr S n=200000,h=n/2;\n        V p(n),q(n),actual(n);std::iota(p.begin(),p.end(),0);\n\
    \        for(S i=h;i<n;++i)q[i]=int(i-h+1);\n        auto w=left_neighbor_copy_plan(p,q);\n\
    \        assert(w && w->count==std::uint64_t(h)*h-1 && w->sweeps.size()==h+1);\n\
    \        std::vector<S> next(n+1);std::iota(next.begin(),next.end(),0);actual=p;\n\
    \        auto find=[&](S i){\n            while(next[i]!=i){next[i]=next[next[i]];i=next[i];}\n\
    \            return i;\n        };\n        S prev=n;for(auto s:w->sweeps) {assert(s.source<prev);prev=s.source;}\n\
    \        for(auto it=w->sweeps.rbegin();it!=w->sweeps.rend();++it) {\n       \
    \     for(S i=find(it->source+1);i<=it->last;i=find(i)) {\n                actual[i]=p[it->source];next[i]=find(i+1);\n\
    \            }\n        }\n        assert(actual==q);\n    }\n    std::cout<<pairs<<\"\
    \ directed BFS pairs, \"<<witnesses<<\" shortest schedules replayed, \"\n    \
    \         <<\"1500 origin-DP controls; 200k compressed 9999999999 writes verified\\\
    n\";\n}\n"
  code: "#include \"../daily/algorithm/LeftNeighborCopyPlan.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <queue>\n#include\
    \ <random>\n#include <string>\n#include <vector>\nusing namespace eez::daily;\n\
    using V=std::vector<int>;\nusing S=std::size_t;\n\n// Directed BFS of physical\
    \ value sequences. The oracle neither tags origins\n// nor uses monotonicity,\
    \ a greedy matcher, or the compressed-sweep proof.\nstd::map<V,int> bfs(const\
    \ V& p) {\n    std::map<V,int>d{{p,0}};std::queue<V> q;q.push(p);\n    while(!q.empty())\
    \ {\n        auto a=q.front();q.pop();int nd=d.at(a)+1;\n        for(S i=1;i<a.size();++i)\
    \ if(a[i]!=a[i-1]) {\n            auto b=a;b[i]=b[i-1];\n            if(d.emplace(b,nd).second)q.push(b);\n\
    \        }\n    }\n    return d;\n}\nvoid replay(V p,const V& q,const LeftNeighborCopyPlan&\
    \ h) {\n    std::uint64_t count=0;S prev=p.size(),last=p.size();\n    for(auto\
    \ s:h.sweeps) {\n        assert(s.source<prev && s.last<last && s.source<s.last\
    \ && s.last<p.size());\n        prev=s.source;last=s.last;\n    }\n    h.for_each_copy([&](S\
    \ i){assert(i>0 && i<p.size() && p[i]!=p[i-1]);p[i]=p[i-1];++count;});\n    assert(count==h.count\
    \ && p==q);\n}\n// A second, deliberately slower oracle enumerates every admissible\
    \ origin at\n// each position. Continue the previous origin for cost 1, or start\
    \ using a\n// higher original index k and pay the whole distance i-k to reach\
    \ this cell.\nint origin_dp(const V& p,const V& q) {\n    if(p.empty())return\
    \ 0;\n    constexpr int inf=1000000;std::vector<int> d(p.size(),inf);\n    if(p[0]==q[0])d[0]=0;\n\
    \    for(S i=1;i<p.size();++i) {\n        std::vector<int> e(p.size(),inf);int\
    \ earlier=inf;\n        for(S k=0;k<=i;++k){\n            if(p[k]==q[i])e[k]=std::min(d[k]+1,earlier+int(i-k));\n\
    \            earlier=std::min(earlier,d[k]);\n        }\n        d.swap(e);\n\
    \    }\n    return std::min(inf,*std::min_element(d.begin(),d.end()));\n}\nint\
    \ main() {\n    S pairs=0,witnesses=0;\n    for(int k:{2,3})for(int n=0,m=1;n<=(k==2?8:6);++n,m*=k)\
    \ {\n        std::vector<V> words(m,V(n));\n        for(int v=0;v<m;++v){int t=v;for(int\
    \ j=0;j<n;++j){words[v][j]=t%k;t/=k;}}\n        for(auto& p:words) {\n       \
    \     auto d=bfs(p);\n            for(auto& q:words) {\n                auto it=d.find(q);bool\
    \ ok=it!=d.end();++pairs;\n                assert(left_neighbor_copy_reachable(p,q)==ok);\n\
    \                auto count=left_neighbor_copy_count(p,q);auto h=left_neighbor_copy_plan(p,q);\n\
    \                assert(bool(count)==ok && bool(h)==ok);if(!ok)continue;\n   \
    \             ++witnesses;assert(*count==std::uint64_t(it->second) && h->count==*count);replay(p,q,*h);\n\
    \            }\n        }\n    }\n    {\n        V p{0,1,0,0},q{0,0,0,1};\n  \
    \      auto h=left_neighbor_copy_plan(p,q);assert(h && h->count==4);replay(p,q,*h);\n\
    \        assert(!left_neighbor_copy_count(q,p) && !left_neighbor_copy_plan(V{},p));\n\
    \        auto eq=[](char x,char y){return (x|32)==(y|32);};\n        assert(left_neighbor_copy_count(std::string(\"\
    aBaA\"),std::string(\"AaaB\"),eq)==4);\n    }\n    {\n        std::mt19937 rng(2113);\n\
    \        for(int trial=0;trial<1500;++trial) {\n            const S n=1+rng()%80;V\
    \ a(n),b;\n            for(auto& x:a)x=int(rng()%5);\n            b=a;\n     \
    \       if(trial%3) {\n                for(S k=0;k<10*n && n>1;++k) {S i=1+rng()%(n-1);b[i]=b[i-1];}\n\
    \            } else {\n                for(auto& x:b)x=int(rng()%5);\n       \
    \     }\n            auto w=left_neighbor_copy_plan(a,b);int exact=origin_dp(a,b);\n\
    \            assert(bool(w)==(exact<1000000));\n            if(w){assert(w->count==std::uint64_t(exact));replay(a,b,*w);}\n\
    \        }\n    }\n    {\n        // N=200k distinct input with quadratic optimal\
    \ expansion. Check range\n        // writes backwards by assigning only still-unpainted\
    \ positions (DSU).\n        constexpr S n=200000,h=n/2;\n        V p(n),q(n),actual(n);std::iota(p.begin(),p.end(),0);\n\
    \        for(S i=h;i<n;++i)q[i]=int(i-h+1);\n        auto w=left_neighbor_copy_plan(p,q);\n\
    \        assert(w && w->count==std::uint64_t(h)*h-1 && w->sweeps.size()==h+1);\n\
    \        std::vector<S> next(n+1);std::iota(next.begin(),next.end(),0);actual=p;\n\
    \        auto find=[&](S i){\n            while(next[i]!=i){next[i]=next[next[i]];i=next[i];}\n\
    \            return i;\n        };\n        S prev=n;for(auto s:w->sweeps) {assert(s.source<prev);prev=s.source;}\n\
    \        for(auto it=w->sweeps.rbegin();it!=w->sweeps.rend();++it) {\n       \
    \     for(S i=find(it->source+1);i<=it->last;i=find(i)) {\n                actual[i]=p[it->source];next[i]=find(i+1);\n\
    \            }\n        }\n        assert(actual==q);\n    }\n    std::cout<<pairs<<\"\
    \ directed BFS pairs, \"<<witnesses<<\" shortest schedules replayed, \"\n    \
    \         <<\"1500 origin-DP controls; 200k compressed 9999999999 writes verified\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/LeftNeighborCopyPlan.hpp
  isVerificationFile: false
  path: tests/daily_left_neighbor_copy_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_left_neighbor_copy_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_left_neighbor_copy_plan.cpp
- /library/tests/daily_left_neighbor_copy_plan.cpp.html
title: tests/daily_left_neighbor_copy_plan.cpp
---
