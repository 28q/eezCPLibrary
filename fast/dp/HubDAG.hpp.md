---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/hub_dag.cpp
    title: tests/hub_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/HubDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HubDAG.hpp
  bundledCode: "#line 2 \"fast/dp/HubDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/HubDAG.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n// Path sums in\
    \ a fixed forward DAG with updates touching a designated set of hubs.\n// Products\
    \ are ordered along the path. No commutativity of mul or division.\ntemplate<class\
    \ Ring>\nclass HubDAG {\npublic:\n    using T = typename Ring::value_type;\n \
    \   struct Edge { int from, to; T weight; };\n\nprivate:\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use an integer or wrapper for GF(2)\");\n    using V = std::vector<T>;\n\
    \    using M = std::vector<V>;\n    Ring op;\n    T zero, one;\n    int n, f,\
    \ k;\n    std::vector<int> hub, fixed;\n    M p, pt, in, out, enter, leave, direct,\
    \ transfer;\n\n    void check(int v) const {\n        if (v < 0 || v >= n) throw\
    \ std::out_of_range(\"HubDAG: vertex\");\n    }\n    int center(int v) const {\n\
    \        check(v);\n        if (hub[v] < 0) throw std::invalid_argument(\"HubDAG:\
    \ not a hub\");\n        return hub[v];\n    }\n    void accum(T& z, const T&\
    \ a, const T& b) const {\n        z = op.add(z, op.mul(a, b));\n    }\n\npublic:\n\
    \    // Only edges between non-hubs are passed in the constructor.\n    // Repeated\
    \ edges add their weights. Other edges are initially absent.\n    HubDAG(int vertices,\
    \ std::vector<int> hubs, const std::vector<Edge>& backbone, Ring policy)\n   \
    \     : op(std::move(policy)), zero(op.zero()), one(op.one()), n(vertices), f(0),\
    \ k(0) {\n        if (n < 0 || hubs.size() > std::size_t(n)) throw std::invalid_argument(\"\
    HubDAG: dimensions\");\n        hub.assign(n,-1);\n        fixed.assign(n,-1);\n\
    \        std::sort(hubs.begin(), hubs.end());\n        for (int v : hubs) {\n\
    \            check(v);\n            if (hub[v] >= 0) throw std::invalid_argument(\"\
    HubDAG: duplicate hub\");\n            hub[v] = k++;\n        }\n        for (int\
    \ i = 0; i < n; ++i) if (hub[i] < 0) fixed[i] = f++;\n        std::vector<std::vector<std::pair<int,T>>>\
    \ next(f);\n        for (const auto& e : backbone) {\n            check(e.from);\n\
    \            check(e.to);\n            if (e.from >= e.to || hub[e.from] >= 0\
    \ || hub[e.to] >= 0)\n                throw std::invalid_argument(\"HubDAG: invalid\
    \ fixed edge\");\n            next[fixed[e.from]].emplace_back(fixed[e.to], e.weight);\n\
    \        }\n        // P: path sums without any hub. Store both triangular orientations\n\
    \        // to stream a whole row or column during a single edge assignment.\n\
    \        p.resize(f);\n        pt.resize(f);\n        for (int a = f; a-- > 0;)\
    \ {\n            p[a].assign(f - a, zero);\n            p[a][0] = one;\n     \
    \       for (const auto& [b,w] : next[a])\n                for (int t = b; t <\
    \ f; ++t) accum(p[a][t-a], w, p[b][t-b]);\n            pt[a].assign(a+1, zero);\n\
    \            for (int b = a; b < f; ++b) pt[b][a] = p[a][b-a];\n        }\n  \
    \      if (k) {\n            in = out = enter = leave = M(k,V(f,zero));\n    \
    \        direct = transfer = M(k,V(k,zero));\n        }\n    }\n\n    // For fixed->hub\
    \ edges V and hub->fixed edges U, maintain\n    // enter=P*V, leave=U*P and transfer=direct+U*P*V.\n\
    \    void set_edge(int u, int v, T weight) {\n        check(u);\n        check(v);\n\
    \        const int a = hub[u], b = hub[v];\n        if (u >= v || (a < 0 && b\
    \ < 0)) throw std::invalid_argument(\"HubDAG: immutable or backward edge\");\n\
    \        if (a < 0) {\n            const int i = fixed[u];\n            const\
    \ T delta = op.sub(weight, in[b][i]);\n            in[b][i] = std::move(weight);\n\
    \            for (int t = 0; t <= i; ++t) accum(enter[b][t], pt[i][t], delta);\n\
    \            for (int h = 0; h < b; ++h) accum(transfer[h][b], leave[h][i], delta);\n\
    \        } else if (b < 0) {\n            const int i = fixed[v];\n          \
    \  const T delta = op.sub(weight, out[a][i]);\n            out[a][i] = std::move(weight);\n\
    \            for (int t = i; t < f; ++t) accum(leave[a][t], delta, p[i][t-i]);\n\
    \            for (int h = a+1; h < k; ++h) accum(transfer[a][h], delta, enter[h][i]);\n\
    \        } else {\n            transfer[a][b] = op.add(transfer[a][b], op.sub(weight,\
    \ direct[a][b]));\n            direct[a][b] = std::move(weight);\n        }\n\
    \    }\n    void erase_edge(int u, int v) { set_edge(u,v,zero); }\n    void clear_in(int\
    \ v) {\n        const int i = center(v);\n        std::fill(in[i].begin(),in[i].end(),zero);\n\
    \        std::fill(enter[i].begin(),enter[i].end(),zero);\n        for (int a=0;\
    \ a<i; ++a) direct[a][i] = transfer[a][i] = zero;\n    }\n    void clear_out(int\
    \ v) {\n        const int i = center(v);\n        std::fill(out[i].begin(),out[i].end(),zero);\n\
    \        std::fill(leave[i].begin(),leave[i].end(),zero);\n        std::fill(direct[i].begin(),direct[i].end(),zero);\n\
    \        std::fill(transfer[i].begin(),transfer[i].end(),zero);\n    }\n    void\
    \ clear_incident(int v) { clear_in(v); clear_out(v); }\n\n    T path(int u, int\
    \ v) const {\n        check(u);\n        check(v);\n        if (u >= v) return\
    \ u == v ? one : zero;\n        const int a = hub[u], b = hub[v], i = fixed[u],\
    \ j = fixed[v];\n        T ans = a < 0 && b < 0 ? p[i][j-i] : zero;\n        V\
    \ dp(k,zero);\n        if (a >= 0) dp[a] = one;\n        else for (int h=0; h<k;\
    \ ++h) dp[h] = enter[h][i];\n        for (int h=0; h<k; ++h) {\n            if\
    \ (h == b) return dp[h];\n            if (b < 0) accum(ans,dp[h],leave[h][j]);\n\
    \            for (int t=h+1; t<k; ++t) accum(dp[t],dp[h],transfer[h][t]);\n  \
    \      }\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HubDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/HubDAG.hpp.html\n#include <algorithm>\n\
    #include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// Path sums in a fixed forward DAG\
    \ with updates touching a designated set of hubs.\n// Products are ordered along\
    \ the path. No commutativity of mul or division.\ntemplate<class Ring>\nclass\
    \ HubDAG {\npublic:\n    using T = typename Ring::value_type;\n    struct Edge\
    \ { int from, to; T weight; };\n\nprivate:\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use an integer or wrapper for GF(2)\");\n    using V = std::vector<T>;\n\
    \    using M = std::vector<V>;\n    Ring op;\n    T zero, one;\n    int n, f,\
    \ k;\n    std::vector<int> hub, fixed;\n    M p, pt, in, out, enter, leave, direct,\
    \ transfer;\n\n    void check(int v) const {\n        if (v < 0 || v >= n) throw\
    \ std::out_of_range(\"HubDAG: vertex\");\n    }\n    int center(int v) const {\n\
    \        check(v);\n        if (hub[v] < 0) throw std::invalid_argument(\"HubDAG:\
    \ not a hub\");\n        return hub[v];\n    }\n    void accum(T& z, const T&\
    \ a, const T& b) const {\n        z = op.add(z, op.mul(a, b));\n    }\n\npublic:\n\
    \    // Only edges between non-hubs are passed in the constructor.\n    // Repeated\
    \ edges add their weights. Other edges are initially absent.\n    HubDAG(int vertices,\
    \ std::vector<int> hubs, const std::vector<Edge>& backbone, Ring policy)\n   \
    \     : op(std::move(policy)), zero(op.zero()), one(op.one()), n(vertices), f(0),\
    \ k(0) {\n        if (n < 0 || hubs.size() > std::size_t(n)) throw std::invalid_argument(\"\
    HubDAG: dimensions\");\n        hub.assign(n,-1);\n        fixed.assign(n,-1);\n\
    \        std::sort(hubs.begin(), hubs.end());\n        for (int v : hubs) {\n\
    \            check(v);\n            if (hub[v] >= 0) throw std::invalid_argument(\"\
    HubDAG: duplicate hub\");\n            hub[v] = k++;\n        }\n        for (int\
    \ i = 0; i < n; ++i) if (hub[i] < 0) fixed[i] = f++;\n        std::vector<std::vector<std::pair<int,T>>>\
    \ next(f);\n        for (const auto& e : backbone) {\n            check(e.from);\n\
    \            check(e.to);\n            if (e.from >= e.to || hub[e.from] >= 0\
    \ || hub[e.to] >= 0)\n                throw std::invalid_argument(\"HubDAG: invalid\
    \ fixed edge\");\n            next[fixed[e.from]].emplace_back(fixed[e.to], e.weight);\n\
    \        }\n        // P: path sums without any hub. Store both triangular orientations\n\
    \        // to stream a whole row or column during a single edge assignment.\n\
    \        p.resize(f);\n        pt.resize(f);\n        for (int a = f; a-- > 0;)\
    \ {\n            p[a].assign(f - a, zero);\n            p[a][0] = one;\n     \
    \       for (const auto& [b,w] : next[a])\n                for (int t = b; t <\
    \ f; ++t) accum(p[a][t-a], w, p[b][t-b]);\n            pt[a].assign(a+1, zero);\n\
    \            for (int b = a; b < f; ++b) pt[b][a] = p[a][b-a];\n        }\n  \
    \      if (k) {\n            in = out = enter = leave = M(k,V(f,zero));\n    \
    \        direct = transfer = M(k,V(k,zero));\n        }\n    }\n\n    // For fixed->hub\
    \ edges V and hub->fixed edges U, maintain\n    // enter=P*V, leave=U*P and transfer=direct+U*P*V.\n\
    \    void set_edge(int u, int v, T weight) {\n        check(u);\n        check(v);\n\
    \        const int a = hub[u], b = hub[v];\n        if (u >= v || (a < 0 && b\
    \ < 0)) throw std::invalid_argument(\"HubDAG: immutable or backward edge\");\n\
    \        if (a < 0) {\n            const int i = fixed[u];\n            const\
    \ T delta = op.sub(weight, in[b][i]);\n            in[b][i] = std::move(weight);\n\
    \            for (int t = 0; t <= i; ++t) accum(enter[b][t], pt[i][t], delta);\n\
    \            for (int h = 0; h < b; ++h) accum(transfer[h][b], leave[h][i], delta);\n\
    \        } else if (b < 0) {\n            const int i = fixed[v];\n          \
    \  const T delta = op.sub(weight, out[a][i]);\n            out[a][i] = std::move(weight);\n\
    \            for (int t = i; t < f; ++t) accum(leave[a][t], delta, p[i][t-i]);\n\
    \            for (int h = a+1; h < k; ++h) accum(transfer[a][h], delta, enter[h][i]);\n\
    \        } else {\n            transfer[a][b] = op.add(transfer[a][b], op.sub(weight,\
    \ direct[a][b]));\n            direct[a][b] = std::move(weight);\n        }\n\
    \    }\n    void erase_edge(int u, int v) { set_edge(u,v,zero); }\n    void clear_in(int\
    \ v) {\n        const int i = center(v);\n        std::fill(in[i].begin(),in[i].end(),zero);\n\
    \        std::fill(enter[i].begin(),enter[i].end(),zero);\n        for (int a=0;\
    \ a<i; ++a) direct[a][i] = transfer[a][i] = zero;\n    }\n    void clear_out(int\
    \ v) {\n        const int i = center(v);\n        std::fill(out[i].begin(),out[i].end(),zero);\n\
    \        std::fill(leave[i].begin(),leave[i].end(),zero);\n        std::fill(direct[i].begin(),direct[i].end(),zero);\n\
    \        std::fill(transfer[i].begin(),transfer[i].end(),zero);\n    }\n    void\
    \ clear_incident(int v) { clear_in(v); clear_out(v); }\n\n    T path(int u, int\
    \ v) const {\n        check(u);\n        check(v);\n        if (u >= v) return\
    \ u == v ? one : zero;\n        const int a = hub[u], b = hub[v], i = fixed[u],\
    \ j = fixed[v];\n        T ans = a < 0 && b < 0 ? p[i][j-i] : zero;\n        V\
    \ dp(k,zero);\n        if (a >= 0) dp[a] = one;\n        else for (int h=0; h<k;\
    \ ++h) dp[h] = enter[h][i];\n        for (int h=0; h<k; ++h) {\n            if\
    \ (h == b) return dp[h];\n            if (b < 0) accum(ans,dp[h],leave[h][j]);\n\
    \            for (int t=h+1; t<k; ++t) accum(dp[t],dp[h],transfer[h][t]);\n  \
    \      }\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/HubDAG.hpp
  requiredBy:
  - tests/hub_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/HubDAG.hpp
