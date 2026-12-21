---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/tree_distance_convolution.cpp
    title: tests/tree_distance_convolution.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
    title: verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceConvolution.hpp
  bundledCode: "#line 2 \"daily/tree/TreeDistanceConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Coefficient d is the sum of a[u]*b[v] over ordered\
    \ pairs at distance d.\n// The callback computes the ordered bilinear convolution\
    \ of its spans.\ntemplate<class T,class Convolution,class Add=std::plus<T>,class\
    \ Sub=std::minus<T>>\nstd::vector<T> tree_distance_convolution(\n    std::span<const\
    \ std::pair<int,int>> edges,std::span<const T> a,\n    std::span<const T> b,T\
    \ zero,Convolution convolution,Add add={},Sub sub={}) {\n    if(a.size()!=b.size()\
    \ || edges.size()!=(a.empty()?0:a.size()-1))\n        throw std::invalid_argument(\"\
    invalid tree distance convolution sizes\");\n    if(a.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree distance convolution too large\");\n \
    \   const int n=int(a.size());\n    if(!n) return {};\n\n    std::vector<std::vector<int>>\
    \ graph(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n\
    \ || u==v)\n            throw std::invalid_argument(\"invalid tree edge\");\n\
    \        graph[u].push_back(v); graph[v].push_back(u);\n    }\n    {\n       \
    \ std::vector<bool> seen(n);\n        std::vector<int> queue{0};\n        seen[0]=true;\n\
    \        for(std::size_t i=0;i<queue.size();++i) for(int v:graph[queue[i]])\n\
    \            if(!seen[v]) {seen[v]=true;queue.push_back(v);}\n        if(int(queue.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n    }\n\n    std::vector<T>\
    \ answer(n,zero);\n    std::vector<bool> removed(n);\n    std::vector<int> todo{0},order,parent(n),size(n);\n\
    \    struct Visit { int v,parent,depth; };\n    std::vector<Visit> stack;\n  \
    \  std::vector<T> all_a,all_b,branch_a,branch_b;\n    auto append=[&](std::vector<T>&\
    \ x,std::vector<T>& y,int d,int v) {\n        if(int(x.size())<=d) {x.resize(d+1,zero);\
    \ y.resize(d+1,zero);}\n        x[d]=add(x[d],a[v]); y[d]=add(y[d],b[v]);\n  \
    \  };\n    auto fold=[&](const std::vector<T>& x,const std::vector<T>& y,\n  \
    \                std::size_t offset,bool subtract) {\n        auto c=convolution(std::span<const\
    \ T>(x),std::span<const T>(y));\n        if(c.size()!=x.size()+y.size()-1)\n \
    \           throw std::length_error(\"invalid distance convolution length\");\n\
    \        for(std::size_t i=0;i<c.size() && i+offset<answer.size();++i) {\n   \
    \         auto& cell=answer[i+offset];\n            cell=subtract?sub(cell,c[i]):add(cell,c[i]);\n\
    \        }\n    };\n    while(!todo.empty()) {\n        int root=todo.back();\n\
    \        todo.pop_back();\n        parent[root]=-1;\n        order.clear(); order.push_back(root);\n\
    \        for(std::size_t i=0;i<order.size();++i) {\n            int u=order[i];\n\
    \            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {\n         \
    \       parent[v]=u;\n                order.push_back(v);\n            }\n   \
    \     }\n        const int total=int(order.size());\n        int c=root;\n   \
    \     for(int i=total;i-- > 0;) {\n            int u=order[i], largest=0;\n  \
    \          size[u]=1;\n            for(int v:graph[u]) if(!removed[v] && v!=parent[u])\
    \ {\n                size[u]+=size[v];\n                largest=std::max(largest,size[v]);\n\
    \            }\n            if(std::max(largest,total-size[u])<=total/2) c=u;\n\
    \        }\n        removed[c]=true;\n        all_a.assign(1,a[c]); all_b.assign(1,b[c]);\n\
    \        for(int v:graph[c]) if(!removed[v]) {\n            todo.push_back(v);\n\
    \            branch_a.clear(); branch_b.clear();\n            stack.clear(); stack.push_back({v,c,1});\n\
    \            while(!stack.empty()) {\n                auto [u,p,d]=stack.back();\
    \ stack.pop_back();\n                append(all_a,all_b,d,u);\n              \
    \  append(branch_a,branch_b,d-1,u);\n                for(int w:graph[u]) if(!removed[w]\
    \ && w!=p) stack.push_back({w,u,d+1});\n            }\n            fold(branch_a,branch_b,2,true);\n\
    \        }\n        fold(all_a,all_b,0,false);\n    }\n    return answer;\n}\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceConvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Coefficient d is the sum of a[u]*b[v] over ordered\
    \ pairs at distance d.\n// The callback computes the ordered bilinear convolution\
    \ of its spans.\ntemplate<class T,class Convolution,class Add=std::plus<T>,class\
    \ Sub=std::minus<T>>\nstd::vector<T> tree_distance_convolution(\n    std::span<const\
    \ std::pair<int,int>> edges,std::span<const T> a,\n    std::span<const T> b,T\
    \ zero,Convolution convolution,Add add={},Sub sub={}) {\n    if(a.size()!=b.size()\
    \ || edges.size()!=(a.empty()?0:a.size()-1))\n        throw std::invalid_argument(\"\
    invalid tree distance convolution sizes\");\n    if(a.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree distance convolution too large\");\n \
    \   const int n=int(a.size());\n    if(!n) return {};\n\n    std::vector<std::vector<int>>\
    \ graph(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n\
    \ || u==v)\n            throw std::invalid_argument(\"invalid tree edge\");\n\
    \        graph[u].push_back(v); graph[v].push_back(u);\n    }\n    {\n       \
    \ std::vector<bool> seen(n);\n        std::vector<int> queue{0};\n        seen[0]=true;\n\
    \        for(std::size_t i=0;i<queue.size();++i) for(int v:graph[queue[i]])\n\
    \            if(!seen[v]) {seen[v]=true;queue.push_back(v);}\n        if(int(queue.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n    }\n\n    std::vector<T>\
    \ answer(n,zero);\n    std::vector<bool> removed(n);\n    std::vector<int> todo{0},order,parent(n),size(n);\n\
    \    struct Visit { int v,parent,depth; };\n    std::vector<Visit> stack;\n  \
    \  std::vector<T> all_a,all_b,branch_a,branch_b;\n    auto append=[&](std::vector<T>&\
    \ x,std::vector<T>& y,int d,int v) {\n        if(int(x.size())<=d) {x.resize(d+1,zero);\
    \ y.resize(d+1,zero);}\n        x[d]=add(x[d],a[v]); y[d]=add(y[d],b[v]);\n  \
    \  };\n    auto fold=[&](const std::vector<T>& x,const std::vector<T>& y,\n  \
    \                std::size_t offset,bool subtract) {\n        auto c=convolution(std::span<const\
    \ T>(x),std::span<const T>(y));\n        if(c.size()!=x.size()+y.size()-1)\n \
    \           throw std::length_error(\"invalid distance convolution length\");\n\
    \        for(std::size_t i=0;i<c.size() && i+offset<answer.size();++i) {\n   \
    \         auto& cell=answer[i+offset];\n            cell=subtract?sub(cell,c[i]):add(cell,c[i]);\n\
    \        }\n    };\n    while(!todo.empty()) {\n        int root=todo.back();\n\
    \        todo.pop_back();\n        parent[root]=-1;\n        order.clear(); order.push_back(root);\n\
    \        for(std::size_t i=0;i<order.size();++i) {\n            int u=order[i];\n\
    \            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {\n         \
    \       parent[v]=u;\n                order.push_back(v);\n            }\n   \
    \     }\n        const int total=int(order.size());\n        int c=root;\n   \
    \     for(int i=total;i-- > 0;) {\n            int u=order[i], largest=0;\n  \
    \          size[u]=1;\n            for(int v:graph[u]) if(!removed[v] && v!=parent[u])\
    \ {\n                size[u]+=size[v];\n                largest=std::max(largest,size[v]);\n\
    \            }\n            if(std::max(largest,total-size[u])<=total/2) c=u;\n\
    \        }\n        removed[c]=true;\n        all_a.assign(1,a[c]); all_b.assign(1,b[c]);\n\
    \        for(int v:graph[c]) if(!removed[v]) {\n            todo.push_back(v);\n\
    \            branch_a.clear(); branch_b.clear();\n            stack.clear(); stack.push_back({v,c,1});\n\
    \            while(!stack.empty()) {\n                auto [u,p,d]=stack.back();\
    \ stack.pop_back();\n                append(all_a,all_b,d,u);\n              \
    \  append(branch_a,branch_b,d-1,u);\n                for(int w:graph[u]) if(!removed[w]\
    \ && w!=p) stack.push_back({w,u,d+1});\n            }\n            fold(branch_a,branch_b,2,true);\n\
    \        }\n        fold(all_a,all_b,0,false);\n    }\n    return answer;\n}\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeDistanceConvolution.hpp
  requiredBy:
  - tests/tree_distance_convolution.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
