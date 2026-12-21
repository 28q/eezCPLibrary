---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_color_and_cardinality.cpp
    title: tests/daily_tree_color_and_cardinality.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeCardinalityCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeCardinalityCut.hpp
  bundledCode: "#line 2 \"daily/tree/TreeCardinalityCut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeCardinalityCut.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeCutEdge\
    \ { int u,v; std::int64_t weight; };\nenum class TreeCutObjective { Minimize,\
    \ Maximize };\nstruct TreeCardinalityCut {\n    std::int64_t weight;\n    std::vector<int>\
    \ selected;\n    std::vector<std::size_t> crossing_edges;\n};\n\ninline TreeCardinalityCut\
    \ tree_cardinality_cut(int n,std::span<const TreeCutEdge> edges,\n    int count,TreeCutObjective\
    \ objective=TreeCutObjective::Minimize) {\n    using I=std::int64_t;\n    using\
    \ Id=std::size_t;\n    constexpr I max=std::numeric_limits<I>::max();\n    if(n<0\
    \ || n==std::numeric_limits<int>::max() || count<0 || count>n)\n        throw\
    \ std::invalid_argument(\"invalid cardinality cut size\");\n    const bool invert=count>n-count;\n\
    \    const Id cap=static_cast<Id>(invert?n-count:count),missing=edges.size();\n\
    \    const int root=n;\n    std::vector<std::vector<Id>> g(n);\n    I magnitude=0;\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cardinality\
    \ cut edge\");\n        if(w< -max) throw std::overflow_error(\"cardinality cut\
    \ weight magnitude\");\n        const I a=w<0?-w:w;\n        if(a>max-magnitude)\
    \ throw std::overflow_error(\"cardinality cut weight magnitude\");\n        magnitude+=a;\n\
    \        g[u].push_back(i);g[v].push_back(i);\n    }\n    std::vector<std::vector<int>>\
    \ children(n+1);\n    std::vector<Id> incoming(n,missing);\n    std::vector<bool>\
    \ seen(n);\n    std::vector<int> order{root};\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        children[root].push_back(s);seen[s]=true;\n        const Id start=order.size();order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(Id id:g[u]) if(id!=incoming[u]) {\n                const auto\
    \ [a,b,w]=edges[id];(void)w;\n                const int v=a==u?b:a;\n        \
    \        if(seen[v]) throw std::invalid_argument(\"cardinality cut requires a\
    \ forest\");\n                seen[v]=true;incoming[v]=id;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n    struct Choice {Id child_count;int child_color;};\n\
    \    using State=std::array<std::optional<I>,2>;\n    std::vector<std::vector<State>>\
    \ dp(n+1);\n    std::vector<std::vector<std::array<Choice,2>>> choices(n);\n \
    \   for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        auto& current=dp[u];\n        current.resize(u!=root && cap>0?2:1);\n\
    \        current[0][0]=0;\n        if(current.size()==2) current[1][1]=0;\n  \
    \      for(int v:children[u]) {\n            const I w=incoming[v]==missing?0:edges[incoming[v]].weight;\n\
    \            const auto& child=dp[v];\n            const Id width=std::min(cap+1,current.size()+child.size()-1);\n\
    \            std::vector<State> next(width);\n            choices[v].resize(width);\n\
    \            for(Id a=0;a<current.size();++a) for(Id b=0;b<child.size() && a+b<width;++b)\n\
    \                for(int color=0;color<2;++color) if(current[a][color])\n    \
    \                for(int vc=0;vc<2;++vc) if(child[b][vc]) {\n                \
    \        const I candidate=*current[a][color]+*child[b][vc]+(color==vc?0:w);\n\
    \                        auto& value=next[a+b][color];\n                     \
    \   if(!value || (objective==TreeCutObjective::Minimize?candidate<*value:candidate>*value))\
    \ {\n                            value=candidate; choices[v][a+b][color]={b,vc};\n\
    \                        }\n                    }\n            current.swap(next);\n\
    \        }\n    }\n    std::vector<Id> size(n+1);size[root]=cap;\n    std::vector<int>\
    \ color(n+1);\n    for(int u:order) {\n        Id s=size[u];\n        for(auto\
    \ it=children[u].rbegin();it!=children[u].rend();++it) {\n            const int\
    \ v=*it;\n            const auto [a,b]=choices[v][s][color[u]];\n            size[v]=a;color[v]=b;s-=a;\n\
    \        }\n    }\n    TreeCardinalityCut out{*dp[root][cap][0],{},{}};\n    for(int\
    \ v=0;v<n;++v) if(bool(color[v])!=invert) out.selected.push_back(v);\n    for(Id\
    \ i=0;i<edges.size();++i) if(color[edges[i].u]!=color[edges[i].v]) out.crossing_edges.push_back(i);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeCardinalityCut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeCardinalityCut.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeCutEdge\
    \ { int u,v; std::int64_t weight; };\nenum class TreeCutObjective { Minimize,\
    \ Maximize };\nstruct TreeCardinalityCut {\n    std::int64_t weight;\n    std::vector<int>\
    \ selected;\n    std::vector<std::size_t> crossing_edges;\n};\n\ninline TreeCardinalityCut\
    \ tree_cardinality_cut(int n,std::span<const TreeCutEdge> edges,\n    int count,TreeCutObjective\
    \ objective=TreeCutObjective::Minimize) {\n    using I=std::int64_t;\n    using\
    \ Id=std::size_t;\n    constexpr I max=std::numeric_limits<I>::max();\n    if(n<0\
    \ || n==std::numeric_limits<int>::max() || count<0 || count>n)\n        throw\
    \ std::invalid_argument(\"invalid cardinality cut size\");\n    const bool invert=count>n-count;\n\
    \    const Id cap=static_cast<Id>(invert?n-count:count),missing=edges.size();\n\
    \    const int root=n;\n    std::vector<std::vector<Id>> g(n);\n    I magnitude=0;\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cardinality\
    \ cut edge\");\n        if(w< -max) throw std::overflow_error(\"cardinality cut\
    \ weight magnitude\");\n        const I a=w<0?-w:w;\n        if(a>max-magnitude)\
    \ throw std::overflow_error(\"cardinality cut weight magnitude\");\n        magnitude+=a;\n\
    \        g[u].push_back(i);g[v].push_back(i);\n    }\n    std::vector<std::vector<int>>\
    \ children(n+1);\n    std::vector<Id> incoming(n,missing);\n    std::vector<bool>\
    \ seen(n);\n    std::vector<int> order{root};\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        children[root].push_back(s);seen[s]=true;\n        const Id start=order.size();order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(Id id:g[u]) if(id!=incoming[u]) {\n                const auto\
    \ [a,b,w]=edges[id];(void)w;\n                const int v=a==u?b:a;\n        \
    \        if(seen[v]) throw std::invalid_argument(\"cardinality cut requires a\
    \ forest\");\n                seen[v]=true;incoming[v]=id;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n    struct Choice {Id child_count;int child_color;};\n\
    \    using State=std::array<std::optional<I>,2>;\n    std::vector<std::vector<State>>\
    \ dp(n+1);\n    std::vector<std::vector<std::array<Choice,2>>> choices(n);\n \
    \   for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        auto& current=dp[u];\n        current.resize(u!=root && cap>0?2:1);\n\
    \        current[0][0]=0;\n        if(current.size()==2) current[1][1]=0;\n  \
    \      for(int v:children[u]) {\n            const I w=incoming[v]==missing?0:edges[incoming[v]].weight;\n\
    \            const auto& child=dp[v];\n            const Id width=std::min(cap+1,current.size()+child.size()-1);\n\
    \            std::vector<State> next(width);\n            choices[v].resize(width);\n\
    \            for(Id a=0;a<current.size();++a) for(Id b=0;b<child.size() && a+b<width;++b)\n\
    \                for(int color=0;color<2;++color) if(current[a][color])\n    \
    \                for(int vc=0;vc<2;++vc) if(child[b][vc]) {\n                \
    \        const I candidate=*current[a][color]+*child[b][vc]+(color==vc?0:w);\n\
    \                        auto& value=next[a+b][color];\n                     \
    \   if(!value || (objective==TreeCutObjective::Minimize?candidate<*value:candidate>*value))\
    \ {\n                            value=candidate; choices[v][a+b][color]={b,vc};\n\
    \                        }\n                    }\n            current.swap(next);\n\
    \        }\n    }\n    std::vector<Id> size(n+1);size[root]=cap;\n    std::vector<int>\
    \ color(n+1);\n    for(int u:order) {\n        Id s=size[u];\n        for(auto\
    \ it=children[u].rbegin();it!=children[u].rend();++it) {\n            const int\
    \ v=*it;\n            const auto [a,b]=choices[v][s][color[u]];\n            size[v]=a;color[v]=b;s-=a;\n\
    \        }\n    }\n    TreeCardinalityCut out{*dp[root][cap][0],{},{}};\n    for(int\
    \ v=0;v<n;++v) if(bool(color[v])!=invert) out.selected.push_back(v);\n    for(Id\
    \ i=0;i<edges.size();++i) if(color[edges[i].u]!=color[edges[i].v]) out.crossing_edges.push_back(i);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeCardinalityCut.hpp
  requiredBy:
  - tests/daily_tree_color_and_cardinality.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeCardinalityCut.hpp
