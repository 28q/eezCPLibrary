---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/arborescence_weights.hpp
    title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\
      \u6728\u306E\u91CD\u307F\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/maximal_minors.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\
      \u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_capacity_and_euler.cpp
    title: tests/daily_capacity_and_euler.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
    title: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedEulerCircuitCount.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedEulerCircuitCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html\n\
    #line 2 \"daily/graph/arborescence_weights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    #line 2 \"daily/math/maximal_minors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#line 8 \"daily/math/maximal_minors.hpp\"\
    \n\nnamespace eez::daily {\n// m x (m+1) over a field: entry j = (-1)^(m+j) det(A\
    \ without column j).\ntemplate<class F>\nstd::vector<F> signed_maximal_minors(std::vector<std::vector<F>>\
    \ a) {\n    using std::size_t;\n    const size_t m = a.size();\n    for (const\
    \ auto& row : a)\n        if (row.size() != m + 1) throw std::invalid_argument(\"\
    expected m x (m+1)\");\n    std::vector<size_t> col(m + 1);\n    std::iota(col.begin(),\
    \ col.end(), size_t{0});\n    std::vector<F> y(m + 1, F(0));\n    F det(1);\n\
    \    for (size_t i = 0; i < m; ++i) {\n        size_t p = i;\n        while (p\
    \ <= m && a[i][p] == F(0)) ++p;\n        if (p > m) return y; // dependent rows:\
    \ all maximal minors vanish\n        if (p != i) {\n            for (auto& row\
    \ : a) std::swap(row[i], row[p]);\n            std::swap(col[i], col[p]);\n  \
    \          det = F(0) - det;\n        }\n        det *= a[i][i];\n        const\
    \ F inv = a[i][i].inv();\n        for (size_t j = i + 1; j <= m; ++j) a[i][j]\
    \ *= inv;\n        for (size_t k = i + 1; k < m; ++k)\n            if (!(a[k][i]\
    \ == F(0)))\n                for (size_t j = i + 1; j <= m; ++j) a[k][j] -= a[k][i]\
    \ * a[i][j];\n    }\n    // Ay = 0; the minor at the one free column fixes the\
    \ scale.\n    y[col[m]] = det;\n    for (size_t i = m; i-- > 0;)\n        for\
    \ (size_t j = i + 1; j <= m; ++j) y[col[i]] -= a[i][j] * y[col[j]];\n    return\
    \ y;\n}\n} // namespace eez::daily\n#line 8 \"daily/graph/arborescence_weights.hpp\"\
    \n\nnamespace eez::daily {\n// Sum of products of edge weights over spanning trees\
    \ directed toward each root.\ntemplate<class F>\nstd::vector<F> arborescence_weights(int\
    \ n, const std::vector<std::tuple<int, int, F>>& edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n    // Transposed out-Laplacian\
    \ without its last row.\n    std::vector<std::vector<F>> a(n ? n - 1 : 0, std::vector<F>(n,\
    \ F(0)));\n    for (const auto& [u, v, w] : edges) {\n        if (u < 0 || u >=\
    \ n || v < 0 || v >= n) throw std::invalid_argument(\"invalid endpoint\");\n \
    \       if (u == v) continue;\n        if (u < n - 1) a[u][u] += w;\n        if\
    \ (v < n - 1) a[v][u] -= w;\n    }\n    if (!n) return {};\n    return signed_maximal_minors(std::move(a));\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n#include <limits>\n#include <span>\n#line 11 \"daily/graph/DirectedEulerCircuitCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class F>\nstruct DirectedEulerCircuitCount\
    \ {\n    bool exists;\n    F cyclic;\n    std::vector<F> by_start;\n};\n\n// The\
    \ edges are labelled by their input indices, including parallel edges and loops.\n\
    template<class F>\nDirectedEulerCircuitCount<F> count_directed_euler_circuits(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    if(n<0) throw std::invalid_argument(\"\
    negative directed Euler size\");\n    if(edges.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed Euler edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    std::vector<int> out(n),in(n),active(n,-1);\n    for(auto [u,v]:edges)\
    \ {\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"directed\
    \ Euler edge endpoint\");\n        ++out[u];++in[v];adj[u].push_back(v);\n   \
    \ }\n    DirectedEulerCircuitCount<F> result{false,F(0),std::vector<F>(n,F(0))};\n\
    \    if(edges.empty()) return {true,F(1),std::vector<F>(n,F(1))};\n    if(out!=in)\
    \ return result;\n    // For a balanced digraph, reaching the entire support implies\
    \ strong connectivity.\n    const int root=edges.front().first;\n    std::vector<int>\
    \ order{root};\n    active[root]=0;\n    for(std::size_t i=0;i<order.size();++i)\
    \ for(int v:adj[order[i]]) if(active[v]<0) {\n        active[v]=static_cast<int>(order.size());\n\
    \        order.push_back(v);\n    }\n    for(int v=0;v<n;++v) if(out[v] && active[v]<0)\
    \ return result;\n    std::vector<std::tuple<int,int,F>> compact;\n    compact.reserve(edges.size());\n\
    \    for(auto [u,v]:edges) if(u!=v) compact.emplace_back(active[u],active[v],F(1));\n\
    \    const auto tree=arborescence_weights(static_cast<int>(order.size()),compact);\n\
    \    F factorial_product(1);\n    for(int u:order) for(int k=2;k<out[u];++k) factorial_product*=F(k);\n\
    \    result.exists=true;\n    result.cyclic=tree[0]*factorial_product;\n    for(int\
    \ u:order) result.by_start[u]=result.cyclic*F(out[u]);\n    return result;\n}\n\
    \n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedEulerCircuitCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html\n\
    #include \"arborescence_weights.hpp\"\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class F>\nstruct DirectedEulerCircuitCount\
    \ {\n    bool exists;\n    F cyclic;\n    std::vector<F> by_start;\n};\n\n// The\
    \ edges are labelled by their input indices, including parallel edges and loops.\n\
    template<class F>\nDirectedEulerCircuitCount<F> count_directed_euler_circuits(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    if(n<0) throw std::invalid_argument(\"\
    negative directed Euler size\");\n    if(edges.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed Euler edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    std::vector<int> out(n),in(n),active(n,-1);\n    for(auto [u,v]:edges)\
    \ {\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"directed\
    \ Euler edge endpoint\");\n        ++out[u];++in[v];adj[u].push_back(v);\n   \
    \ }\n    DirectedEulerCircuitCount<F> result{false,F(0),std::vector<F>(n,F(0))};\n\
    \    if(edges.empty()) return {true,F(1),std::vector<F>(n,F(1))};\n    if(out!=in)\
    \ return result;\n    // For a balanced digraph, reaching the entire support implies\
    \ strong connectivity.\n    const int root=edges.front().first;\n    std::vector<int>\
    \ order{root};\n    active[root]=0;\n    for(std::size_t i=0;i<order.size();++i)\
    \ for(int v:adj[order[i]]) if(active[v]<0) {\n        active[v]=static_cast<int>(order.size());\n\
    \        order.push_back(v);\n    }\n    for(int v=0;v<n;++v) if(out[v] && active[v]<0)\
    \ return result;\n    std::vector<std::tuple<int,int,F>> compact;\n    compact.reserve(edges.size());\n\
    \    for(auto [u,v]:edges) if(u!=v) compact.emplace_back(active[u],active[v],F(1));\n\
    \    const auto tree=arborescence_weights(static_cast<int>(order.size()),compact);\n\
    \    F factorial_product(1);\n    for(int u:order) for(int k=2;k<out[u];++k) factorial_product*=F(k);\n\
    \    result.exists=true;\n    result.cyclic=tree[0]*factorial_product;\n    for(int\
    \ u:order) result.by_start[u]=result.cyclic*F(out[u]);\n    return result;\n}\n\
    \n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/arborescence_weights.hpp
  - daily/math/maximal_minors.hpp
  isVerificationFile: false
  path: daily/graph/DirectedEulerCircuitCount.hpp
  requiredBy:
  - tests/daily_capacity_and_euler.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
documentation_of: daily/graph/DirectedEulerCircuitCount.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u30AA\u30A4\u30E9\u30FC\u9589\u8DEF\u6570\
  \ (DirectedEulerCircuitCount)"
---

各辺を入力 ID で区別する有向グラフが与えられる。すべての辺を一度ずつ使う閉路を、巡回シフトを同一視して数える。

## 問題例

平行辺や自己ループを持つ有向多重グラフで、出発辺を固定したオイラー閉路の通り数を素数で割った余りを求める。

## API

- `count_directed_euler_circuits<F>(n,edges)`: 辺は端点 `pair<int,int>` の列。平行辺・自己ループは入力 ID ごとに区別する。
- `cyclic` は巡回シフトを同一視した個数。辺があるとき、任意の一つの辺 ID を先頭に固定した個数と一致。
- `by_start[v]` は先頭頂点を $v$ に固定し、辺 ID 列を区別した個数。辺があるグラフの孤立頂点では $0$。辺がある場合、各始点の個数は cyclic とその始点の出次数の積。
- `exists` は閉路が存在するか。体の標数によって個数が $0$ になっても、存在すれば `true`。
- 空辺集合では exists=true、cyclic=1、各 by_start[v]=1 とする。頂点もなければ by_start は空。
  辺があり、次数不均衡または辺に接する頂点が強連結でなければ exists=false で、個数は全て0。`F` は厳密な体。例えば素数法の `ModInt<P>`。出次数以上の標数は不要で、個数の剰余が 0 でも `exists` とは独立。

逆向きの辺列と同一視する規約ではなく、同一視するのは巡回シフトだけ。負の頂点数は `std::invalid_argument`、範囲外端点は `std::out_of_range`。入力辺数が `INT_MAX` を超える場合は `std::length_error`。

## 計算量

時間 $O(N+M+K^3)$、領域 $O(N+M+K^2)$。
$N$ は頂点数、$M$ は辺数、$K$ は辺に接する頂点数。体の演算を定数時間とする。辺なし・存在条件不成立では行列を作らず時間・領域 $O(N+M)$。 C++20、AVX2 不要です。

オイラー閉路の存在を検査して、BEST 定理で最後に使う出辺の木と、それ以外の出辺の順序を数える。

```cpp
#include "daily/graph/DirectedEulerCircuitCount.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<998244353>;
    const std::vector<std::pair<int,int>> e{ {0, 0}, {0, 0}, {0, 0} };
    const auto x = count_directed_euler_circuits<F>(1, e);
    assert(x.exists && x.cyclic == F(2) && x.by_start[0] == F(6));
}
```