layout: document
title: "\u30CF\u30D6\u3092\u901A\u308B\u8FBA\u3060\u3051\u66F4\u65B0\u3067\u304D\u308B\
  \ DAG \u306E\u7D4C\u8DEF\u91CD\u307F\u548C"
---

頂点の固定順序、ハブの集合、前向き辺の更新に対して、指定した始点から終点までのパスの重み積和を求める。
各経路の重みは、その辺重みを進行順に掛けた積です。
辺の長さには制限がありませんが、**更新可能なのは、両端の少なくとも一方が
事前指定したハブである辺だけ**です。ハブでない頂点同士の辺は固定します。

経路数、剰余環上の重み付き経路和、行列を辺重みに持つ経路和などに使えます。
差分更新に減算を使うため、最小＋や最大＋などの一般の半環には対応しません。

## API

ヘッダー: `fast/dp/HubDAG.hpp`。名前空間: `eez::fast`。

- `HubDAG<Ring> g(n, hubs, backbone, policy)`:
  頂点は `[0,n)`、`hubs` は重複のない頂点番号の配列です。
  `backbone` は `std::vector<HubDAG<Ring>::Edge>` で、
  `Edge` のフィールドは `from, to, weight` です。
  固定辺は `from < to` かつ両端ともハブでないものだけ指定できます。
  同じ端点の固定辺は重みの和として扱います。ハブを端とする辺は空から始まります。
