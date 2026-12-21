---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_distance_moments.cpp
    title: tests/daily_dynamic_tree_distance_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeDistanceMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeDistanceMoments.hpp
  bundledCode: "#line 2 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeDistanceMoments.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\
    \n#include <cstddef>\n#line 9 \"daily/tree/DynamicTreeDistanceMoments.hpp\"\n\n\
    namespace eez::daily {\ntemplate<class T>\nstruct TreeDistanceMomentQuery { T\
    \ weight=T(0),distance=T(0),squared_distance=T(0); };\n\ntemplate<class T>\nclass\
    \ DynamicTreeDistanceMoments {\n    using Moment=TreeDistanceMomentQuery<T>;\n\
    \    CentroidDecomposition decomposition_;\n    std::vector<T> weight_;\n    std::vector<Moment>\
    \ all_,branch_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<std::size_t>(v)>=weight_.size())\n\
    \            throw std::out_of_range(\"dynamic tree distance moment vertex\");\n\
    \    }\n    static void accumulate(Moment& a,const Moment& x) {\n        a.weight=a.weight+x.weight;\n\
    \        a.distance=a.distance+x.distance;\n        a.squared_distance=a.squared_distance+x.squared_distance;\n\
    \    }\n    void apply(int v,const T& delta) {\n        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c])\
    \ {\n            const T d(decomposition_.dist[v][decomposition_.level[c]]);\n\
    \            const T first=delta*d;\n            const Moment x{delta,first,first*d};\n\
    \            accumulate(all_[c],x);\n            // Store this branch's moments\
    \ measured from its parent's centroid.\n            if(child>=0) accumulate(branch_[child],x);\n\
    \        }\n    }\n\npublic:\n    DynamicTreeDistanceMoments(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                               std::span<const T>\
    \ initial={})\n        :decomposition_(n,edges,true),weight_(n,T(0)),all_(n),branch_(n)\
    \ {\n        if(!initial.empty() && initial.size()!=weight_.size())\n        \
    \    throw std::invalid_argument(\"dynamic tree distance moment initial size\"\
    );\n        if(!initial.empty()) for(int v=0;v<n;++v) {weight_[v]=initial[v];apply(v,initial[v]);}\n\
    \    }\n\n    T weight(int v) const {check(v);return weight_[v];}\n    void add_weight(int\
    \ v,T delta) {\n        check(v);weight_[v]=weight_[v]+delta;apply(v,delta);\n\
    \    }\n    void set_weight(int v,T next) {\n        check(v);add_weight(v,next-weight_[v]);\n\
    \    }\n\n    Moment query(int v) const {\n        check(v);\n        Moment answer;\n\
    \        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c]) {\n   \
    \         const T d(decomposition_.dist[v][decomposition_.level[c]]);\n      \
    \      auto [w,first,second]=all_[c];\n            if(child>=0) {\n          \
    \      w=w-branch_[child].weight;\n                first=first-branch_[child].distance;\n\
    \                second=second-branch_[child].squared_distance;\n            }\n\
    \            // Remaining vertices are separated by c, so their distance is d\
    \ + d(c,u).\n            answer.weight=answer.weight+w;\n            answer.distance=answer.distance+first+d*w;\n\
    \            answer.squared_distance=answer.squared_distance+second+T(2)*d*first+d*d*w;\n\
    \        }\n        return answer;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeDistanceMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeDistanceMoments.hpp.html\n\
    #include \"CentroidDecomposition.hpp\"\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T>\nstruct TreeDistanceMomentQuery { T weight=T(0),distance=T(0),squared_distance=T(0);\
    \ };\n\ntemplate<class T>\nclass DynamicTreeDistanceMoments {\n    using Moment=TreeDistanceMomentQuery<T>;\n\
    \    CentroidDecomposition decomposition_;\n    std::vector<T> weight_;\n    std::vector<Moment>\
    \ all_,branch_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<std::size_t>(v)>=weight_.size())\n\
    \            throw std::out_of_range(\"dynamic tree distance moment vertex\");\n\
    \    }\n    static void accumulate(Moment& a,const Moment& x) {\n        a.weight=a.weight+x.weight;\n\
    \        a.distance=a.distance+x.distance;\n        a.squared_distance=a.squared_distance+x.squared_distance;\n\
    \    }\n    void apply(int v,const T& delta) {\n        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c])\
    \ {\n            const T d(decomposition_.dist[v][decomposition_.level[c]]);\n\
    \            const T first=delta*d;\n            const Moment x{delta,first,first*d};\n\
    \            accumulate(all_[c],x);\n            // Store this branch's moments\
    \ measured from its parent's centroid.\n            if(child>=0) accumulate(branch_[child],x);\n\
    \        }\n    }\n\npublic:\n    DynamicTreeDistanceMoments(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                               std::span<const T>\
    \ initial={})\n        :decomposition_(n,edges,true),weight_(n,T(0)),all_(n),branch_(n)\
    \ {\n        if(!initial.empty() && initial.size()!=weight_.size())\n        \
    \    throw std::invalid_argument(\"dynamic tree distance moment initial size\"\
    );\n        if(!initial.empty()) for(int v=0;v<n;++v) {weight_[v]=initial[v];apply(v,initial[v]);}\n\
    \    }\n\n    T weight(int v) const {check(v);return weight_[v];}\n    void add_weight(int\
    \ v,T delta) {\n        check(v);weight_[v]=weight_[v]+delta;apply(v,delta);\n\
    \    }\n    void set_weight(int v,T next) {\n        check(v);add_weight(v,next-weight_[v]);\n\
    \    }\n\n    Moment query(int v) const {\n        check(v);\n        Moment answer;\n\
    \        for(int c=v,child=-1;c>=0;child=c,c=decomposition_.parent[c]) {\n   \
    \         const T d(decomposition_.dist[v][decomposition_.level[c]]);\n      \
    \      auto [w,first,second]=all_[c];\n            if(child>=0) {\n          \
    \      w=w-branch_[child].weight;\n                first=first-branch_[child].distance;\n\
    \                second=second-branch_[child].squared_distance;\n            }\n\
    \            // Remaining vertices are separated by c, so their distance is d\
    \ + d(c,u).\n            answer.weight=answer.weight+w;\n            answer.distance=answer.distance+first+d*w;\n\
    \            answer.squared_distance=answer.squared_distance+second+T(2)*d*first+d*d*w;\n\
    \        }\n        return answer;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/DynamicTreeDistanceMoments.hpp
  requiredBy:
  - tests/daily_dynamic_tree_distance_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/DynamicTreeDistanceMoments.hpp
