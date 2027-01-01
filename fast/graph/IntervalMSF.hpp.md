---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_dynamic_spanning_forest.cpp
    title: benchmarks/offline_dynamic_spanning_forest.cpp
  - icon: ':warning:'
    path: fast/graph/OfflineDynamicSpanningForest.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u91CD\u307F\u5909\u66F4\
      \u3092\u307E\u3068\u3081\u3066\u51E6\u7406\u3059\u308B\u6700\u5C0F\u5168\u57DF\
      \u68EE"
  - icon: ':warning:'
    path: tests/interval_msf.cpp
    title: tests/interval_msf.cpp
  - icon: ':warning:'
    path: tests/offline_dynamic_spanning_forest.cpp
    title: tests/offline_dynamic_spanning_forest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
    title: verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalMSF.hpp
  bundledCode: "#line 2 \"fast/graph/IntervalMSF.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::interval_msf\
    \ {\nstruct Edge { int u, v; long long weight; int l, r; };\nstruct Snapshot {\
    \ __int128_t weight; int components; };\nstruct Result {\n    std::vector<Snapshot>\
    \ at;\n    std::vector<std::vector<std::pair<int,int>>> active; // selected, not\
    \ merely present\n};\n\nnamespace detail {\nstruct Dsu {\n    std::vector<int>\
    \ p;\n    explicit Dsu(int n) : p(n,-1) {}\n    int root(int v) {\n        int\
    \ a = v;\n        while (p[a] >= 0) a = p[a];\n        while (v != a) {\n    \
    \        int u = p[v];\n            p[v] = a;\n            v = u;\n        }\n\
    \        return a;\n    }\n    bool join(int u,int v) {\n        u = root(u);\n\
    \        v = root(v);\n        if (u == v) return false;\n        if (p[u] > p[v])\
    \ std::swap(u,v);\n        p[u] += p[v];\n        p[v] = u;\n        return true;\n\
    \    }\n};\nstruct Candidate { int u, v, id, l, r; };\n} // namespace detail\n\
    \n// Offline Kruskal for every integer time 0..times-1. Ties use input order.\n\
    inline Result solve(int n,int times,const std::vector<Edge>& edges) {\n    if\
    \ (n < 0 || times < 0) throw std::invalid_argument(\"negative size\");\n    if\
    \ (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many edges\");\n    using Candidates = std::vector<detail::Candidate>;\n\
    \    Candidates all;\n    std::vector<int> events;\n    all.reserve(edges.size());\n\
    \    events.reserve(2*edges.size());\n    for (int i = 0; i < int(edges.size());\
    \ ++i) {\n        auto [u,v,w,l,r] = edges[i];\n        if (u < 0 || v < 0 ||\
    \ u >= n || v >= n) throw std::out_of_range(\"vertex index\");\n        if (l\
    \ < 0 || l > r || r > times) throw std::out_of_range(\"invalid interval\");\n\
    \        if (u == v || l == r) continue;\n        all.push_back({u,v,i,l,r});\n\
    \        if (l > 0) events.push_back(l);\n        if (r < times) events.push_back(r);\n\
    \    }\n    std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b) {\n\
    \        long long x = edges[a.id].weight, y = edges[b.id].weight;\n        return\
    \ x != y ? x < y : a.id < b.id;\n    });\n    std::sort(events.begin(),events.end());\n\
    \    detail::Dsu fixed(n), worst(n), contracted(n);\n    Result out;\n    out.at.resize(times);\n\
    \    out.active.resize(edges.size());\n    using It = std::vector<int>::const_iterator;\n\
    \    auto rec = [&](auto&& self,int l,int r,It first,It last,Candidates list,Snapshot\
    \ base)->void {\n        // Reinitialize touched endpoints only. No ancestor uses\
    \ these DSUs\n        // after descent: each child already receives contracted\
    \ coordinates.\n        for (const auto& e : list) {\n            fixed.p[e.u]\
    \ = fixed.p[e.v] = -1;\n            worst.p[e.u] = worst.p[e.v] = -1;\n      \
    \      contracted.p[e.u] = contracted.p[e.v] = -1;\n        }\n        for (const\
    \ auto& e : list) if (e.l > l || e.r < r) worst.join(e.u,e.v);\n        std::size_t\
    \ keep = 0;\n        for (const auto& e : list) {\n            if (e.l > l ||\
    \ e.r < r) {\n                list[keep++] = e;\n                continue;\n \
    \           }\n            // A fixed edge rejected even in the absence of partial\
    \ edges\n            // never wins. An edge accepted with ALL partial edges first\n\
    \            // must win at every time in this interval.\n            if (!fixed.join(e.u,e.v))\
    \ continue;\n            if (!worst.join(e.u,e.v)) {\n                list[keep++]\
    \ = e;\n                continue;\n            }\n            contracted.join(e.u,e.v);\n\
    \            --base.components;\n            base.weight += edges[e.id].weight;\n\
    \            auto& runs = out.active[e.id];\n            if (!runs.empty() &&\
    \ runs.back().second == l) runs.back().second = r;\n            else runs.emplace_back(l,r);\n\
    \        }\n        if (!keep) {\n            std::fill(out.at.begin()+l,out.at.begin()+r,base);\n\
    \            return;\n        }\n\n        // Split by endpoint multiplicity,\
    \ not by elapsed time. There are\n        // <=2 retained candidates per interior\
    \ endpoint, so even with a\n        // highly skewed timeline outstanding siblings\
    \ occupy linear space.\n        It mid = first+(last-first)/2;\n        const\
    \ int t = *mid;\n        It a = std::lower_bound(first,mid,t), b = std::upper_bound(mid,last,t);\n\
    \        Candidates left,right;\n        left.reserve(keep);\n        right.reserve(keep);\n\
    \        for (std::size_t i = 0; i < keep; ++i) {\n            auto e = list[i];\n\
    \            e.u = contracted.root(e.u);\n            e.v = contracted.root(e.v);\n\
    \            if (e.u == e.v) continue;\n            if (e.l < t) left.push_back(e);\n\
    \            if (e.r > t) right.push_back(e);\n        }\n        Candidates().swap(list);\n\
    \        self(self,l,t,first,a,std::move(left),base);\n        self(self,t,r,b,last,std::move(right),base);\n\
    \    };\n    rec(rec,0,times,events.begin(),events.end(),std::move(all),Snapshot{0,n});\n\
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalMSF.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::interval_msf\
    \ {\nstruct Edge { int u, v; long long weight; int l, r; };\nstruct Snapshot {\
    \ __int128_t weight; int components; };\nstruct Result {\n    std::vector<Snapshot>\
    \ at;\n    std::vector<std::vector<std::pair<int,int>>> active; // selected, not\
    \ merely present\n};\n\nnamespace detail {\nstruct Dsu {\n    std::vector<int>\
    \ p;\n    explicit Dsu(int n) : p(n,-1) {}\n    int root(int v) {\n        int\
    \ a = v;\n        while (p[a] >= 0) a = p[a];\n        while (v != a) {\n    \
    \        int u = p[v];\n            p[v] = a;\n            v = u;\n        }\n\
    \        return a;\n    }\n    bool join(int u,int v) {\n        u = root(u);\n\
    \        v = root(v);\n        if (u == v) return false;\n        if (p[u] > p[v])\
    \ std::swap(u,v);\n        p[u] += p[v];\n        p[v] = u;\n        return true;\n\
    \    }\n};\nstruct Candidate { int u, v, id, l, r; };\n} // namespace detail\n\
    \n// Offline Kruskal for every integer time 0..times-1. Ties use input order.\n\
    inline Result solve(int n,int times,const std::vector<Edge>& edges) {\n    if\
    \ (n < 0 || times < 0) throw std::invalid_argument(\"negative size\");\n    if\
    \ (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many edges\");\n    using Candidates = std::vector<detail::Candidate>;\n\
    \    Candidates all;\n    std::vector<int> events;\n    all.reserve(edges.size());\n\
    \    events.reserve(2*edges.size());\n    for (int i = 0; i < int(edges.size());\
    \ ++i) {\n        auto [u,v,w,l,r] = edges[i];\n        if (u < 0 || v < 0 ||\
    \ u >= n || v >= n) throw std::out_of_range(\"vertex index\");\n        if (l\
    \ < 0 || l > r || r > times) throw std::out_of_range(\"invalid interval\");\n\
    \        if (u == v || l == r) continue;\n        all.push_back({u,v,i,l,r});\n\
    \        if (l > 0) events.push_back(l);\n        if (r < times) events.push_back(r);\n\
    \    }\n    std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b) {\n\
    \        long long x = edges[a.id].weight, y = edges[b.id].weight;\n        return\
    \ x != y ? x < y : a.id < b.id;\n    });\n    std::sort(events.begin(),events.end());\n\
    \    detail::Dsu fixed(n), worst(n), contracted(n);\n    Result out;\n    out.at.resize(times);\n\
    \    out.active.resize(edges.size());\n    using It = std::vector<int>::const_iterator;\n\
    \    auto rec = [&](auto&& self,int l,int r,It first,It last,Candidates list,Snapshot\
    \ base)->void {\n        // Reinitialize touched endpoints only. No ancestor uses\
    \ these DSUs\n        // after descent: each child already receives contracted\
    \ coordinates.\n        for (const auto& e : list) {\n            fixed.p[e.u]\
    \ = fixed.p[e.v] = -1;\n            worst.p[e.u] = worst.p[e.v] = -1;\n      \
    \      contracted.p[e.u] = contracted.p[e.v] = -1;\n        }\n        for (const\
    \ auto& e : list) if (e.l > l || e.r < r) worst.join(e.u,e.v);\n        std::size_t\
    \ keep = 0;\n        for (const auto& e : list) {\n            if (e.l > l ||\
    \ e.r < r) {\n                list[keep++] = e;\n                continue;\n \
    \           }\n            // A fixed edge rejected even in the absence of partial\
    \ edges\n            // never wins. An edge accepted with ALL partial edges first\n\
    \            // must win at every time in this interval.\n            if (!fixed.join(e.u,e.v))\
    \ continue;\n            if (!worst.join(e.u,e.v)) {\n                list[keep++]\
    \ = e;\n                continue;\n            }\n            contracted.join(e.u,e.v);\n\
    \            --base.components;\n            base.weight += edges[e.id].weight;\n\
    \            auto& runs = out.active[e.id];\n            if (!runs.empty() &&\
    \ runs.back().second == l) runs.back().second = r;\n            else runs.emplace_back(l,r);\n\
    \        }\n        if (!keep) {\n            std::fill(out.at.begin()+l,out.at.begin()+r,base);\n\
    \            return;\n        }\n\n        // Split by endpoint multiplicity,\
    \ not by elapsed time. There are\n        // <=2 retained candidates per interior\
    \ endpoint, so even with a\n        // highly skewed timeline outstanding siblings\
    \ occupy linear space.\n        It mid = first+(last-first)/2;\n        const\
    \ int t = *mid;\n        It a = std::lower_bound(first,mid,t), b = std::upper_bound(mid,last,t);\n\
    \        Candidates left,right;\n        left.reserve(keep);\n        right.reserve(keep);\n\
    \        for (std::size_t i = 0; i < keep; ++i) {\n            auto e = list[i];\n\
    \            e.u = contracted.root(e.u);\n            e.v = contracted.root(e.v);\n\
    \            if (e.u == e.v) continue;\n            if (e.l < t) left.push_back(e);\n\
    \            if (e.r > t) right.push_back(e);\n        }\n        Candidates().swap(list);\n\
    \        self(self,l,t,first,a,std::move(left),base);\n        self(self,t,r,b,last,std::move(right),base);\n\
    \    };\n    rec(rec,0,times,events.begin(),events.end(),std::move(all),Snapshot{0,n});\n\
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/IntervalMSF.hpp
  requiredBy:
  - tests/offline_dynamic_spanning_forest.cpp
  - tests/interval_msf.cpp
  - benchmarks/offline_dynamic_spanning_forest.cpp
  - fast/graph/OfflineDynamicSpanningForest.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