- `set_edge(u, v, w)`: `u < v` で少なくとも一方がハブである辺の重みを **置換** します。
  同じ端点の可変辺を複数保持しません。加法単位元を設定した辺は経路和に寄与しません。頂点の重みや seed は指定しない（辺の重みだけで計算する）。
- `erase_edge(u, v)`: その可変辺の重みを加法単位元に戻す。もともと存在しなくても操作できる。引数には `set_edge` と同じ端点条件がある。
- `clear_in(h)` / `clear_out(h)` / `clear_incident(h)`:
  ハブ h の入辺・出辺・その両方を一括削除します。
- `path(u, v)`: u から v への全経路の重み和。到達不能・`u > v` は加法単位元、
  `u == v` は空経路の乗法単位元です。

`Ring` は `value_type` と、const で呼べる `zero()`、`one()`、
`add(a,b)`、`sub(a,b)`、`mul(a,b)` を提供してください。
演算結果は値として扱い、引数を変更する副作用や、記憶領域を共有して計算中の既存値を
書き換えるような挙動は不可です。乗法が非可換でも進行順を保ちます。
経路和の最終結果だけでなく、差分や事前計算の途中値も扱う型で表現できる必要があります。
更新中にリング演算や値のコピー・代入が例外を投げないことを前提にします。
`value_type=bool` には対応しません。GF(2) には整数型またはラッパー型を使ってください。