layout: document
title: "\u9802\u70B9\u91CD\u307F\u306E\u66F4\u65B0\u3068\u68EE\u306E\u8DDD\u96E2\u30E2\
  \u30FC\u30E1\u30F3\u30C8 (DynamicTreeDistanceMoments)"
---

頂点に重みを持つ無向森が与えられる。頂点重みを更新しながら、指定頂点から同じ連結成分への重み付き距離和と距離の二乗和を求める。

## 問題例

各地点の人口が増減するとき、候補地点ごとの人口で重み付けした距離和と二乗距離和を問い合わせる。

## API

- `DynamicTreeDistanceMoments<T>(n,edges,initial={})`: 固定された単位長の辺を持つ森。初期重み列が空なら全て 0、空でなければ頂点数と同じ長さが必要。
- `add_weight(v,delta)`・`set_weight(v,value)`: 頂点重みへの加算・代入。`weight(v)` は現在値。
- `query(v)` は同じ連結成分について、`weight`（重み総和）、`distance`（重み付き距離和）、`squared_distance`（重み付き二乗距離和）を返す。中心自身の重みは weight にだけ寄与し、他成分の重みは含めない。
- `T` は整数から構築でき、加減乗算できる環の値型。負の重みや素数法の `ModInt` も使える。
- 固定幅整数では中間値を含め、型に収まること。例えば set_weight が先に求める「新値−旧値」も範囲内でなければならない。検査なし。辺の追加・削除や、単位長でない辺は対象外。

空の森は構築できるが、有効な頂点はない。範囲外の頂点は std::out_of_range、初期重み列が空でなく長さが異なる場合や、自己ループ・平行辺・閉路を含む入力は `std::invalid_argument`。範囲外の辺端点も `std::out_of_range`。

## 計算量

構築・領域 $O(N\log N)$、加算・代入・問い合わせ $O(\log N)$、頂点重みの取得 $O(1)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数です。次数を指定して一括計算する静的版は `TreeDistanceMoments` を使います。 C++20、AVX2 不要です。

重心祖先ごとに重み・重み付き距離・二乗距離を集計する。問い合わせ元と同じ枝を引き、重心からの距離を二項展開して足し戻す。

```cpp
#include "daily/tree/DynamicTreeDistanceMoments.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    DynamicTreeDistanceMoments<long long> index(3, edges);
    index.set_weight(2, 3);
    const auto q = index.query(0);
    assert(q.weight == 3 && q.distance == 6 && q.squared_distance == 12);
}
```
