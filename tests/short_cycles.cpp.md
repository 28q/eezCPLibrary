---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/ShortCycles.hpp
    title: "\u4E09\u89D2\u5F62\u30FB\u56DB\u89D2\u5F62\u306E\u8FBA\u91CD\u307F\u7A4D\
      \u548C\u3068\u8FBA\u3054\u3068\u306E\u5BC4\u4E0E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/ShortCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/ShortCycles.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Vertex-simple undirected cycles; different parallel input edges are\n\
    // different choices. F is a commutative semiring with F(0), + and *.\ntemplate<class\
    \ F>\nclass ShortCycles {\npublic:\n    struct Profile {\n        F total;\n \
    \       // Partial derivatives, not contributions multiplied by own weight.\n\
    \        std::vector<F> vertex, edge;\n    };\nprivate:\n    struct Arc { int\
    \ to, id; };\n    int n_, unique_ = 0;\n    std::vector<int> group_, rank_;\n\
    \    std::vector<std::vector<Arc>> adj_;\n\n    template<bool four>\n    Profile\
    \ evaluate(const std::vector<F>& x, const std::vector<F>& w) const {\n       \
    \ if (x.size() != adj_.size() || w.size() != group_.size())\n            throw\
    \ std::invalid_argument(\"cycle weight count\");\n        std::vector<F> y(unique_,F(0)),\
    \ g(unique_,F(0)), h(n_,F(0));\n        for (std::size_t i = 0; i < group_.size();\
    \ ++i) {\n            int j = group_[i];\n            if (j >= 0) y[j] = y[j]\
    \ + w[i];\n        }\n        std::vector<int> mark(n_,INT_MIN);\n        std::vector<int>\
    \ direct(four ? 0 : n_);\n        std::vector<F> sums(four ? n_ : 0,F(0));\n \
    \       F total(0);\n        for (int a = 0; a < n_; ++a) {\n            // a\
    \ is the unique maximum in degree order.\n            int lower = 0;\n       \
    \     for (auto [b,i] : adj_[a]) {\n                if (rank_[b] >= rank_[a])\
    \ break;\n                ++lower;\n                if constexpr (!four) { mark[b]\
    \ = a; direct[b] = i; }\n            }\n            if (lower < 2) continue;\n\
    \            for (int pass = 0; pass < (four ? 2 : 1); ++pass) {\n           \
    \     int stamp = pass ? -a-1 : a;\n                for (int t = 0; t < lower;\
    \ ++t) {\n                    auto [b,i] = adj_[a][pass ? lower-1-t : t];\n  \
    \                  F via = x[b]*y[i];\n                    F leave(0);\n     \
    \               for (auto [c,j] : adj_[b]) {\n                        if (rank_[c]\
    \ >= (four ? rank_[a] : rank_[b])) break;\n                        if constexpr\
    \ (four) {\n                            // Sums of earlier a-d-c wedges excluding\
    \ both\n                            // endpoints. Reverse order supplies the other\
    \ side.\n                            F path = via*y[j];\n                    \
    \        if (mark[c] != stamp) {\n                                mark[c] = stamp;\n\
    \                                sums[c] = path;\n                           \
    \     continue;\n                            }\n                            F\
    \ rest = x[a]*x[c]*sums[c];\n                            leave = leave + rest*y[j];\n\
    \                            g[j] = g[j] + rest*via;\n                       \
    \     if (!pass) {\n                                F both = path*sums[c];\n \
    \                               h[a] = h[a] + x[c]*both;\n                   \
    \             h[c] = h[c] + x[a]*both;\n                            }\n      \
    \                      sums[c] = sums[c] + path;\n                        } else\
    \ {\n                            if (mark[c] != a) continue;\n               \
    \             int k = direct[c];\n                            F ends = x[a]*x[c];\n\
    \                            F rest = ends*y[k];\n                           \
    \ F path = via*y[j];\n                            F both = path*y[k];\n      \
    \                      h[a] = h[a] + x[c]*both;\n                            h[c]\
    \ = h[c] + x[a]*both;\n                            leave = leave + rest*y[j];\n\
    \                            g[j] = g[j] + rest*via;\n                       \
    \     g[k] = g[k] + ends*path;\n                        }\n                  \
    \  }\n                    if (!pass) total = total + via*leave;\n            \
    \        h[b] = h[b] + y[i]*leave;\n                    g[i] = g[i] + x[b]*leave;\n\
    \                }\n            }\n        }\n        std::vector<F> answer;\n\
    \        answer.reserve(group_.size());\n        for (int j : group_) answer.push_back(j\
    \ < 0 ? F(0) : g[j]);\n        return {std::move(total),std::move(h),std::move(answer)};\n\
    \    }\npublic:\n    ShortCycles(int n, const std::vector<std::pair<int,int>>&\
    \ edges) : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    edge count\");\n        adj_.resize(n);\n        group_.assign(edges.size(),-1);\n\
    \        struct Edge { int u,v,id; };\n        std::vector<Edge> sorted;\n   \
    \     sorted.reserve(edges.size());\n        for (int i = 0; i < int(edges.size());\
    \ ++i) {\n            auto [u,v] = edges[i];\n            if (u < 0 || u >= n\
    \ || v < 0 || v >= n)\n                throw std::out_of_range(\"cycle endpoint\"\
    );\n            if (u > v) std::swap(u,v);\n            if (u != v) sorted.push_back({u,v,i});\n\
    \        }\n        std::sort(sorted.begin(),sorted.end(),[](const Edge& a, const\
    \ Edge& b) {\n            return a.u != b.u ? a.u < b.u : a.v < b.v;\n       \
    \ });\n        int prev = -1, end = -1;\n        for (auto [u,v,i] : sorted) {\n\
    \            if (u != prev || v != end) {\n                adj_[u].push_back({v,unique_});\n\
    \                adj_[v].push_back({u,unique_});\n                prev = u; end\
    \ = v; ++unique_;\n            }\n            group_[i] = unique_-1;\n       \
    \ }\n        std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int u, int v) {\n           \
    \ auto a = adj_[u].size(), b = adj_[v].size();\n            return a != b ? a\
    \ < b : u < v;\n        });\n        rank_.resize(n);\n        for (int i = 0;\
    \ i < n; ++i) rank_[order[i]] = i;\n        for (auto& row : adj_) std::sort(row.begin(),row.end(),[&](Arc\
    \ a, Arc b) {\n            return rank_[a.to] < rank_[b.to];\n        });\n  \
    \  }\n    Profile triangles(const std::vector<F>& vertex, const std::vector<F>&\
    \ edge) const {\n        return evaluate<false>(vertex,edge);\n    }\n    Profile\
    \ quadrangles(const std::vector<F>& vertex, const std::vector<F>& edge) const\
    \ {\n        return evaluate<true>(vertex,edge);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/short_cycles.cpp\"\n#include <cassert>\n#include <random>\nusing\
    \ E=std::pair<int,int>;\ntemplate<int P>struct F{\n int v; F(int x=0):v(x%P){}\n\
    \ F operator+(F x)const{return F(v+x.v);}\n F operator*(F x)const{return F(int(1LL*v*x.v%P));}\n\
    \ bool operator==(const F&)const=default;\n};\ntemplate<class T> using Solver=eez::fast::ShortCycles<T>;\n\
    template<class T> using Prof=typename Solver<T>::Profile;\ntemplate<class T>\n\
    Prof<T> direct(int n,const std::vector<E>&e,const std::vector<T>&v,const std::vector<T>&w,int\
    \ len){\n std::vector<std::vector<int>> adj(n);\n std::vector<T> edge(n*n),slope(n*n);\n\
    \ std::vector<unsigned char> seen(n*n);\n for(size_t j=0;j<e.size();++j){auto[a,b]=e[j];if(a==b)continue;if(!seen[a*n+b]){\n\
    \   adj[a].push_back(b);adj[b].push_back(a);seen[a*n+b]=seen[b*n+a]=1;\n  }\n\
    \  edge[a*n+b]=edge[a*n+b]+w[j];edge[b*n+a]=edge[a*n+b];\n }\n Prof<T> out{T(0),std::vector<T>(n),std::vector<T>(e.size())};\n\
    \ int order[4]{};\n for(int a=0;a<n;++a){\n  order[0]=a;\n  auto dfs=[&](auto&&\
    \ self,int k)->void{\n   int prev=order[k-1];\n   if(k==len){\n    if(prev<=order[1]||!seen[prev*n+a])return;\n\
    \    T f[8]{},pre[9]{},suf[9]{};\n    for(int i=0;i<len;++i){f[i]=v[order[i]];f[len+i]=edge[order[i]*n+order[(i+1)%len]];}\n\
    \    pre[0]=suf[2*len]=T(1);\n    for(int i=0;i<2*len;++i)pre[i+1]=pre[i]*f[i];\n\
    \    for(int i=2*len;i--;)suf[i]=f[i]*suf[i+1];\n    out.total=out.total+pre[2*len];\n\
    \    for(int i=0;i<len;++i){\n     out.vertex[order[i]]=out.vertex[order[i]]+pre[i]*suf[i+1];\n\
    \     int u=order[i],v0=order[(i+1)%len];if(u>v0)std::swap(u,v0);\n     slope[u*n+v0]=slope[u*n+v0]+pre[len+i]*suf[len+i+1];\n\
    \    }\n    return;\n   }\n   if(k>=4)return;\n   for(int b:adj[prev])if(b>a&&(k!=3||b!=order[1])){order[k]=b;self(self,k+1);}\n\
    \  };\n  dfs(dfs,1);\n }\n for(size_t j=0;j<e.size();++j){auto [a,b]=e[j];if(a>b)std::swap(a,b);if(a!=b)out.edge[j]=slope[a*n+b];}\n\
    \ return out;\n}\n\ntemplate<int P> void test(int iterations){\n using T=F<P>;std::mt19937\
    \ rng(5787+P);\n for(int t=0;t<iterations;++t){\n  int n=rng()%11,m=n?rng()%39:0;\n\
    \  std::vector<E> e(m);\n  std::vector<T> a(n),b(m);\n  for(auto& [u,v]:e){u=rng()%n;v=rng()%n;}\n\
    \  for(auto& x:a)x=T(rng()%7);\n  for(auto& x:b)x=T(rng()%7);\n  Solver<T> s(n,e);\n\
    \  auto x=s.triangles(a,b),y=s.quadrangles(a,b);\n  const auto u=direct(n,e,a,b,3),v=direct(n,e,a,b,4);\n\
    \  assert(x.total==u.total&&x.vertex==u.vertex&&x.edge==u.edge);\n  assert(y.total==v.total&&y.vertex==v.vertex&&y.edge==v.edge);\n\
    \ }\n}\nint main(){\n test<2>(850);test<8>(850);test<998244353>(850);\n int bad=0;\n\
    \ try{(void)Solver<F<2>>(-1,{});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)Solver<F<2>>(1,{{0,1}});}catch(const std::out_of_range&){++bad;}\n\
    \ try{(void)Solver<F<2>>(1,{}).quadrangles({},{});}catch(const std::invalid_argument&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  code: "#include \"../fast/graph/ShortCycles.hpp\"\n#include <cassert>\n#include\
    \ <random>\nusing E=std::pair<int,int>;\ntemplate<int P>struct F{\n int v; F(int\
    \ x=0):v(x%P){}\n F operator+(F x)const{return F(v+x.v);}\n F operator*(F x)const{return\
    \ F(int(1LL*v*x.v%P));}\n bool operator==(const F&)const=default;\n};\ntemplate<class\
    \ T> using Solver=eez::fast::ShortCycles<T>;\ntemplate<class T> using Prof=typename\
    \ Solver<T>::Profile;\ntemplate<class T>\nProf<T> direct(int n,const std::vector<E>&e,const\
    \ std::vector<T>&v,const std::vector<T>&w,int len){\n std::vector<std::vector<int>>\
    \ adj(n);\n std::vector<T> edge(n*n),slope(n*n);\n std::vector<unsigned char>\
    \ seen(n*n);\n for(size_t j=0;j<e.size();++j){auto[a,b]=e[j];if(a==b)continue;if(!seen[a*n+b]){\n\
    \   adj[a].push_back(b);adj[b].push_back(a);seen[a*n+b]=seen[b*n+a]=1;\n  }\n\
    \  edge[a*n+b]=edge[a*n+b]+w[j];edge[b*n+a]=edge[a*n+b];\n }\n Prof<T> out{T(0),std::vector<T>(n),std::vector<T>(e.size())};\n\
    \ int order[4]{};\n for(int a=0;a<n;++a){\n  order[0]=a;\n  auto dfs=[&](auto&&\
    \ self,int k)->void{\n   int prev=order[k-1];\n   if(k==len){\n    if(prev<=order[1]||!seen[prev*n+a])return;\n\
    \    T f[8]{},pre[9]{},suf[9]{};\n    for(int i=0;i<len;++i){f[i]=v[order[i]];f[len+i]=edge[order[i]*n+order[(i+1)%len]];}\n\
    \    pre[0]=suf[2*len]=T(1);\n    for(int i=0;i<2*len;++i)pre[i+1]=pre[i]*f[i];\n\
    \    for(int i=2*len;i--;)suf[i]=f[i]*suf[i+1];\n    out.total=out.total+pre[2*len];\n\
    \    for(int i=0;i<len;++i){\n     out.vertex[order[i]]=out.vertex[order[i]]+pre[i]*suf[i+1];\n\
    \     int u=order[i],v0=order[(i+1)%len];if(u>v0)std::swap(u,v0);\n     slope[u*n+v0]=slope[u*n+v0]+pre[len+i]*suf[len+i+1];\n\
    \    }\n    return;\n   }\n   if(k>=4)return;\n   for(int b:adj[prev])if(b>a&&(k!=3||b!=order[1])){order[k]=b;self(self,k+1);}\n\
    \  };\n  dfs(dfs,1);\n }\n for(size_t j=0;j<e.size();++j){auto [a,b]=e[j];if(a>b)std::swap(a,b);if(a!=b)out.edge[j]=slope[a*n+b];}\n\
    \ return out;\n}\n\ntemplate<int P> void test(int iterations){\n using T=F<P>;std::mt19937\
    \ rng(5787+P);\n for(int t=0;t<iterations;++t){\n  int n=rng()%11,m=n?rng()%39:0;\n\
    \  std::vector<E> e(m);\n  std::vector<T> a(n),b(m);\n  for(auto& [u,v]:e){u=rng()%n;v=rng()%n;}\n\
    \  for(auto& x:a)x=T(rng()%7);\n  for(auto& x:b)x=T(rng()%7);\n  Solver<T> s(n,e);\n\
    \  auto x=s.triangles(a,b),y=s.quadrangles(a,b);\n  const auto u=direct(n,e,a,b,3),v=direct(n,e,a,b,4);\n\
    \  assert(x.total==u.total&&x.vertex==u.vertex&&x.edge==u.edge);\n  assert(y.total==v.total&&y.vertex==v.vertex&&y.edge==v.edge);\n\
    \ }\n}\nint main(){\n test<2>(850);test<8>(850);test<998244353>(850);\n int bad=0;\n\
    \ try{(void)Solver<F<2>>(-1,{});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)Solver<F<2>>(1,{{0,1}});}catch(const std::out_of_range&){++bad;}\n\
    \ try{(void)Solver<F<2>>(1,{}).quadrangles({},{});}catch(const std::invalid_argument&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  dependsOn:
  - fast/graph/ShortCycles.hpp
  isVerificationFile: false
  path: tests/short_cycles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/short_cycles.cpp
layout: document
redirect_from:
- /library/tests/short_cycles.cpp
- /library/tests/short_cycles.cpp.html
title: tests/short_cycles.cpp
---
