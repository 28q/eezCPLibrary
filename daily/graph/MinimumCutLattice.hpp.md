---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/minimum_cut_lattice.cpp
    title: tests/minimum_cut_lattice.cpp
  - icon: ':warning:'
    path: verify/custom/minimum_cut_lattice.cpp
    title: verify/custom/minimum_cut_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinimumCutLattice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCutLattice.hpp
  bundledCode: "#line 2 \"daily/graph/MinimumCutLattice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCutLattice.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass MinimumCutLattice {\npublic:\n    using Wide=__int128_t;\n\
    \    struct Edge { int u,v; std::uint64_t capacity,flow; };\n    enum class Side\
    \ { always_source, always_sink, free };\n    enum class Crossing { never, always,\
    \ maybe };\n    struct Extremes { std::vector<std::uint8_t> minimum,maximum; };\n\
    private:\n    int s_,t_;\n    Wide value_=0;\n    std::vector<int> component_;\n\
    \    std::vector<std::vector<int>> dag_, reverse_;\n    std::vector<std::uint8_t>\
    \ source_,sink_;\n    std::vector<std::optional<Crossing>> crossing_;\n\n    void\
    \ check(int v) const {\n        if(v<0 || std::size_t(v)>=component_.size()) throw\
    \ std::out_of_range(\"cut vertex\");\n    }\n    static void close(const std::vector<std::vector<int>>&\
    \ g,std::vector<std::uint8_t>& seen,\n                      std::vector<int> todo)\
    \ {\n        while(!todo.empty()) {\n            const int u=todo.back();todo.pop_back();\n\
    \            for(int v:g[u]) if(!seen[v]) {seen[v]=true;todo.push_back(v);}\n\
    \        }\n    }\npublic:\n    MinimumCutLattice(int n,int s,int t,std::span<const\
    \ Edge> edges):s_(s),t_(t) {\n        if(n<2 || s<0 || s>=n || t<0 || t>=n ||\
    \ s==t)\n            throw std::invalid_argument(\"invalid cut terminals\");\n\
    \        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n     \
    \       throw std::length_error(\"too many cut edges\");\n        component_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n),rg(n);\n        std::vector<Wide>\
    \ balance(n);\n        const auto arc=[&](int u,int v){g[u].push_back(v);rg[v].push_back(u);};\n\
    \        for(auto e:edges) {\n            check(e.u);check(e.v);\n           \
    \ if(e.flow>e.capacity) throw std::invalid_argument(\"flow exceeds capacity\"\
    );\n            balance[e.u]+=Wide(e.flow);balance[e.v]-=Wide(e.flow);\n     \
    \       if(e.flow<e.capacity) arc(e.u,e.v);\n            if(e.flow) arc(e.v,e.u);\n\
    \        }\n        value_=balance[s];\n        if(value_<0 || balance[t]!=-value_)\
    \ throw std::invalid_argument(\"invalid flow value\");\n        for(int v=0;v<n;++v)\n\
    \            if(v!=s && v!=t && balance[v]!=0) throw std::invalid_argument(\"\
    flow not conserved\");\n\n        std::vector<std::uint8_t> seen(n);\n       \
    \ std::vector<int> finish, stack;\n        std::vector<std::pair<int,std::size_t>>\
    \ dfs;\n        finish.reserve(n);\n        for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n            seen[v]=true;dfs.emplace_back(v,0);\n            while(!dfs.empty())\
    \ {\n                auto& [u,k]=dfs.back();\n                if(k==g[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n                const int w=g[u][k++];\n\
    \                if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        \
    \    }\n        }\n        int count=0;\n        for(auto i=finish.rbegin();i!=finish.rend();++i)\
    \ if(component_[*i]<0) {\n            component_[*i]=count;stack.push_back(*i);\n\
    \            while(!stack.empty()) {\n                const int u=stack.back();stack.pop_back();\n\
    \                for(int v:rg[u]) if(component_[v]<0) {\n                    component_[v]=count;stack.push_back(v);\n\
    \                }\n            }\n            ++count;\n        }\n        dag_.resize(count);reverse_.resize(count);\n\
    \        for(int u=0;u<n;++u) for(int v:g[u]) if(component_[u]!=component_[v])\
    \ {\n            dag_[component_[u]].push_back(component_[v]);\n            reverse_[component_[v]].push_back(component_[u]);\n\
    \        }\n        source_.resize(count);sink_.resize(count);\n        source_[component_[s]]=true;sink_[component_[t]]=true;\n\
    \        close(dag_,source_,{component_[s]});\n        close(reverse_,sink_,{component_[t]});\n\
    \        if(source_[component_[t]]) throw std::invalid_argument(\"flow is not\
    \ maximum\");\n        crossing_.reserve(edges.size());\n        for(auto e:edges)\
    \ {\n            const int u=component_[e.u],v=component_[e.v];\n            if(!e.capacity)\
    \ crossing_.push_back(std::nullopt);\n            else if(e.flow<e.capacity ||\
    \ u==v || sink_[u] || source_[v])\n                crossing_.push_back(Crossing::never);\n\
    \            else if(source_[u] && sink_[v]) crossing_.push_back(Crossing::always);\n\
    \            else crossing_.push_back(Crossing::maybe);\n        }\n    }\n  \
    \  Wide value() const {return value_;}\n    int component(int v) const {check(v);return\
    \ component_[v];}\n    Side side(int v) const {\n        const int c=component(v);\n\
    \        return source_[c]?Side::always_source:sink_[c]?Side::always_sink:Side::free;\n\
    \    }\n    std::optional<Crossing> crossing(std::size_t edge) const {return crossing_.at(edge);}\n\
    \    std::optional<Extremes> pinned_extremes(std::span<const int> in={},std::span<const\
    \ int> out={}) const {\n        auto lo=source_, forced_out=sink_;\n        const\
    \ auto expand=[&](auto pins,const auto& g,auto& mark) {\n            std::vector<int>\
    \ todo;\n            for(int v:pins) {\n                const int c=component(v);\n\
    \                if(!mark[c]){mark[c]=true;todo.push_back(c);}\n            }\n\
    \            close(g,mark,std::move(todo));\n        };\n        expand(in,dag_,lo);expand(out,reverse_,forced_out);\n\
    \        for(std::size_t i=0;i<lo.size();++i) if(lo[i] && forced_out[i]) return\
    \ std::nullopt;\n        Extremes ans;\n        ans.minimum.reserve(component_.size());ans.maximum.reserve(component_.size());\n\
    \        for(int c:component_) {ans.minimum.push_back(lo[c]);ans.maximum.push_back(!forced_out[c]);}\n\
    \        return ans;\n    }\n    bool is_minimum_cut(std::span<const std::uint8_t>\
    \ mask) const {\n        if(mask.size()!=component_.size()) throw std::invalid_argument(\"\
    wrong cut mask size\");\n        if(!mask[s_] || mask[t_]) return false;\n   \
    \     std::vector<int> state(dag_.size(),-1);\n        for(std::size_t v=0;v<mask.size();++v)\
    \ {\n            int& x=state[component_[v]];\n            const int y=bool(mask[v]);\n\
    \            if(x>=0 && x!=y) return false;\n            x=y;\n        }\n   \
    \     for(std::size_t u=0;u<dag_.size();++u) if(state[u])\n            for(int\
    \ v:dag_[u]) if(!state[v]) return false;\n        return true;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCutLattice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinimumCutLattice.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass MinimumCutLattice {\npublic:\n    using Wide=__int128_t;\n\
    \    struct Edge { int u,v; std::uint64_t capacity,flow; };\n    enum class Side\
    \ { always_source, always_sink, free };\n    enum class Crossing { never, always,\
    \ maybe };\n    struct Extremes { std::vector<std::uint8_t> minimum,maximum; };\n\
    private:\n    int s_,t_;\n    Wide value_=0;\n    std::vector<int> component_;\n\
    \    std::vector<std::vector<int>> dag_, reverse_;\n    std::vector<std::uint8_t>\
    \ source_,sink_;\n    std::vector<std::optional<Crossing>> crossing_;\n\n    void\
    \ check(int v) const {\n        if(v<0 || std::size_t(v)>=component_.size()) throw\
    \ std::out_of_range(\"cut vertex\");\n    }\n    static void close(const std::vector<std::vector<int>>&\
    \ g,std::vector<std::uint8_t>& seen,\n                      std::vector<int> todo)\
    \ {\n        while(!todo.empty()) {\n            const int u=todo.back();todo.pop_back();\n\
    \            for(int v:g[u]) if(!seen[v]) {seen[v]=true;todo.push_back(v);}\n\
    \        }\n    }\npublic:\n    MinimumCutLattice(int n,int s,int t,std::span<const\
    \ Edge> edges):s_(s),t_(t) {\n        if(n<2 || s<0 || s>=n || t<0 || t>=n ||\
    \ s==t)\n            throw std::invalid_argument(\"invalid cut terminals\");\n\
    \        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n     \
    \       throw std::length_error(\"too many cut edges\");\n        component_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n),rg(n);\n        std::vector<Wide>\
    \ balance(n);\n        const auto arc=[&](int u,int v){g[u].push_back(v);rg[v].push_back(u);};\n\
    \        for(auto e:edges) {\n            check(e.u);check(e.v);\n           \
    \ if(e.flow>e.capacity) throw std::invalid_argument(\"flow exceeds capacity\"\
    );\n            balance[e.u]+=Wide(e.flow);balance[e.v]-=Wide(e.flow);\n     \
    \       if(e.flow<e.capacity) arc(e.u,e.v);\n            if(e.flow) arc(e.v,e.u);\n\
    \        }\n        value_=balance[s];\n        if(value_<0 || balance[t]!=-value_)\
    \ throw std::invalid_argument(\"invalid flow value\");\n        for(int v=0;v<n;++v)\n\
    \            if(v!=s && v!=t && balance[v]!=0) throw std::invalid_argument(\"\
    flow not conserved\");\n\n        std::vector<std::uint8_t> seen(n);\n       \
    \ std::vector<int> finish, stack;\n        std::vector<std::pair<int,std::size_t>>\
    \ dfs;\n        finish.reserve(n);\n        for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n            seen[v]=true;dfs.emplace_back(v,0);\n            while(!dfs.empty())\
    \ {\n                auto& [u,k]=dfs.back();\n                if(k==g[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n                const int w=g[u][k++];\n\
    \                if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        \
    \    }\n        }\n        int count=0;\n        for(auto i=finish.rbegin();i!=finish.rend();++i)\
    \ if(component_[*i]<0) {\n            component_[*i]=count;stack.push_back(*i);\n\
    \            while(!stack.empty()) {\n                const int u=stack.back();stack.pop_back();\n\
    \                for(int v:rg[u]) if(component_[v]<0) {\n                    component_[v]=count;stack.push_back(v);\n\
    \                }\n            }\n            ++count;\n        }\n        dag_.resize(count);reverse_.resize(count);\n\
    \        for(int u=0;u<n;++u) for(int v:g[u]) if(component_[u]!=component_[v])\
    \ {\n            dag_[component_[u]].push_back(component_[v]);\n            reverse_[component_[v]].push_back(component_[u]);\n\
    \        }\n        source_.resize(count);sink_.resize(count);\n        source_[component_[s]]=true;sink_[component_[t]]=true;\n\
    \        close(dag_,source_,{component_[s]});\n        close(reverse_,sink_,{component_[t]});\n\
    \        if(source_[component_[t]]) throw std::invalid_argument(\"flow is not\
    \ maximum\");\n        crossing_.reserve(edges.size());\n        for(auto e:edges)\
    \ {\n            const int u=component_[e.u],v=component_[e.v];\n            if(!e.capacity)\
    \ crossing_.push_back(std::nullopt);\n            else if(e.flow<e.capacity ||\
    \ u==v || sink_[u] || source_[v])\n                crossing_.push_back(Crossing::never);\n\
    \            else if(source_[u] && sink_[v]) crossing_.push_back(Crossing::always);\n\
    \            else crossing_.push_back(Crossing::maybe);\n        }\n    }\n  \
    \  Wide value() const {return value_;}\n    int component(int v) const {check(v);return\
    \ component_[v];}\n    Side side(int v) const {\n        const int c=component(v);\n\
    \        return source_[c]?Side::always_source:sink_[c]?Side::always_sink:Side::free;\n\
    \    }\n    std::optional<Crossing> crossing(std::size_t edge) const {return crossing_.at(edge);}\n\
    \    std::optional<Extremes> pinned_extremes(std::span<const int> in={},std::span<const\
    \ int> out={}) const {\n        auto lo=source_, forced_out=sink_;\n        const\
    \ auto expand=[&](auto pins,const auto& g,auto& mark) {\n            std::vector<int>\
    \ todo;\n            for(int v:pins) {\n                const int c=component(v);\n\
    \                if(!mark[c]){mark[c]=true;todo.push_back(c);}\n            }\n\
    \            close(g,mark,std::move(todo));\n        };\n        expand(in,dag_,lo);expand(out,reverse_,forced_out);\n\
    \        for(std::size_t i=0;i<lo.size();++i) if(lo[i] && forced_out[i]) return\
    \ std::nullopt;\n        Extremes ans;\n        ans.minimum.reserve(component_.size());ans.maximum.reserve(component_.size());\n\
    \        for(int c:component_) {ans.minimum.push_back(lo[c]);ans.maximum.push_back(!forced_out[c]);}\n\
    \        return ans;\n    }\n    bool is_minimum_cut(std::span<const std::uint8_t>\
    \ mask) const {\n        if(mask.size()!=component_.size()) throw std::invalid_argument(\"\
    wrong cut mask size\");\n        if(!mask[s_] || mask[t_]) return false;\n   \
    \     std::vector<int> state(dag_.size(),-1);\n        for(std::size_t v=0;v<mask.size();++v)\
    \ {\n            int& x=state[component_[v]];\n            const int y=bool(mask[v]);\n\
    \            if(x>=0 && x!=y) return false;\n            x=y;\n        }\n   \
    \     for(std::size_t u=0;u<dag_.size();++u) if(state[u])\n            for(int\
    \ v:dag_[u]) if(!state[v]) return false;\n        return true;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/MinimumCutLattice.hpp
  requiredBy:
  - verify/custom/minimum_cut_lattice.cpp
  - tests/minimum_cut_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinimumCutLattice.hpp
