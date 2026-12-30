---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/tree_matching_profile.cpp
    title: tests/tree_matching_profile.cpp
  - icon: ':warning:'
    path: verify/custom/tree_matching_profile.cpp
    title: verify/custom/tree_matching_profile.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeMatchingProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMatchingProfile.hpp
  bundledCode: "#line 2 \"daily/tree/TreeMatchingProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeMatchingProfile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreeMatchingEdge {int u,v;std::int64_t\
    \ weight;};\nenum class TreeMatchingObjective { maximum, minimum };\n\nnamespace\
    \ tree_matching_profile_detail {\nusing W=__int128_t;\nusing S=std::size_t;\n\
    using Poly=std::vector<W>;\nstruct Rake { Poly free,blocked; };\nusing Chain=std::array<Poly,4>;\n\
    \ninline Poly convolve(const Poly& a,const Poly& b){\n    Poly r;\n    r.reserve(a.size()+b.size()-1);\n\
    \    r.push_back(a[0]+b[0]);\n    S i=1,j=1;\n    while(i<a.size()||j<b.size()){\n\
    \        if(j==b.size()||(i<a.size()&&a[i]-a[i-1]>=b[j]-b[j-1])){\n          \
    \  r.push_back(r.back()+a[i]-a[i-1]);++i;\n        }else{r.push_back(r.back()+b[j]-b[j-1]);++j;}\n\
    \    }\n    return r;\n}\ninline Poly best(Poly a,const Poly& b){\n    for(S j=0;j<std::min(a.size(),b.size());++j)a[j]=std::max(a[j],b[j]);\n\
    \    if(a.size()<b.size())a.insert(a.end(),b.begin()+a.size(),b.end());\n    return\
    \ a;\n}\ninline Poly add_edge(Poly free,const Poly& blocked,W w){\n    for(S j=0;j<blocked.size();++j){\n\
    \        const W x=blocked[j]+w;\n        if(j+1==free.size())free.push_back(x);\n\
    \        else free[j+1]=std::max(free[j+1],x);\n    }\n    return free;\n}\ninline\
    \ Rake rake(const Rake& a,const Rake& b){\n    return {best(convolve(a.free,b.blocked),convolve(a.blocked,b.free)),\n\
    \            convolve(a.blocked,b.blocked)};\n}\ninline Chain compress(const Chain&\
    \ a,const Chain& b){\n    Chain c;\n    for(unsigned mask=0;mask<4;++mask){\n\
    \        const unsigned l=mask&1,r=mask&2;\n        c[mask]=best(convolve(a[l|2],b[r]),convolve(a[l],b[r|1]));\n\
    \    }\n    return c;\n}\n\ntemplate<class Make,class Join>\nauto weighted_merge(const\
    \ std::vector<S>& prefix,Make make,Join join){\n    const auto f=[&](auto&& self,S\
    \ l,S r)->decltype(make(l)){\n        if(r-l==1)return make(l);\n        const\
    \ S half=prefix[l]+(prefix[r]-prefix[l]-1)/2;\n        const S pivot=std::upper_bound(prefix.begin()+l,prefix.begin()+r+1,half)-prefix.begin()-1;\n\
    \        auto middle=make(pivot);\n        if(l<pivot)middle=join(self(self,l,pivot),middle);\n\
    \        if(pivot+1<r)middle=join(middle,self(self,pivot+1,r));\n        return\
    \ middle;\n    };\n    return f(f,0,prefix.size()-1);\n}\n\nclass Solver {\n \
    \   std::vector<std::vector<int>> children_;\n    std::vector<int> heavy_;\n \
    \   std::vector<S> size_;\n    std::vector<W> incoming_;\n    std::vector<int>\
    \ roots_;\n\n    Rake solve_chain(int root)const{\n        std::vector<int> vertices;\n\
    \        std::vector<S> prefix{0};\n        for(int v=root;v>=0;v=heavy_[v]){\n\
    \            vertices.push_back(v);\n            prefix.push_back(prefix.back()+size_[v]-(heavy_[v]>=0?size_[heavy_[v]]:0));\n\
    \        }\n        const auto make=[&](S i){\n            const int v=vertices[i],h=heavy_[v];\n\
    \            std::vector<int> branches;\n            std::vector<S> weights{0};\n\
    \            for(int x:children_[v])if(x!=h){\n                branches.push_back(x);weights.push_back(weights.back()+size_[x]);\n\
    \            }\n            Rake at{{0},{0}};\n            if(!branches.empty())at=weighted_merge(weights,[&](S\
    \ j){\n                const int x=branches[j];\n                auto out=solve_chain(x);\n\
    \                auto free=add_edge(out.free,out.blocked,incoming_[x]);\n    \
    \            return Rake{std::move(free),std::move(out.free)};\n            },rake);\n\
    \            if(h<0)return Chain{at.free,at.blocked,at.free,at.blocked};\n   \
    \         auto free=add_edge(at.free,at.blocked,incoming_[h]);\n            return\
    \ Chain{std::move(free),at.blocked,std::move(at.free),std::move(at.blocked)};\n\
    \        };\n        auto ans=weighted_merge(prefix,make,compress);\n        return\
    \ {std::move(ans[0]),std::move(ans[1])};\n    }\npublic:\n    Solver(int n,std::span<const\
    \ TreeMatchingEdge> edges,TreeMatchingObjective mode)\n        :children_(n),heavy_(n,-1),size_(n,1),incoming_(n){\n\
    \        std::vector<std::vector<std::pair<int,S>>> g(n);\n        for(S i=0;i<edges.size();++i){\n\
    \            const auto [u,v,w]=edges[i];\n            if(u<0||v<0||u>=n||v>=n)throw\
    \ std::out_of_range(\"tree matching endpoint\");\n            if(u==v)throw std::invalid_argument(\"\
    tree matching loop\");\n            g[u].emplace_back(v,i);g[v].emplace_back(u,i);\n\
    \        }\n        std::vector<int> parent(n,-1),order;\n        std::vector<S>\
    \ previous(n,edges.size());\n        order.reserve(n);\n        for(int r=0;r<n;++r)if(parent[r]<0){\n\
    \            roots_.push_back(r);parent[r]=r;\n            auto j=order.size();order.push_back(r);\n\
    \            for(;j<order.size();++j){\n                const int u=order[j];\n\
    \                for(auto [v,e]:g[u])if(e!=previous[u]){\n                   \
    \ if(parent[v]>=0)throw std::invalid_argument(\"tree matching graph has cycle\"\
    );\n                    parent[v]=u;previous[v]=e;\n                    const\
    \ W w=edges[e].weight;\n                    incoming_[v]=mode==TreeMatchingObjective::minimum?-w:w;\n\
    \                    children_[u].push_back(v);order.push_back(v);\n         \
    \       }\n            }\n        }\n        for(auto j=order.rbegin();j!=order.rend();++j){\n\
    \            const int u=*j,p=parent[u];\n            if(p==u)continue;\n    \
    \        size_[p]+=size_[u];\n            if(heavy_[p]<0 || size_[heavy_[p]]<size_[u])heavy_[p]=u;\n\
    \        }\n    }\n\n    Poly solve()const{\n        if(roots_.empty())return\
    \ {0};\n        std::vector<S> prefix{0};\n        for(int r:roots_)prefix.push_back(prefix.back()+size_[r]);\n\
    \        return weighted_merge(prefix,[&](S i){return solve_chain(roots_[i]).free;},convolve);\n\
    \    }\n};\n} // namespace tree_matching_profile_detail\n\ninline std::vector<__int128_t>\
    \ tree_matching_profile(int n,std::span<const TreeMatchingEdge> edges,\n     \
    \   TreeMatchingObjective mode=TreeMatchingObjective::maximum){\n    if(n<0)throw\
    \ std::invalid_argument(\"negative tree matching size\");\n    auto result=tree_matching_profile_detail::Solver(n,edges,mode).solve();\n\
    \    if(mode==TreeMatchingObjective::minimum)for(auto& x:result)x=-x;\n    return\
    \ result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMatchingProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeMatchingProfile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreeMatchingEdge {int u,v;std::int64_t\
    \ weight;};\nenum class TreeMatchingObjective { maximum, minimum };\n\nnamespace\
    \ tree_matching_profile_detail {\nusing W=__int128_t;\nusing S=std::size_t;\n\
    using Poly=std::vector<W>;\nstruct Rake { Poly free,blocked; };\nusing Chain=std::array<Poly,4>;\n\
    \ninline Poly convolve(const Poly& a,const Poly& b){\n    Poly r;\n    r.reserve(a.size()+b.size()-1);\n\
    \    r.push_back(a[0]+b[0]);\n    S i=1,j=1;\n    while(i<a.size()||j<b.size()){\n\
    \        if(j==b.size()||(i<a.size()&&a[i]-a[i-1]>=b[j]-b[j-1])){\n          \
    \  r.push_back(r.back()+a[i]-a[i-1]);++i;\n        }else{r.push_back(r.back()+b[j]-b[j-1]);++j;}\n\
    \    }\n    return r;\n}\ninline Poly best(Poly a,const Poly& b){\n    for(S j=0;j<std::min(a.size(),b.size());++j)a[j]=std::max(a[j],b[j]);\n\
    \    if(a.size()<b.size())a.insert(a.end(),b.begin()+a.size(),b.end());\n    return\
    \ a;\n}\ninline Poly add_edge(Poly free,const Poly& blocked,W w){\n    for(S j=0;j<blocked.size();++j){\n\
    \        const W x=blocked[j]+w;\n        if(j+1==free.size())free.push_back(x);\n\
    \        else free[j+1]=std::max(free[j+1],x);\n    }\n    return free;\n}\ninline\
    \ Rake rake(const Rake& a,const Rake& b){\n    return {best(convolve(a.free,b.blocked),convolve(a.blocked,b.free)),\n\
    \            convolve(a.blocked,b.blocked)};\n}\ninline Chain compress(const Chain&\
    \ a,const Chain& b){\n    Chain c;\n    for(unsigned mask=0;mask<4;++mask){\n\
    \        const unsigned l=mask&1,r=mask&2;\n        c[mask]=best(convolve(a[l|2],b[r]),convolve(a[l],b[r|1]));\n\
    \    }\n    return c;\n}\n\ntemplate<class Make,class Join>\nauto weighted_merge(const\
    \ std::vector<S>& prefix,Make make,Join join){\n    const auto f=[&](auto&& self,S\
    \ l,S r)->decltype(make(l)){\n        if(r-l==1)return make(l);\n        const\
    \ S half=prefix[l]+(prefix[r]-prefix[l]-1)/2;\n        const S pivot=std::upper_bound(prefix.begin()+l,prefix.begin()+r+1,half)-prefix.begin()-1;\n\
    \        auto middle=make(pivot);\n        if(l<pivot)middle=join(self(self,l,pivot),middle);\n\
    \        if(pivot+1<r)middle=join(middle,self(self,pivot+1,r));\n        return\
    \ middle;\n    };\n    return f(f,0,prefix.size()-1);\n}\n\nclass Solver {\n \
    \   std::vector<std::vector<int>> children_;\n    std::vector<int> heavy_;\n \
    \   std::vector<S> size_;\n    std::vector<W> incoming_;\n    std::vector<int>\
    \ roots_;\n\n    Rake solve_chain(int root)const{\n        std::vector<int> vertices;\n\
    \        std::vector<S> prefix{0};\n        for(int v=root;v>=0;v=heavy_[v]){\n\
    \            vertices.push_back(v);\n            prefix.push_back(prefix.back()+size_[v]-(heavy_[v]>=0?size_[heavy_[v]]:0));\n\
    \        }\n        const auto make=[&](S i){\n            const int v=vertices[i],h=heavy_[v];\n\
    \            std::vector<int> branches;\n            std::vector<S> weights{0};\n\
    \            for(int x:children_[v])if(x!=h){\n                branches.push_back(x);weights.push_back(weights.back()+size_[x]);\n\
    \            }\n            Rake at{{0},{0}};\n            if(!branches.empty())at=weighted_merge(weights,[&](S\
    \ j){\n                const int x=branches[j];\n                auto out=solve_chain(x);\n\
    \                auto free=add_edge(out.free,out.blocked,incoming_[x]);\n    \
    \            return Rake{std::move(free),std::move(out.free)};\n            },rake);\n\
    \            if(h<0)return Chain{at.free,at.blocked,at.free,at.blocked};\n   \
    \         auto free=add_edge(at.free,at.blocked,incoming_[h]);\n            return\
    \ Chain{std::move(free),at.blocked,std::move(at.free),std::move(at.blocked)};\n\
    \        };\n        auto ans=weighted_merge(prefix,make,compress);\n        return\
    \ {std::move(ans[0]),std::move(ans[1])};\n    }\npublic:\n    Solver(int n,std::span<const\
    \ TreeMatchingEdge> edges,TreeMatchingObjective mode)\n        :children_(n),heavy_(n,-1),size_(n,1),incoming_(n){\n\
    \        std::vector<std::vector<std::pair<int,S>>> g(n);\n        for(S i=0;i<edges.size();++i){\n\
    \            const auto [u,v,w]=edges[i];\n            if(u<0||v<0||u>=n||v>=n)throw\
    \ std::out_of_range(\"tree matching endpoint\");\n            if(u==v)throw std::invalid_argument(\"\
    tree matching loop\");\n            g[u].emplace_back(v,i);g[v].emplace_back(u,i);\n\
    \        }\n        std::vector<int> parent(n,-1),order;\n        std::vector<S>\
    \ previous(n,edges.size());\n        order.reserve(n);\n        for(int r=0;r<n;++r)if(parent[r]<0){\n\
    \            roots_.push_back(r);parent[r]=r;\n            auto j=order.size();order.push_back(r);\n\
    \            for(;j<order.size();++j){\n                const int u=order[j];\n\
    \                for(auto [v,e]:g[u])if(e!=previous[u]){\n                   \
    \ if(parent[v]>=0)throw std::invalid_argument(\"tree matching graph has cycle\"\
    );\n                    parent[v]=u;previous[v]=e;\n                    const\
    \ W w=edges[e].weight;\n                    incoming_[v]=mode==TreeMatchingObjective::minimum?-w:w;\n\
    \                    children_[u].push_back(v);order.push_back(v);\n         \
    \       }\n            }\n        }\n        for(auto j=order.rbegin();j!=order.rend();++j){\n\
    \            const int u=*j,p=parent[u];\n            if(p==u)continue;\n    \
    \        size_[p]+=size_[u];\n            if(heavy_[p]<0 || size_[heavy_[p]]<size_[u])heavy_[p]=u;\n\
    \        }\n    }\n\n    Poly solve()const{\n        if(roots_.empty())return\
    \ {0};\n        std::vector<S> prefix{0};\n        for(int r:roots_)prefix.push_back(prefix.back()+size_[r]);\n\
    \        return weighted_merge(prefix,[&](S i){return solve_chain(roots_[i]).free;},convolve);\n\
    \    }\n};\n} // namespace tree_matching_profile_detail\n\ninline std::vector<__int128_t>\
    \ tree_matching_profile(int n,std::span<const TreeMatchingEdge> edges,\n     \
    \   TreeMatchingObjective mode=TreeMatchingObjective::maximum){\n    if(n<0)throw\
    \ std::invalid_argument(\"negative tree matching size\");\n    auto result=tree_matching_profile_detail::Solver(n,edges,mode).solve();\n\
    \    if(mode==TreeMatchingObjective::minimum)for(auto& x:result)x=-x;\n    return\
    \ result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeMatchingProfile.hpp
  requiredBy:
  - verify/custom/tree_matching_profile.cpp
  - tests/tree_matching_profile.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeMatchingProfile.hpp