documentation_of: fast/graph/IntervalMSF.hpp
layout: document
title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6700\u5C0F\u5168\u57DF\u68EE\
  \uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\u52D5\u7684 MST\uFF09"
---

各辺の生存区間が先に分かっている無向グラフに対し、
全時刻の最小全域森の重み・連結成分数に加え、
各辺が実際に最小全域森に選ばれる時刻区間も計算する。
追加・削除をオンラインで処理する構造ではない。
同じ辺が何度も生存する場合、各区間を別の辺IDとして入力する。

## API

`#include "fast/graph/IntervalMSF.hpp"`、名前空間 `eez::fast::interval_msf`。

- `solve(int n, int times, const std::vector<Edge>& edges)`:
  頂点は `[0,n)`、時刻は `[0,times)`。辺は入力位置をIDとする。
  `Edge{u,v,weight,l,r}` は符号付き64ビット重みを持ち、半開区間
  `[l,r)` に存在する。 `0 <= l <= r <= times`。
  平行辺・負の重みを許す。自己ループと空区間は選ばれない。
- `Result::at[t]` は `Snapshot{weight, components}`。重みは
  `__int128_t` による正確な合計。成分数には孤立点を含む。
  選ぶのは最大 `n-1` 本（空グラフは0本）なので、符号付き64ビットの重みの合計の絶対値は `2^94` 未満。