layout: document
title: "\u6700\u5C0F\u30AB\u30C3\u30C8\u306E\u675F"
---

相異なる始点・終点を持つ有向ネットワークと最大流の証明が与えられる。
最小カットすべてでの頂点・辺の分類と、頂点の所属側を固定した場合の最小・最大の始点側集合を求める。

## API

- `MinimumCutLattice(n,s,t,edges)`：`Edge{u,v,capacity,flow}` を入力順に指定。
  辺ごとの容量と流量は符号なし64ビット。容量制約・流量保存・残余グラフを検査する。
  容量・保存則の違反、最大流でない入力、無効な始点・終点は `std::invalid_argument`。辺端点の範囲外は `std::out_of_range`。最大流そのものを再計算する API ではない。平行辺・自己ループ・容量 0 を許す。
- `value()`：符号付き128ビットの最大流値。
  `component(v)`：残余グラフの強連結成分ID。
  `side(v)`：最小カット全体で常に始点側 `always_source`、常に終点側 `always_sink`、または両方が可能な `free`。
- `crossing(edge_id)`：元の有向辺が始点側から終点側へ横切るかを分類します。
  正容量なら `never`、`always`、`maybe` のいずれか。容量0は分類対象外で
  `nullopt` です（横切れないという意味ではありません）。