layout: document
title: "\u68EE\u4E0A\u306E\u500B\u6570\u5236\u7D04\u4ED8\u304D\u4E8C\u5206\u5272 (TreeCardinalityCut)"
---

重み付き無向森と整数 $K$ が与えられる。ちょうど $K$ 頂点を選び、選んだ頂点と残りの間を結ぶ辺の重みの和を最小化または最大化する。

## 問題例

人数を指定して木状のネットワークを二組に分け、組をまたぐリンクの重みを最適化する。各組の連結性は要求しない。

## API

- `tree_cardinality_cut(n,edges,k,objective)`: `TreeCutEdge{u,v,weight}` と選択数を渡す。
- `TreeCutObjective::Minimize` が既定。`Maximize` も指定できる。負の辺重みを許す。
- `TreeCardinalityCut{weight,selected,crossing_edges}` は最適値、選んだ頂点 ID、その境界をまたぐ入力辺 ID を返す。頂点 ID・辺 ID は 0 始まりで、どちらの列も昇順。
- $0\leq K\leq N$。$K=0,N$ なら境界費用は 0 だが、辺の端点や森の条件は検査する。
- 絶対値の総和は `int64_t` に収まること。最小の符号付き64ビット値単体でも違反になる。複数解の中で辞書順最小は保証しない。