- `Result::active[id]` は入力上の生存区間ではなく、森に選ばれた時刻の
  最大半開区間を、昇順で並べた `std::vector<std::pair<int,int>>`。
  隣接区間は結合済み。各時刻で `(weight, id)` の昇順の
  Kruskal と同じ選択を返すので、同重みでも再現可能。
- 負の頂点数・時刻数は `std::invalid_argument`、頂点や区間の範囲外は
  `std::out_of_range`、入力辺数が `INT_MAX` を超えると
  `std::length_error`。時刻数0ではスナップショットは空。

```cpp
#include "fast/graph/IntervalMSF.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::fast::interval_msf;
    const std::vector<Edge> e{ {0,1,3,0,3}, {0,2,1,1,2}, {1,2,1,1,2} };
    const auto a = solve(3,3,e);
    assert(a.at[0].weight == 3 && a.at[0].components == 2);
    assert(a.at[1].weight == 2 && a.at[1].components == 1);
    const std::vector<std::pair<int,int>> spans{ {0,1}, {2,3} };
    assert(a.active[0] == spans); // 生存し続けるが、中間では選ばれない。
}
```

## 絞り込みの根拠

時刻の部分区間に対し、その全域で生存する辺を固定辺、それ以外の候補を部分辺とする。
固定辺だけを Kruskal 順で走査した場合でも捨てられる辺は、
部分辺が追加されても選ばれない（先行辺による連結性は弱くならない）。
逆に全ての部分辺を先に入れ、それから固定辺を元の順に走査しても選ばれる辺は、
どの時刻でも選ばれる。実際の先行辺集合はこの厳しい走査での先行辺集合の部分集合だからである。
前者を捨て、後者を確定・縮約してから左右の区間へ進む。
各時刻で必ず含まれる森を縮約しても、残りの辺に対する Kruskal の
最小解（同順位ならID順）は保存される。厳密な `(weight,id)` 順での
Kruskal 解は一意な辞書順最適の森であり、縮約後にもっと良い森があれば、
確定辺を戻すことで元のグラフでもより良い森が得られるためである。