頂点番号が範囲外なら `std::out_of_range`、
負の頂点数、頂点数を超えるハブ指定、重複するハブ、ハブでない点の一括削除、後退辺・固定辺への更新等は
`std::invalid_argument` です。空グラフは構築できます。

## 使用例

固定の経路網に対し、ハブを経由する辺だけを一時追加・停止します。

```cpp
#include "fast/dp/HubDAG.hpp"
#include <cassert>

struct Mod {
    using value_type = int;
    static constexpr int mod = 998244353;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a, int b) const { return (a + b) % mod; }
    int sub(int a, int b) const { return (a - b + mod) % mod; }
    int mul(int a, int b) const { return 1LL * a * b % mod; }
};

int main() {
    using Graph = eez::fast::HubDAG<Mod>;
    const std::vector<Graph::Edge> fixed = { {0, 1, 2}, {1, 3, 3}, {0, 3, 1} };
    Graph graph(5, {2, 4}, fixed, Mod());
    assert(graph.path(0, 3) == 7);
    graph.set_edge(1, 2, 5);
    graph.set_edge(2, 3, 7);
    graph.set_edge(2, 4, 11);
    graph.set_edge(3, 4, 1);
    assert(graph.path(0, 4) == 187);
    graph.clear_out(2);
    assert(graph.path(0, 4) == 7);
}
```

