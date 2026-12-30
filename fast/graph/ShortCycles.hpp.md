---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/short_cycles.cpp
    title: tests/short_cycles.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-c4.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-c4.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
    title: verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/ShortCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ShortCycles.hpp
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
    \ {\n        return evaluate<true>(vertex,edge);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ShortCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/ShortCycles.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    // Vertex-simple undirected cycles; different parallel input edges are\n// different\
    \ choices. F is a commutative semiring with F(0), + and *.\ntemplate<class F>\n\
    class ShortCycles {\npublic:\n    struct Profile {\n        F total;\n       \
    \ // Partial derivatives, not contributions multiplied by own weight.\n      \
    \  std::vector<F> vertex, edge;\n    };\nprivate:\n    struct Arc { int to, id;\
    \ };\n    int n_, unique_ = 0;\n    std::vector<int> group_, rank_;\n    std::vector<std::vector<Arc>>\
    \ adj_;\n\n    template<bool four>\n    Profile evaluate(const std::vector<F>&\
    \ x, const std::vector<F>& w) const {\n        if (x.size() != adj_.size() ||\
    \ w.size() != group_.size())\n            throw std::invalid_argument(\"cycle\
    \ weight count\");\n        std::vector<F> y(unique_,F(0)), g(unique_,F(0)), h(n_,F(0));\n\
    \        for (std::size_t i = 0; i < group_.size(); ++i) {\n            int j\
    \ = group_[i];\n            if (j >= 0) y[j] = y[j] + w[i];\n        }\n     \
    \   std::vector<int> mark(n_,INT_MIN);\n        std::vector<int> direct(four ?\
    \ 0 : n_);\n        std::vector<F> sums(four ? n_ : 0,F(0));\n        F total(0);\n\
    \        for (int a = 0; a < n_; ++a) {\n            // a is the unique maximum\
    \ in degree order.\n            int lower = 0;\n            for (auto [b,i] :\
    \ adj_[a]) {\n                if (rank_[b] >= rank_[a]) break;\n             \
    \   ++lower;\n                if constexpr (!four) { mark[b] = a; direct[b] =\
    \ i; }\n            }\n            if (lower < 2) continue;\n            for (int\
    \ pass = 0; pass < (four ? 2 : 1); ++pass) {\n                int stamp = pass\
    \ ? -a-1 : a;\n                for (int t = 0; t < lower; ++t) {\n           \
    \         auto [b,i] = adj_[a][pass ? lower-1-t : t];\n                    F via\
    \ = x[b]*y[i];\n                    F leave(0);\n                    for (auto\
    \ [c,j] : adj_[b]) {\n                        if (rank_[c] >= (four ? rank_[a]\
    \ : rank_[b])) break;\n                        if constexpr (four) {\n       \
    \                     // Sums of earlier a-d-c wedges excluding both\n       \
    \                     // endpoints. Reverse order supplies the other side.\n \
    \                           F path = via*y[j];\n                            if\
    \ (mark[c] != stamp) {\n                                mark[c] = stamp;\n   \
    \                             sums[c] = path;\n                              \
    \  continue;\n                            }\n                            F rest\
    \ = x[a]*x[c]*sums[c];\n                            leave = leave + rest*y[j];\n\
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
    \ {\n        return evaluate<true>(vertex,edge);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/ShortCycles.hpp
  requiredBy:
  - tests/short_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-counting-c4.test.cpp
  - verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
documentation_of: fast/graph/ShortCycles.hpp
layout: document
title: "\u4E09\u89D2\u5F62\u30FB\u56DB\u89D2\u5F62\u306E\u8FBA\u91CD\u307F\u7A4D\u548C\
  \u3068\u8FBA\u3054\u3068\u306E\u5BC4\u4E0E"
---

無向多重グラフの頂点単純な 3・4 閉路について、頂点重みと辺重みの積を全閉路で足す。各頂点・各辺の重みを変更した場合の線形係数も、同時に得られる。

## API

`eez::fast::ShortCycles<F>(n,edges)`。頂点は 0-index、辺は入力順。ループは無視されるが辺 ID は残る。平行な辺は ID ごとに別の閉路選択肢。ただし同じ頂点を二度通る閉路は数えず、始点や周回方向を変えただけでは重複して数えない。

- `triangles(vertex,edge)`, `quadrangles(vertex,edge)`: 長さ $$n,m$$ の重みを受け取り `Profile{total,vertex,edge}` を返す。トポロジーを固定して重みを変えて再利用可能。
- `total` は各閉路に現れる全重みの積の総和。返却 `vertex[v]` と `edge[e]` は、対象を含む閉路で**対象自身の重みだけを除いた**積の総和（形式微分）。入力重みが 0 でもこの係数は非零になり得る。ループの係数は 0。平行辺の係数は同じでも、入力辺ごとに返す。
- $$F$$ は可換半環で `F(0)`、加算、乗算が必要。引き算、除算、2 の逆元、ゼロ判定は不要。固定幅整数を使うときは全中間値が収まること。負の頂点数、重み配列長の不一致、不正な端点および辺数 $$>\texttt{INT_MAX}$$ は例外。

```cpp
#include "fast/graph/ShortCycles.hpp"
#include <cassert>
int main(){
    eez::fast::ShortCycles<long long> s(3, { {0,1},{1,2},{2,0},{0,1} });
    auto t=s.triangles({0,1,1},{2,3,5,7});
    assert(t.total==0 && t.vertex[0]==135 && t.edge[0]==0);
    auto u=s.triangles({1,1,1},{2,3,5,7});
    assert(u.total==135 && u.edge[0]==15 && u.edge[3]==15);
}
```

## 仕組みと計算量

平行辺の重みを端点対ごとに足す。単純閉路は同じ端点対を一回しか使わず、展開すると元の平行辺 ID の全選択に対応する。そのため、端点対の感度を各 ID へ複製してよい。

単純化したグラフを次数と ID の順で並べ、各閉路を最大頂点 $$a$$ に帰属させる。三角形は残り二点の大小順も固定する。四角形では $$a$$ と対向する $$c$$ を結ぶ長さ 2 のくさび $$a-b-c$$ を走査する。$$c$$ ごとに前に現れたくさび重みの和を保持し、現在のくさびと掛けると中間頂点が相異なる全組が一度ずつ得られる。二つの端点の感度は前向き走査だけで、枝と中間頂点の感度は逆向き走査も補う。自身の重みで総積を割るのではなく、必要な因子を最初から除いて掛けるので零や標数 2 でも正しい。

頂点 $$n$$、入力辺 $$m$$、ループ・平行辺を除いた辺 $$M$$、単純次数 $$d(u)$$。構築 $$O(n\log n+m\log m)$$、メモリ $$O(n+m)$$。三角形・四角形の各問い合わせは $$O(n+m+\sum_{\{u,v\}}\min(d(u),d(v)))$$ 時間、$$O(n+m)$$ 空間。次数の大小で辺を向け、最大頂点から低い隣接点の隣接リストを走査する費用がこの和で抑えられ、$$O(n+m+M\sqrt{M})$$ が上界。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。完全グラフ 80 頂点で索引構築 0.314 ms、三角形 1.53 ms（直接列挙 3.20 ms）、四角形 4.76 ms（直接 241 ms）。完全グラフ 500 頂点では三角形 0.435 秒、四角形 1.375 秒、約 7.3 MiB、全感度は閉形式と一致。5 頂点の乱数多重グラフ×3,000 は構築込み 3.10 ms 対直接 2.59 ms で、直接列挙が有利。20 万頂点の星では全出力 0、各問い合わせ約 5 ms。四角形 2,000 個・辺ごとに 30 本の平行辺では四角形 1.31 ms、ID ごとの感度まで閉形式と一致。標数 2・零重みも独立に照合した。

[Library Checker: Enumerate Triangles](https://judge.yosupo.jp/problem/enumerate_triangles) の 17 ケースと [Counting C4](https://judge.yosupo.jp/problem/counting_c4) の 29 ケースをローカル照合。三角形は頂点重み付き総和、四角形は重み 1 の辺別個数のみ。一般の係数・感度は、独立な2,550例を含む小規模全列挙で照合した。

Counting C4 の公開制限は 10 秒。このアダプターだけは、計算を符号なし 64 bit の剰余環で行う。辺を一つ固定したとき、残りの三辺を選ぶと閉路は高々一つなので、出力する辺別個数は高々 C(299999,3) = 4,499,910,000,549,999 < 2^53（公式上限 $$m\le300000$$）。したがって 64 bit で得た剰余がそのまま厳密な出力になる。出力しない総和などが折り返しても、この辺別係数には影響しない。一般の重みや別の出力に対する 64 bit の保証ではない。

最終の 64 bit アダプターで全 29 ケースが出力ハッシュおよびチェッカーに通り、最大実時間は `max_near_k_simple_03` の 1.519 秒。同じケースの 10 秒打ち切り・512 MiB 制限の独立測定は 1.372／1.478／1.694 秒、約 21 MiB。旧 128 bit 版は全件再生で最長 8.588 秒、同ケース単独で 5.675 秒だった。いずれもローカル結果であり、公式への提出・AC を示すものではない。
