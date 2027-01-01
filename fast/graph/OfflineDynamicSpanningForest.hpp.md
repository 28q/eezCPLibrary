---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/IntervalMSF.hpp
    title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6700\u5C0F\u5168\u57DF\
      \u68EE\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\u52D5\u7684 MST\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_dynamic_spanning_forest.cpp
    title: benchmarks/offline_dynamic_spanning_forest.cpp
  - icon: ':warning:'
    path: tests/offline_dynamic_spanning_forest.cpp
    title: tests/offline_dynamic_spanning_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/OfflineDynamicSpanningForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/OfflineDynamicSpanningForest.hpp
  bundledCode: "#line 2 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/OfflineDynamicSpanningForest.hpp.html\n\
    #line 2 \"fast/graph/IntervalMSF.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n\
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
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n#line 7 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\
    \n#include <optional>\n#include <span>\n#line 12 \"fast/graph/OfflineDynamicSpanningForest.hpp\"\
    \n\nnamespace eez::fast {\n\nclass OfflineDynamicSpanningForest {\npublic:\n \
    \   using Weight=std::int64_t;\n    using Total=__int128_t;\n    using Id=std::size_t;\n\
    \    struct Edge { int u,v; std::optional<Weight> weight; };\n    struct Update\
    \ { Id edge; std::optional<Weight> weight; };\n    struct State {\n        Total\
    \ weight=0;\n        int components=0;\n        bool operator==(const State&)\
    \ const=default;\n    };\n    struct Change {\n        std::optional<Id> added,removed;\n\
    \        bool operator==(const Change&) const=default;\n    };\n    struct Trace\
    \ {\n        std::vector<Id> initial_edges;\n        std::vector<Change> changes;\n\
    \        bool operator==(const Trace&) const=default;\n    };\n    struct Result\
    \ {\n        std::vector<State> states;\n        std::optional<Trace> trace;\n\
    \        bool operator==(const Result&) const=default;\n    };\n\n    // Each\
    \ fixed-weight version occupies one lifetime, grouped by logical edge ID\n   \
    \ // so the lifetime engine's ordering agrees with the original-ID tie rule.\n\
    \    static Result solve(int vertices,std::span<const Edge> edges,std::span<const\
    \ Update> updates,\n                        bool include_trace=false) {\n    \
    \    if(vertices<0)throw std::invalid_argument(\"negative dynamic spanning forest\
    \ vertex count\");\n        constexpr Id cap=std::numeric_limits<int>::max();\n\
    \        if(updates.size()>=cap)throw std::length_error(\"dynamic spanning forest\
    \ timeline size\");\n        const int end=static_cast<int>(updates.size()+1);\n\
    \        std::vector<std::optional<Weight>> weights(edges.size());\n        std::vector<Id>\
    \ first(edges.size()+1);\n        for(Id i=0;i<edges.size();++i){\n          \
    \  const auto e=edges[i];\n            if(e.u<0||e.u>=vertices||e.v<0||e.v>=vertices)\n\
    \                throw std::out_of_range(\"dynamic spanning forest edge endpoint\"\
    );\n            if(e.u!=e.v&&e.weight){weights[i]=e.weight;first[i+1]=1;}\n  \
    \      }\n        for(auto u:updates){\n            if(u.edge>=edges.size())throw\
    \ std::out_of_range(\"dynamic spanning forest update edge\");\n            const\
    \ auto e=edges[u.edge];\n            if(e.u==e.v||weights[u.edge]==u.weight)continue;\n\
    \            weights[u.edge]=u.weight;\n            if(u.weight)++first[u.edge+1];\n\
    \        }\n        for(Id i=1;i<first.size();++i){\n            if(first[i]>cap-first[i-1])throw\
    \ std::length_error(\"too many edge weight lifetimes\");\n            first[i]+=first[i-1];\n\
    \        }\n        std::vector<interval_msf::Edge> versions(first.back());\n\
    \        auto next=first;\n        for(Id i=0;i<edges.size();++i){\n         \
    \   const auto e=edges[i];\n            weights[i]=e.u==e.v?std::nullopt:e.weight;\n\
    \            if(weights[i])versions[next[i]++]={e.u,e.v,*e.weight,0,end};\n  \
    \      }\n        for(Id i=0;i<updates.size();++i){\n            const auto u=updates[i];\n\
    \            const auto e=edges[u.edge];\n            auto& old=weights[u.edge];\n\
    \            if(e.u==e.v||old==u.weight)continue;\n            const int t=static_cast<int>(i+1);\n\
    \            if(old)versions[next[u.edge]-1].r=t;\n            old=u.weight;\n\
    \            if(old)versions[next[u.edge]++]={e.u,e.v,*old,t,end};\n        }\n\
    \        const auto raw=interval_msf::solve(vertices,end,versions);\n        Result\
    \ out;\n        out.states.reserve(raw.at.size());\n        for(auto a:raw.at)out.states.push_back({a.weight,a.components});\n\
    \        if(include_trace){\n            out.trace.emplace();\n            out.trace->changes.resize(updates.size());\n\
    \            for(Id e=0;e<edges.size();++e){\n                int l=-1,r=-1;\n\
    \                const auto emit=[&](){\n                    if(l==0)out.trace->initial_edges.push_back(e);\n\
    \                    else if(l>0)out.trace->changes[l-1].added=e;\n          \
    \          if(r>0&&r<end)out.trace->changes[r-1].removed=e;\n                };\n\
    \                for(Id j=first[e];j<first[e+1];++j)for(auto [x,y]:raw.active[j]){\n\
    \                    if(x==r)r=y;\n                    else{emit();l=x;r=y;}\n\
    \                }\n                emit();\n            }\n        }\n      \
    \  return out;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/OfflineDynamicSpanningForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/OfflineDynamicSpanningForest.hpp.html\n\
    #include \"IntervalMSF.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nclass OfflineDynamicSpanningForest\
    \ {\npublic:\n    using Weight=std::int64_t;\n    using Total=__int128_t;\n  \
    \  using Id=std::size_t;\n    struct Edge { int u,v; std::optional<Weight> weight;\
    \ };\n    struct Update { Id edge; std::optional<Weight> weight; };\n    struct\
    \ State {\n        Total weight=0;\n        int components=0;\n        bool operator==(const\
    \ State&) const=default;\n    };\n    struct Change {\n        std::optional<Id>\
    \ added,removed;\n        bool operator==(const Change&) const=default;\n    };\n\
    \    struct Trace {\n        std::vector<Id> initial_edges;\n        std::vector<Change>\
    \ changes;\n        bool operator==(const Trace&) const=default;\n    };\n   \
    \ struct Result {\n        std::vector<State> states;\n        std::optional<Trace>\
    \ trace;\n        bool operator==(const Result&) const=default;\n    };\n\n  \
    \  // Each fixed-weight version occupies one lifetime, grouped by logical edge\
    \ ID\n    // so the lifetime engine's ordering agrees with the original-ID tie\
    \ rule.\n    static Result solve(int vertices,std::span<const Edge> edges,std::span<const\
    \ Update> updates,\n                        bool include_trace=false) {\n    \
    \    if(vertices<0)throw std::invalid_argument(\"negative dynamic spanning forest\
    \ vertex count\");\n        constexpr Id cap=std::numeric_limits<int>::max();\n\
    \        if(updates.size()>=cap)throw std::length_error(\"dynamic spanning forest\
    \ timeline size\");\n        const int end=static_cast<int>(updates.size()+1);\n\
    \        std::vector<std::optional<Weight>> weights(edges.size());\n        std::vector<Id>\
    \ first(edges.size()+1);\n        for(Id i=0;i<edges.size();++i){\n          \
    \  const auto e=edges[i];\n            if(e.u<0||e.u>=vertices||e.v<0||e.v>=vertices)\n\
    \                throw std::out_of_range(\"dynamic spanning forest edge endpoint\"\
    );\n            if(e.u!=e.v&&e.weight){weights[i]=e.weight;first[i+1]=1;}\n  \
    \      }\n        for(auto u:updates){\n            if(u.edge>=edges.size())throw\
    \ std::out_of_range(\"dynamic spanning forest update edge\");\n            const\
    \ auto e=edges[u.edge];\n            if(e.u==e.v||weights[u.edge]==u.weight)continue;\n\
    \            weights[u.edge]=u.weight;\n            if(u.weight)++first[u.edge+1];\n\
    \        }\n        for(Id i=1;i<first.size();++i){\n            if(first[i]>cap-first[i-1])throw\
    \ std::length_error(\"too many edge weight lifetimes\");\n            first[i]+=first[i-1];\n\
    \        }\n        std::vector<interval_msf::Edge> versions(first.back());\n\
    \        auto next=first;\n        for(Id i=0;i<edges.size();++i){\n         \
    \   const auto e=edges[i];\n            weights[i]=e.u==e.v?std::nullopt:e.weight;\n\
    \            if(weights[i])versions[next[i]++]={e.u,e.v,*e.weight,0,end};\n  \
    \      }\n        for(Id i=0;i<updates.size();++i){\n            const auto u=updates[i];\n\
    \            const auto e=edges[u.edge];\n            auto& old=weights[u.edge];\n\
    \            if(e.u==e.v||old==u.weight)continue;\n            const int t=static_cast<int>(i+1);\n\
    \            if(old)versions[next[u.edge]-1].r=t;\n            old=u.weight;\n\
    \            if(old)versions[next[u.edge]++]={e.u,e.v,*old,t,end};\n        }\n\
    \        const auto raw=interval_msf::solve(vertices,end,versions);\n        Result\
    \ out;\n        out.states.reserve(raw.at.size());\n        for(auto a:raw.at)out.states.push_back({a.weight,a.components});\n\
    \        if(include_trace){\n            out.trace.emplace();\n            out.trace->changes.resize(updates.size());\n\
    \            for(Id e=0;e<edges.size();++e){\n                int l=-1,r=-1;\n\
    \                const auto emit=[&](){\n                    if(l==0)out.trace->initial_edges.push_back(e);\n\
    \                    else if(l>0)out.trace->changes[l-1].added=e;\n          \
    \          if(r>0&&r<end)out.trace->changes[r-1].removed=e;\n                };\n\
    \                for(Id j=first[e];j<first[e+1];++j)for(auto [x,y]:raw.active[j]){\n\
    \                    if(x==r)r=y;\n                    else{emit();l=x;r=y;}\n\
    \                }\n                emit();\n            }\n        }\n      \
    \  return out;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - fast/graph/IntervalMSF.hpp
  isVerificationFile: false
  path: fast/graph/OfflineDynamicSpanningForest.hpp
  requiredBy:
  - tests/offline_dynamic_spanning_forest.cpp
  - benchmarks/offline_dynamic_spanning_forest.cpp
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/OfflineDynamicSpanningForest.hpp
layout: document
title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u91CD\u307F\u5909\u66F4\u3092\
  \u307E\u3068\u3081\u3066\u51E6\u7406\u3059\u308B\u6700\u5C0F\u5168\u57DF\u68EE"
---

## 問題

無向グラフの辺と、各辺の有効・無効および重みの変更列が与えられる。変更前と各変更後について、有効辺からなるグラフの最小全域森の重みと連結成分数を求める。必要なら、初期の森に含まれる辺と、その後に出入りした辺も求める。

辺の端点は固定し、変更はすべて先に与える。追加する辺は、最初は無効な辺として登録する。多重辺は入力番号で区別し、自己ループは森には入らない。負の重みも使える。

## API

`eez::fast::OfflineDynamicSpanningForest` を使う。頂点・辺の番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `Edge{u,v,weight}` | 登録辺。初期重みは符号付き64ビットか、無効を表す `std::nullopt`。 |
| `Update{edge,weight}` | 指定辺の重みを置き換える。無効な辺に重みを与えると追加、`std::nullopt` を与えると削除。 |
| `solve(vertices,edges,updates[,include_trace])` | 初期状態とすべての変更後の答えを返す。差分復元は既定で無効。 |
| `result.states[t]` | 最初の $t$ 件の変更を適用した状態。 `weight` は符号付き128ビットの重みの和、`components` は孤立頂点も含む連結成分数。 |
| `result.trace->initial_edges` | 差分復元を有効にしたときの、初期の森に含まれる辺番号。昇順。 |
| `result.trace->changes[i]` | 変更 $i$ で森に `added`、森から `removed` された辺番号。追加・削除それぞれ高々1本。該当しなければ `std::nullopt`。 |

森は常に $(\text{重み},\text{辺番号})$ の昇順で Kruskal 法を実行したものと一致する。森の辺集合が同じでも、採用済みの辺の重みを更新すると答えの重みは変わる。元と同じ重みを設定する変更や、自己ループの変更は森に影響しない。

## 計算量と仕組み

頂点数を $N$、登録辺数を $M$、変更数を $Q$、同じ重みが続く有効区間の総数を $V$ とする。$V$ は初期有効辺数と、実際に重みか有効性が変わる変更数の和以下。変換と出力の走査は $O(N+M+Q+V)$。最小全域森の計算は既存の [IntervalMSF](https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html) と同じ。変更数と生成される有効区間数には `INT_MAX` を基準とした上限がある（$$Q<\mathrm{INT\_MAX}$$、$$V\le\mathrm{INT\_MAX}$$）。

このAPIは、変更列から辺ごとに固定重みの有効区間を作る薄い変換層。元の辺番号順に区間を登録することで、区間に付く番号で同点を比較しても元の辺番号順と一致する。同じ元の辺に属する有効区間同士は重複しない。

内部では IntervalMSF が不変辺の削減と縮約を行う。復元時は、同じ元の辺の採用区間が連続していればつなぐ。したがって、採用済みの辺の重みだけが変わって、森の構成が同じ時刻には差分を出さない。各状態には孤立頂点も含める。

## 使用例

~~~cpp
#include "fast/graph/OfflineDynamicSpanningForest.hpp"
#include <cassert>
#include <optional>
#include <vector>

int main() {
    using Forest = eez::fast::OfflineDynamicSpanningForest;
    const std::vector<Forest::Edge> edges{
        {0,1,1}, {1,2,3}, {0,2,std::nullopt},
    };
    const std::vector<Forest::Update> updates{ {2,2}, {0,std::nullopt}, {1,-4} };
    const auto r = Forest::solve(3, edges, updates, true);
    assert(r.states[0].weight == 4 && r.states[1].weight == 3);
    assert(r.trace->changes[0].added == 2 && r.trace->changes[0].removed == 1);
    assert(r.states[2].weight == 5 && r.states[3].weight == -2);
    assert(!r.trace->changes[2].added && !r.trace->changes[2].removed);
}
~~~

## 計測

順序付き集合で更新後の辺順を維持し、各時刻で Kruskal 法を再実行する方式、および手動で有効区間に変換して IntervalMSF を呼ぶ方式と比較した。前処理・差分復元込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。重み・連結成分数・辺の出入りは全時刻で一致した。

| 入力 | $N$ | $M$ | $Q$ | 順序維持＋再計算 | このAPI | 手動の有効区間変換 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 広く重みを変更・削除 | 4,200 | 18,500 | 4,000 | 2,763.73 | 16.78 | 20.79 |
| 16本だけ繰り返し変更 | 3,600 | 16,000 | 5,200 | 3,646.39 | 12.64 | 11.89 |
| 鎖と1本の辺の追加・削除 | 2,800 | 2,800 | 3,000 | 126.18 | 1.36 | 1.40 |
| 小さなグラフ、変更3回 | 95 | 220 | 3 | 0.0355 | 0.0249 | 0.0287 |
| すべて同じ重みへの再設定 | 1,800 | 7,200 | 3,000 | 1.99 | 1.53 | 1.75 |

手動の有効区間変換と同程度の速度で、元の辺番号による差分を直接受け取れる。計測用コードは `benchmarks/offline_dynamic_spanning_forest.cpp`。

## 参考

- [Eppstein, Offline Algorithms for Dynamic Minimum Spanning Tree Problems](https://ics.uci.edu/~eppstein/pubs/Epp-TR-92-04.pdf)

縮約と削減は既存の IntervalMSF の実装を使う。
