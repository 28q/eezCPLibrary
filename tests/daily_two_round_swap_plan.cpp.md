---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/TwoRoundSwapPlan.hpp
    title: "2 \u6BB5\u306E\u72EC\u7ACB\u306A\u30DA\u30A2\u4EA4\u63DB\u3067\u5217\u3092\
      \u5909\u63DB\u3059\u308B\u6700\u77ED\u624B\u9806"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/TwoRoundSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TwoRoundSwapPlan {\n   \
    \ std::array<std::vector<std::pair<int,int>>,2> rounds;\n    std::size_t count()\
    \ const { return rounds[0].size()+rounds[1].size(); }\n};\n\n// Apply a subset\
    \ of first, then a subset of second; each pass is a matching.\n// Return the fewest\
    \ selected unit-cost swaps. Values need equality only.\ntemplate<class Seq>\n\
    std::optional<TwoRoundSwapPlan> two_round_swap_plan(const Seq& p, const Seq& q,\n\
    \    std::span<const std::pair<int,int>> first,std::span<const std::pair<int,int>>\
    \ second) {\n    using S = std::size_t;\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    if (p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many swap positions\");\n    const int n=static_cast<int>(p.size());\n\
    \    constexpr S none=std::numeric_limits<S>::max();\n    struct Group { int round,\
    \ a,b; };\n    std::vector<Group> g;\n    std::array<std::vector<S>,2> at{std::vector<S>(n,none),std::vector<S>(n,none)};\n\
    \    for (int t=0; t<2; ++t) {\n        auto group=[&](int a,int b) { at[t][a]=at[t][b]=g.size();\
    \ g.push_back({t,a,b}); };\n        for (auto [a,b] : t?second:first) {\n    \
    \        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"swap endpoint\"\
    );\n            if (at[t][a]!=none || at[t][b]!=none) throw std::invalid_argument(\"\
    not a matching\");\n            group(a,b);\n        }\n        for (int i=0;i<n;++i)\
    \ if (at[t][i]==none) group(i,i);\n    }\n    // Each position is an edge between\
    \ its two groups. Non-singleton groups\n    // have degree 2, singleton groups\
    \ degree 1. Parallel edges form 2-cycles.\n    auto partner=[&](int t,int i){const\
    \ auto& v=g[at[t][i]]; return i==v.a?v.b:v.a;};\n    auto compatible=[&](int pos,int\
    \ t,int left,int right){\n        if (t) std::swap(left,right);\n        return\
    \ p[left?partner(0,pos):pos] == q[right?partner(1,pos):pos];\n    };\n    std::vector<bool>\
    \ done(g.size());\n    std::vector<S> nodes;\n    std::vector<int> edges;\n  \
    \  std::vector<std::array<unsigned char,2>> trace;\n    std::vector<unsigned char>\
    \ chosen;\n    const S inf=static_cast<S>(n)+1;\n    TwoRoundSwapPlan result;\n\
    \    auto component=[&](S start) {\n        nodes.clear(); edges.clear();\n  \
    \      S v=start; int prev=-1; bool cycle=false;\n        while (true) {\n   \
    \         nodes.push_back(v); done[v]=true;\n            const auto [t,a,b]=g[v];\n\
    \            const int i = a!=prev?a:(b!=prev?b:-1);\n            if (i<0) break;\n\
    \            edges.push_back(i); v=at[1-t][i]; prev=i;\n            if (v==start)\
    \ {cycle=true;break;}\n        }\n        const S m=nodes.size(); trace.resize(m);\
    \ chosen.resize(m);\n        S best=inf;\n        for (int seed=0; seed<=int(g[start].a!=g[start].b);\
    \ ++seed) {\n            std::array<S,2> dp{inf,inf}; dp[seed]=static_cast<S>(seed);\n\
    \            for (S j=1;j<m;++j) {\n                std::array<S,2> next{inf,inf};\n\
    \                const auto& now=g[nodes[j]];\n                for (int x=0;x<2;++x)\
    \ if (dp[x]<inf)\n                    for (int y=0;y<=int(now.a!=now.b);++y)\n\
    \                        if (dp[x]+y<next[y] && compatible(edges[j-1],g[nodes[j-1]].round,x,y))\
    \ {\n                            next[y]=dp[x]+y;trace[j][y]=static_cast<unsigned\
    \ char>(x);\n                        }\n                dp=next;\n           \
    \ }\n            for (int last=0;last<2;++last) if (dp[last]<best &&\n       \
    \          (!cycle || compatible(edges.back(),g[nodes.back()].round,last,seed)))\
    \ {\n                best=dp[last];chosen.back()=static_cast<unsigned char>(last);\n\
    \                for (S j=m-1;j>0;--j) chosen[j-1]=trace[j][chosen[j]];\n    \
    \        }\n        }\n        if (best==inf) return false;\n        for (S j=0;j<m;++j)\
    \ if (chosen[j]) {\n            const auto [t,a,b]=g[nodes[j]]; result.rounds[t].emplace_back(a,b);\n\
    \        }\n        return true;\n    };\n    for (S v=0;v<g.size();++v) if (g[v].a==g[v].b\
    \ && !done[v] && !component(v))\n        return std::nullopt;\n    for (S v=0;v<g.size();++v)\
    \ if (!done[v] && !component(v)) return std::nullopt;\n    return result;\n}\n\
    \n} // namespace eez::daily\n#line 3 \"tests/daily_two_round_swap_plan.cpp\"\n\
    #include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n#include <string>\nusing eez::daily::two_round_swap_plan;\n\
    using A=std::vector<int>;using E=std::pair<int,int>;using M=std::vector<E>;\n\
    static std::size_t checks=0;\nstatic std::vector<M> matchings(int n) {\n    std::vector<M>\
    \ out; M edges;\n    auto rec=[&](auto&& self,int covered)->void{\n        int\
    \ i=0;while(i<n && ((covered>>i)&1))++i;\n        if(i==n){out.push_back(edges);return;}\n\
    \        covered|=1<<i;self(self,covered);\n        for(int j=i+1;j<n;++j) if(!((covered>>j)&1))\
    \ {\n            edges.emplace_back(i,j);self(self,covered|(1<<j));edges.pop_back();\n\
    \        }\n    };rec(rec,0);return out;\n}\nstatic std::map<A,int> oracle(const\
    \ A& p,const M& a,const M& b) {\n    std::map<A,int> d;\n    for(unsigned x=0;x<(1u<<a.size());++x)\
    \ {\n        A m=p; for(std::size_t i=0;i<a.size();++i) if(x>>i&1)std::swap(m[a[i].first],m[a[i].second]);\n\
    \        for(unsigned y=0;y<(1u<<b.size());++y) {\n            A q=m; for(std::size_t\
    \ i=0;i<b.size();++i) if(y>>i&1)std::swap(q[b[i].first],q[b[i].second]);\n   \
    \         int w=std::popcount(x)+std::popcount(y);auto [it,_]=d.emplace(q,w);it->second=std::min(it->second,w);\n\
    \        }\n    }\n    return d;\n}\nstatic void check(A p,const A& q,const M&\
    \ a,const M& b,int d){\n    ++checks;auto r=two_round_swap_plan(p,q,a,b);assert(bool(r)==(d>=0));if(!r)return;\n\
    \    assert(r->count()==static_cast<std::size_t>(d));\n    for(int j=0;j<2;++j){\n\
    \        const M& allowed=j?b:a;std::set<int> seen;\n        for(auto [u,v]:r->rounds[j]){\n\
    \            assert(u!=v && seen.insert(u).second && seen.insert(v).second);\n\
    \            assert(std::find(allowed.begin(),allowed.end(),E{u,v})!=allowed.end());\n\
    \            std::swap(p.at(u),p.at(v));\n        }\n    }\n    assert(p==q);\n\
    }\nint main(){\n    for(int n=0;n<=4;++n){auto all=matchings(n);std::vector<A>\
    \ words;\n        for(int x=0;x<(1<<n);++x){A p(n);for(int i=0;i<n;++i)p[i]=(x>>i)&1;words.push_back(p);}\n\
    \        for(const auto& a:all)for(const auto& b:all) for(const auto& p:words){\n\
    \            auto d=oracle(p,a,b);for(const auto& q:words)check(p,q,a,b,d.contains(q)?d.at(q):-1);\n\
    \        }\n    }\n    std::mt19937 rng(344233);\n    for(int t=0;t<3000;++t){\n\
    \        int n=4+rng()%9; A p(n),q(n);for(auto& x:p)x=int(rng()%4)-2;\n      \
    \  auto gen=[&]{M e;A v(n);std::iota(v.begin(),v.end(),0);std::shuffle(v.begin(),v.end(),rng);\n\
    \            for(int i=0;i<n;){if(i+1<n && rng()%3){e.emplace_back(v[i],v[i+1]);i+=2;}\n\
    \                else{if(rng()%2)e.emplace_back(v[i],v[i]);++i;}}return e;};\n\
    \        M a=gen(),b=gen();\n        // Self-exchanges have no benefit; remove\
    \ them only in the independent brute oracle.\n        auto clean=[](M e){std::erase_if(e,[](E\
    \ x){return x.first==x.second;});return e;};\n        auto d=oracle(p,clean(a),clean(b));for(const\
    \ auto& [target,cost]:d)check(p,target,a,b,cost);\n        q=p;std::shuffle(q.begin(),q.end(),rng);check(p,q,a,b,d.contains(q)?d.at(q):-1);\n\
    \    }\n    std::string s=\"abc\",t=\"bca\";M first{{0,1}},second{{1,2}};\n  \
    \  assert(two_round_swap_plan(s,t,first,second)->count()==2 && !two_round_swap_plan(s,t,second,first));\n\
    \    assert(!two_round_swap_plan(A{0},A{},first,second));\n    bool bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},M{{0,0},{0,1}},{});}\n\
    \    catch(const std::invalid_argument&){bad=true;}assert(bad);\n    bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},{},M{{-1,1}});}\n\
    \    catch(const std::out_of_range&){bad=true;}assert(bad);\n    constexpr int\
    \ n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;\n    M a,b;for(int i=0;i<n;i+=2){a.emplace_back(i,i+1);b.emplace_back(i+1,(i+2)%n);}\n\
    \    for(const auto& pass:{a,b})for(auto [i,j]:pass)std::swap(q[i],q[j]);\n  \
    \  check(p,q,a,b,n);\n    std::cout<<checks<<\" direct subset comparisons including\
    \ 200k alternating-cycle control\\n\";\n}\n"
  code: "#include \"../daily/algorithm/TwoRoundSwapPlan.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n#include <string>\nusing eez::daily::two_round_swap_plan;\n\
    using A=std::vector<int>;using E=std::pair<int,int>;using M=std::vector<E>;\n\
    static std::size_t checks=0;\nstatic std::vector<M> matchings(int n) {\n    std::vector<M>\
    \ out; M edges;\n    auto rec=[&](auto&& self,int covered)->void{\n        int\
    \ i=0;while(i<n && ((covered>>i)&1))++i;\n        if(i==n){out.push_back(edges);return;}\n\
    \        covered|=1<<i;self(self,covered);\n        for(int j=i+1;j<n;++j) if(!((covered>>j)&1))\
    \ {\n            edges.emplace_back(i,j);self(self,covered|(1<<j));edges.pop_back();\n\
    \        }\n    };rec(rec,0);return out;\n}\nstatic std::map<A,int> oracle(const\
    \ A& p,const M& a,const M& b) {\n    std::map<A,int> d;\n    for(unsigned x=0;x<(1u<<a.size());++x)\
    \ {\n        A m=p; for(std::size_t i=0;i<a.size();++i) if(x>>i&1)std::swap(m[a[i].first],m[a[i].second]);\n\
    \        for(unsigned y=0;y<(1u<<b.size());++y) {\n            A q=m; for(std::size_t\
    \ i=0;i<b.size();++i) if(y>>i&1)std::swap(q[b[i].first],q[b[i].second]);\n   \
    \         int w=std::popcount(x)+std::popcount(y);auto [it,_]=d.emplace(q,w);it->second=std::min(it->second,w);\n\
    \        }\n    }\n    return d;\n}\nstatic void check(A p,const A& q,const M&\
    \ a,const M& b,int d){\n    ++checks;auto r=two_round_swap_plan(p,q,a,b);assert(bool(r)==(d>=0));if(!r)return;\n\
    \    assert(r->count()==static_cast<std::size_t>(d));\n    for(int j=0;j<2;++j){\n\
    \        const M& allowed=j?b:a;std::set<int> seen;\n        for(auto [u,v]:r->rounds[j]){\n\
    \            assert(u!=v && seen.insert(u).second && seen.insert(v).second);\n\
    \            assert(std::find(allowed.begin(),allowed.end(),E{u,v})!=allowed.end());\n\
    \            std::swap(p.at(u),p.at(v));\n        }\n    }\n    assert(p==q);\n\
    }\nint main(){\n    for(int n=0;n<=4;++n){auto all=matchings(n);std::vector<A>\
    \ words;\n        for(int x=0;x<(1<<n);++x){A p(n);for(int i=0;i<n;++i)p[i]=(x>>i)&1;words.push_back(p);}\n\
    \        for(const auto& a:all)for(const auto& b:all) for(const auto& p:words){\n\
    \            auto d=oracle(p,a,b);for(const auto& q:words)check(p,q,a,b,d.contains(q)?d.at(q):-1);\n\
    \        }\n    }\n    std::mt19937 rng(344233);\n    for(int t=0;t<3000;++t){\n\
    \        int n=4+rng()%9; A p(n),q(n);for(auto& x:p)x=int(rng()%4)-2;\n      \
    \  auto gen=[&]{M e;A v(n);std::iota(v.begin(),v.end(),0);std::shuffle(v.begin(),v.end(),rng);\n\
    \            for(int i=0;i<n;){if(i+1<n && rng()%3){e.emplace_back(v[i],v[i+1]);i+=2;}\n\
    \                else{if(rng()%2)e.emplace_back(v[i],v[i]);++i;}}return e;};\n\
    \        M a=gen(),b=gen();\n        // Self-exchanges have no benefit; remove\
    \ them only in the independent brute oracle.\n        auto clean=[](M e){std::erase_if(e,[](E\
    \ x){return x.first==x.second;});return e;};\n        auto d=oracle(p,clean(a),clean(b));for(const\
    \ auto& [target,cost]:d)check(p,target,a,b,cost);\n        q=p;std::shuffle(q.begin(),q.end(),rng);check(p,q,a,b,d.contains(q)?d.at(q):-1);\n\
    \    }\n    std::string s=\"abc\",t=\"bca\";M first{{0,1}},second{{1,2}};\n  \
    \  assert(two_round_swap_plan(s,t,first,second)->count()==2 && !two_round_swap_plan(s,t,second,first));\n\
    \    assert(!two_round_swap_plan(A{0},A{},first,second));\n    bool bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},M{{0,0},{0,1}},{});}\n\
    \    catch(const std::invalid_argument&){bad=true;}assert(bad);\n    bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},{},M{{-1,1}});}\n\
    \    catch(const std::out_of_range&){bad=true;}assert(bad);\n    constexpr int\
    \ n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;\n    M a,b;for(int i=0;i<n;i+=2){a.emplace_back(i,i+1);b.emplace_back(i+1,(i+2)%n);}\n\
    \    for(const auto& pass:{a,b})for(auto [i,j]:pass)std::swap(q[i],q[j]);\n  \
    \  check(p,q,a,b,n);\n    std::cout<<checks<<\" direct subset comparisons including\
    \ 200k alternating-cycle control\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TwoRoundSwapPlan.hpp
  isVerificationFile: false
  path: tests/daily_two_round_swap_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_two_round_swap_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_two_round_swap_plan.cpp
- /library/tests/daily_two_round_swap_plan.cpp.html
title: tests/daily_two_round_swap_plan.cpp
---