- `pinned_extremes(in,out)`：始点側・終点側に固定する頂点列を渡します。
  固定を満たすために元の最小カット値を増やすことはない。固定頂点の重複は可。範囲外の固定頂点は `std::out_of_range`。同じ頂点を両側に固定するなど、条件を満たす最小カットがなければ `nullopt`、あれば頂点順の0/1マスク
  `minimum`・`maximum` を返します。大小は始点側集合の包含関係です。
- `is_minimum_cut(mask)`：長さ $N$ のバイト列で、非零は始点側。長さ違いは `std::invalid_argument`、始点が含まれない場合や終点を含む場合は `false`。

最小カットの始点側は、正の残余容量の辺をたどって閉じた集合です。
残余強連結成分を縮約し、固定した始点側から順方向、終点側から逆方向に閉包します。
構築と領域は O(n+m)、頂点・辺分類は O(1)。
頂点数 $N$、元の辺数 $M$、縮約後に保持する残余弧数 $D$（重複を含む）とする。構築は $O(N+M)$。カット判定は $O(N+D)$、固定件数 $P$（重複込み）の問い合わせは $O(N+D+P)$。どちらの照会も入力辺ごとの流量を再計算しない。

```cpp
#include <cassert>
#include "daily/graph/MinimumCutLattice.hpp"

int main() {
    using L=eez::daily::MinimumCutLattice;
    const L::Edge edges[] = { {0,1,1,1}, {1,2,1,1} };
    const L lattice(3,0,2,edges);
    const auto cuts = lattice.pinned_extremes();
    assert(cuts && !cuts->minimum[1] && cuts->maximum[1]);
    assert(lattice.crossing(0) == L::Crossing::maybe);
}
```

参考: [Picard–Queyranne, On the structure of all minimum cuts in a network and applications](https://publications.polymtl.ca/5993/)。