## 仕組みと計算量

非ハブだけを使った静的な経路和を P とします。ハブから非ハブへの重み行列を U、
非ハブからハブを V、ハブ間の直接辺を D とすると、ハブを含まない区間をまとめた
転送は `UP`、`PV`、`D+UPV` に分解できます。P は空経路を含みます。
1 辺の置換は U または V の一点差分であり、非ハブ区間全体を再計算せずに
対応する行・列の寄与を更新できます。クエリではハブの訪問順が頂点番号順になるため、
これらの転送を使ってハブ上の前向き DP を行います。
各経路は実際に通るハブの順序で一意に分かれ、固定区間の経路を二重に数えません。

n を全頂点数、f を非ハブ数、k をハブ数、m を固定辺数とします。
演算回数と、リング要素を単位とした使用量です。

| 操作 | 時間 |
| --- | --- |
| 構築 | $O(k\log(k+1)+fm+n^2)$ |
| 1 辺の置換・削除、ハブの一括削除 | $O(n)$。ハブ同士の1辺だけを編集する場合は $O(1)$ |
| `path` | $k>0$ なら $O(k^2)$ 時間、作業領域 $O(k)$。$k=0$ または `u>=v` なら照会は定数時間 |

保持領域は $O(n^2)$、構築中は $O(n^2+m)$。空グラフの構築は定数時間・空間。
ハブが少なくても n に対して二次の記憶領域が必要なため、大規模グラフの既定解ではありません。

## ローカル計測

固定辺を鎖と無作為な前向き辺で構成し、剰余 998244353 で、
辺の置換 10 万回と経路和の問い合わせ 10 万回を交互に処理しました。
Linux 上の GCC C++20、`-O3 -mno-avx -mno-avx2` での 3 回の中央値です。

| 頂点数 / ハブ数 / 固定辺数 | 更新＋問い合わせ | ピーク RSS |
| --- | ---: | ---: |
| 2,000 / 32 / 12,000 | 約 0.30 秒 | 約 20 MiB |
| 2,000 / 128 / 12,000 | 約 2.00 秒 | 約 21 MiB |
| 4,000 / 32 / 24,000 | 約 0.50 秒 | 約 67 MiB |

最初の条件の同一操作列を、問い合わせごとに前向き DP をやり直す実装と別計測し、
全結果が一致しました。その比較では更新＋問い合わせが約 0.31 秒対約 5.65 秒、
本実装の事前構築は約 0.04 秒でした。実測は入力構造・環の演算コスト・実行環境に依存し、
常に同じ高速化が得られるわけではありません。特に n に対する二次の領域が制約になります。