documentation_of: daily/tree/TreeDistanceConvolution.hpp
layout: document
title: "\u6728\u4E0A\u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\u7573\u307F\u8FBC\u307F\
  \ (TreeDistanceConvolution)"
---

単位辺の木で、距離ごとに順序付き頂点対の重みの積を集約します。
両方の頂点重みを 1 にすれば距離ごとの頂点対数、
0/1 にすれば二つの指定集合の間の距離分布を求められます。

```cpp
#include "daily/tree/TreeDistanceConvolution.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    const std::vector<int> a{2, 3}, b{5, 7};
    auto direct = [](std::span<const int> x, std::span<const int> y) {
        std::vector<int> c(x.size() + y.size() - 1);
        for (std::size_t i = 0; i < x.size(); ++i)
            for (std::size_t j = 0; j < y.size(); ++j) c[i + j] += x[i] * y[j];
        return c;
    };
    auto c = eez::daily::tree_distance_convolution<int>(edges, a, b, 0, direct);
    return c != std::vector<int>{31, 29}; // 距離 0、距離 1
}
```

## API

`eez::daily::tree_distance_convolution<T>(edges, a, b, zero, convolution, add, sub)`。
引数の辺集合と二つの重み列は `std::span<const ...>` を渡します。
頂点番号は 0 始まりです。 `a` と `b` は同じ長さ N で、
辺は連結な木を表す N−1 本の無向辺を渡します。
N=0 では空の辺と空の重み列を許し、空列を返す。非連結・ループ・範囲外端点や辺数・重み列の長さの不一致は `std::invalid_argument`。