分割には時刻の中点ではなく、区間内部にある生存端点を**重複込み**で数えた中央値を使う。
部分辺は内部端点を少なくとも一つ持つ。また、固定辺だけの走査と
「部分辺を先に入れる」走査で採否が変わる固定辺数は部分辺数以下
（先に結合した部分辺が固定辺を高々その階数分だけ押し出す）。
従って削減後の候補数はその区間の内部端点数の定数倍。
分割後も各子で内部端点数が半分以下なので、深さは `O(log m)`、
同時に残る兄弟区間のバッファ容量の和も線形に収まる。

## 計算量と実測

頂点数 `n`、時刻数 `T`、辺数 `m` とすると、
時間 `O(n+T+m log m α(n))`、空間 `O(n+T+m)`。
同時刻の変更を一辺ずつ適用すると、一辺の有効化・無効化で
決定的な最小全域森は高々1辺の追加・削除、または1交換だけ変わる。
したがって、全辺について出力する選択区間の個数も合計 `O(m)`。

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、各3シードの中央値。
全スナップショットと選択区間を、辺を一度だけ全体ソートし、
生存集合が変わった時刻にだけ再実行する素直な Kruskal と比較した。

| 入力（頂点、時刻、辺） | 本実装 | 再実行 |
| --- | ---: | ---: |
| 3,000 / 2,000 / 30,000、全辺が全期間生存 | 3.29 ms | 2.74 ms |
| 同サイズ、90%が全期間で残りの端点は冒頭31時刻に集中 | 6.60 ms | 6.21 ms |
| 同サイズ、ランダムな区間 | 60.2 ms | 266 ms |
| 6,000 / 2,000 / 16,000、長さ1〜5の短い区間 | 7.59 ms | 39.4 ms |
| 10,000 / 1 / 100,000、1時刻のみ | 14.5 ms | 11.3 ms |

生存集合の変化が少なければ単純な再実行の方が良い場合もある。
短い区間では生存辺だけの列を別管理する単純法も候補になる。
Library Checker の `incremental_minimum_spanning_forest` は
全ての削除時刻を末尾にする特殊化。公式生成17ケースをローカルで照合した。
任意区間と各辺の選択区間は別途全列挙で確認し、オンライン提出は行っていない。