layout: document
title: "\u68EE\u306E\u8FBA\u6570\u5225\uFF08\u500B\u6570\u5225\uFF09\u6700\u5C0F\u30FB\
  \u6700\u5927\u91CD\u307F\u30DE\u30C3\u30C1\u30F3\u30B0"
---

辺に重みのある森に対して、端点が重ならないように辺を選ぶとき、可能なすべての本数 $k$ の最小または最大の重み合計を求める。
重みが負でも、指定本数を減らさずに比較します。

## API

- `tree_matching_profile(n,edges,mode=TreeMatchingObjective::maximum)`：
  `TreeMatchingEdge{u,v,weight}` の重みは符号付き64ビット。
  最小化は `TreeMatchingObjective::minimum` を指定します。
  頂点は `[0,n)`。範囲外の端点は `std::out_of_range`、自己ループ・平行辺・閉路は `std::invalid_argument`。
- 戻り値の添字 $k$ は、ちょうど $k$ 本選んだ最適値。最大マッチングの本数を $R$ とすると、結果は $R+1$ 要素です。
  先頭は常に $0$。空の森でも結果は長さ $1$ の列です。選んだ辺番号は返しません。合計に符号付き 128 ビット整数（コンパイラの `__int128_t`）を使います。

重軽分解した鎖を分割し、軽い部分木を頂点でまとめます。
境界頂点が使用禁止かどうかごとに、個数別の値を保持します。
最大化のプロファイルは区間ごとの増分が非増加なので、
結合は増分をマージするだけで行えます。凹性は、k−1 本と k+1 本の最適解の
対称差にある交互道を1本交換して、合計重みを保った2つの k 本解を作れることから従います。
## 計算量

部分木の大きさを使って分割を平衡化します。頂点数 $N$ に対し、時間・作業領域は $O(N\log N)$（$N\le1$ では定数）。

```cpp
#include <cassert>
#include "daily/tree/TreeMatchingProfile.hpp"
int main() {
    using namespace eez::daily;
    const TreeMatchingEdge es[] = { {0,1,2}, {1,2,9}, {2,3,3} };
    const auto p=tree_matching_profile(4,es);
    assert(p.size()==3 && p[1]==9 && p[2]==5);
}
```