戻り値は長さ N で、d 番目は距離 d の順序付き頂点対 (u,v) について
`a[u]*b[v]` を足した値です。 d=0 も含みます。
両方の重みが 1 なら、距離が正の順序なし対の個数は結果の半分。距離 0 の $(v,v)$ は一度だけ数える。
一般の別々の重み列や非可換積では、結果を単純に半分にして順序なしの重み集約とはみなせない。

`zero` は加法単位元で、`add` と `sub` は加法可換群の演算です。
省略時は `+` と `-` を使います。
`convolution(span<const T> x, span<const T> y)` は、左入力を左因子とした
双線形な畳み込みを、長さ `x.size()+y.size()-1` の列で返します。
非可換な積でも、この順序を保つ実装なら使える。コールバックが返す長さが仕様と異なれば `std::length_error`。
整数の中間値や剰余の扱いは、渡す演算と畳み込みに従います。

重心からの距離で両列を集約して畳み込み、同じ枝の中にある頂点対を引きます。
二頂点が初めて別れる重心で一度だけ寄与し、同一頂点の対も一度数えます。
グラフ処理は $O(N\log N)$ 時間で、畳み込みコールバックの累計時間を加える。

頂点数 $1$ 以下なら、畳み込みコールバックを除くグラフ処理は定数時間・領域。
各畳み込みを準線形に実行できる環境（適切な NTT など）なら、全体は $O(N\log^2 N)$。
追加領域は O(N) と、使用する畳み込みの作業領域です。
木の走査は反復で行い、深い木でも再帰を使いません。
C++20・SIMD 不要です。
