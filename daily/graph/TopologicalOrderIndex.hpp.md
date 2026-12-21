---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/TopologicalOrderIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TopologicalOrderIndex.hpp
  bundledCode: "#line 2 \"daily/graph/TopologicalOrderIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalOrderIndex.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct TopologicalOrderCount {\n    std::uint64_t value; //\
    \ UINT64_MAX when excess == true.\n    bool excess;\n};\n\nclass TopologicalOrderIndex\
    \ {\n    using Mask=std::uint32_t;\n    using Count=TopologicalOrderCount;\n \
    \   int n_;\n    Mask full_;\n    std::vector<Mask> before_;\n    std::vector<std::uint64_t>\
    \ count_;\n    std::vector<bool> excess_;\n\n    static Count add(Count a,Count\
    \ b) {\n        constexpr auto cap=std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.excess || b.excess || b.value>cap-a.value) return {cap,true};\n\
    \        return {a.value+b.value,false};\n    }\n    Count at(Mask m) const {\
    \ return {count_[m],excess_[m]}; }\n    bool next(Mask m,int v) const { return\
    \ (before_[v]&m)==before_[v]; }\n\npublic:\n    TopologicalOrderIndex(int n,std::span<const\
    \ std::pair<int,int>> edges):n_(n) {\n        if (n<0 || n>22) throw std::invalid_argument(\"\
    topological order index requires 0 <= n <= 22\");\n        full_=(Mask{1}<<n)-1;\n\
    \        before_.assign(n,0);\n        for (auto [u,v]:edges) {\n            if\
    \ (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"topological edge\");\n\
    \            before_[v]|=Mask{1}<<u;\n        }\n        count_.assign(full_+1,0);\
    \ excess_.assign(full_+1,false); count_[full_]=1;\n        for (Mask m=full_;m-->0;)\
    \ {\n            Count sum{0,false};\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (next(m,v))\
    \ sum=add(sum,at(m|(Mask{1}<<v)));\n            }\n            count_[m]=sum.value;\
    \ excess_[m]=sum.excess;\n        }\n    }\n    Count count() const { return at(0);\
    \ }\n    std::optional<std::vector<int>> kth(std::uint64_t k) const {\n      \
    \  if (!excess_[0] && k>=count_[0]) return std::nullopt;\n        std::vector<int>\
    \ out;\n        Mask m=0;\n        while (m!=full_) {\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (!next(m,v))\
    \ continue;\n                const Mask t=m|(Mask{1}<<v);\n                if\
    \ (excess_[t] || k<count_[t]) { m=t; out.push_back(v); break; }\n            \
    \    k-=count_[t];\n            }\n        }\n        return out;\n    }\n   \
    \ Count rank(std::span<const int> order) const {\n        if (order.size()!=static_cast<std::size_t>(n_))\
    \ throw std::invalid_argument(\"wrong order length\");\n        Count rank{0,false};\n\
    \        Mask m=0;\n        for (int v:order) {\n            if (v<0 || v>=n_)\
    \ throw std::invalid_argument(\"vertex outside topological order\");\n       \
    \     const Mask bit=Mask{1}<<v;\n            if ((m&bit) || !next(m,v)) throw\
    \ std::invalid_argument(\"not a topological order\");\n            for (Mask todo=(full_^m)&(bit-1);todo;todo&=todo-1)\
    \ {\n                const int u=std::countr_zero(todo);\n                if (next(m,u))\
    \ rank=add(rank,at(m|(Mask{1}<<u)));\n            }\n            m|=bit;\n   \
    \     }\n        return rank;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TopologicalOrderIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/TopologicalOrderIndex.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct TopologicalOrderCount {\n    std::uint64_t value; //\
    \ UINT64_MAX when excess == true.\n    bool excess;\n};\n\nclass TopologicalOrderIndex\
    \ {\n    using Mask=std::uint32_t;\n    using Count=TopologicalOrderCount;\n \
    \   int n_;\n    Mask full_;\n    std::vector<Mask> before_;\n    std::vector<std::uint64_t>\
    \ count_;\n    std::vector<bool> excess_;\n\n    static Count add(Count a,Count\
    \ b) {\n        constexpr auto cap=std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.excess || b.excess || b.value>cap-a.value) return {cap,true};\n\
    \        return {a.value+b.value,false};\n    }\n    Count at(Mask m) const {\
    \ return {count_[m],excess_[m]}; }\n    bool next(Mask m,int v) const { return\
    \ (before_[v]&m)==before_[v]; }\n\npublic:\n    TopologicalOrderIndex(int n,std::span<const\
    \ std::pair<int,int>> edges):n_(n) {\n        if (n<0 || n>22) throw std::invalid_argument(\"\
    topological order index requires 0 <= n <= 22\");\n        full_=(Mask{1}<<n)-1;\n\
    \        before_.assign(n,0);\n        for (auto [u,v]:edges) {\n            if\
    \ (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"topological edge\");\n\
    \            before_[v]|=Mask{1}<<u;\n        }\n        count_.assign(full_+1,0);\
    \ excess_.assign(full_+1,false); count_[full_]=1;\n        for (Mask m=full_;m-->0;)\
    \ {\n            Count sum{0,false};\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (next(m,v))\
    \ sum=add(sum,at(m|(Mask{1}<<v)));\n            }\n            count_[m]=sum.value;\
    \ excess_[m]=sum.excess;\n        }\n    }\n    Count count() const { return at(0);\
    \ }\n    std::optional<std::vector<int>> kth(std::uint64_t k) const {\n      \
    \  if (!excess_[0] && k>=count_[0]) return std::nullopt;\n        std::vector<int>\
    \ out;\n        Mask m=0;\n        while (m!=full_) {\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (!next(m,v))\
    \ continue;\n                const Mask t=m|(Mask{1}<<v);\n                if\
    \ (excess_[t] || k<count_[t]) { m=t; out.push_back(v); break; }\n            \
    \    k-=count_[t];\n            }\n        }\n        return out;\n    }\n   \
    \ Count rank(std::span<const int> order) const {\n        if (order.size()!=static_cast<std::size_t>(n_))\
    \ throw std::invalid_argument(\"wrong order length\");\n        Count rank{0,false};\n\
    \        Mask m=0;\n        for (int v:order) {\n            if (v<0 || v>=n_)\
    \ throw std::invalid_argument(\"vertex outside topological order\");\n       \
    \     const Mask bit=Mask{1}<<v;\n            if ((m&bit) || !next(m,v)) throw\
    \ std::invalid_argument(\"not a topological order\");\n            for (Mask todo=(full_^m)&(bit-1);todo;todo&=todo-1)\
    \ {\n                const int u=std::countr_zero(todo);\n                if (next(m,u))\
    \ rank=add(rank,at(m|(Mask{1}<<u)));\n            }\n            m|=bit;\n   \
    \     }\n        return rank;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/TopologicalOrderIndex.hpp
  requiredBy:
  - tests/daily_graph_queries_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/TopologicalOrderIndex.hpp