## 計算量

時間・領域ともに $O(NS)$。$S=0$ なら $O(N)$、空の森は定数。
$N$ は頂点数、$S=\min(K,N-K)$。大きい方の組を求める場合も、内部では小さい方を求めて補集合を返す。一般に大きな $S$ には向かない。 C++20、AVX2 不要です。

各部分木について根を選ぶかどうかと選択数を状態にして、子を一つずつ結合する木ナップサック DP。
結合する二部分の頂点数を $a,b$ とすると、正の選択数同士の組は高々 $\min(a,S)\min(b,S)$。
$F(x)=x^2-\max(0,x-S)^2$ と置くと、この積は $F(a+b)-F(a)-F(b)$ 以下なので、全結合で $O(NS)$。
選択数 $0$ を含む組も、各結合で $O(S)$ 個です（$S=0$ では定数）。

```cpp
#include "daily/tree/TreeCardinalityCut.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeCutEdge> edges{ {0, 1, 4}, {1, 2, -2} };
    const auto cut = tree_cardinality_cut(3, edges, 1);
    assert(cut.weight == -2 && cut.selected == std::vector<int>{2});
}
```
各結合の作業配列と復元記録の初期化も高々 $S+1$ 状態です。入力の検査と解の復元では頂点・辺を定数回ずつ訪れます。