layout: document
title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u306E\u500B\u6570\u30FB\u9806\
  \u4F4D\u30FB\u9078\u629E"
---

22 頂点以下の有向グラフに対し、トポロジカル順序の総数、辞書順の順位と指定順位の順序を求める。

自己ループや閉路を含むグラフでは順序の個数は 0。並行辺を許す。0 頂点なら空列が一つの順序。順位は頂点番号による辞書順で 0 始まり。空グラフでは `kth(0)` が空列を返し、その順位は `{value=0,excess=false}`。

## API

`TopologicalOrderIndex(n, edges)` に有向辺を渡す。$N$ が $0$ から $22$ の範囲外なら `std::invalid_argument`、辺の端点が範囲外なら `std::out_of_range`。
- `count()` と `rank(order)` は `{value,excess}` を返す。真値が符号なし64ビットの最大値を超える場合のみ `excess=true` で、値を最大値に飽和させる。
- `kth(k)`: 符号なし64ビット順位の順序。存在しなければ `nullopt`。
- `rank` に頂点数と長さが異なる列、同じ頂点を繰り返す列、範囲外頂点を含む列、または辺の先行条件を破る列を渡すと `std::invalid_argument`。

総数が符号なし64ビットの最大値を超える場合も、その最大値以下の順位を kth で指定できる。
総数の excess と指定した順序の順位の excess は別々に判定する。


## 計算量

前処理は時間 $O(M+N2^N)$、領域 $O(2^N)$。個数照会は $O(1)$、順位と選択は各 $O(N^2)$。照会から返す順序列は $O(N)$ 要素。既に置いた頂点集合ごとの遷移で数える。閉路があって順序数が $0$ の場合も、構築では全頂点集合の表を作ります。

```cpp
#include "daily/graph/TopologicalOrderIndex.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,2},{1,2} };
    eez::daily::TopologicalOrderIndex x(3,e);
    return !(x.count().value==2 && x.kth(1)==std::vector<int>{1,0,2});
}
```
