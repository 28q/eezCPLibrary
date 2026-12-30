---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinimumFeedbackArcSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumFeedbackArcSet.hpp
  bundledCode: "#line 2 \"daily/graph/MinimumFeedbackArcSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumFeedbackArcSet.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct FeedbackArcEdge { int from,to; std::uint64_t\
    \ cost; };\nstruct FeedbackArcSet {\n    std::uint64_t cost;\n    std::vector<int>\
    \ order;\n    std::vector<std::size_t> removed;\n};\n\ninline FeedbackArcSet minimum_feedback_arc_set(int\
    \ n,std::span<const FeedbackArcEdge> edges) {\n    using Mask=std::uint32_t;\n\
    \    using Cost=std::uint64_t;\n    if (n<0 || n>22) throw std::invalid_argument(\"\
    feedback arc set requires 0 <= n <= 22\");\n    std::vector<Cost> matrix(static_cast<std::size_t>(n)*static_cast<std::size_t>(n));\n\
    \    Cost total=0,loops=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 ||\
    \ a>=n || b<0 || b>=n) throw std::out_of_range(\"feedback arc endpoint\");\n \
    \       if (w>std::numeric_limits<Cost>::max()-total) throw std::overflow_error(\"\
    feedback cost sum\");\n        total+=w;\n        if (a==b) loops+=w;\n      \
    \  else matrix[static_cast<std::size_t>(a)*n+b]+=w;\n    }\n    const Mask bound=Mask{1}<<n;\n\
    \    std::vector<Cost> dp(bound),to_mask(n);\n    std::vector<unsigned char> last(bound);\n\
    \    for (Mask mask=1;mask<bound;++mask) {\n        for (Mask change=mask^(mask-1);change;change&=change-1)\
    \ {\n            const int b=std::countr_zero(change);\n            const bool\
    \ set=bool(mask&(Mask{1}<<b));\n            for (int a=0;a<n;++a) {\n        \
    \        const Cost c=matrix[static_cast<std::size_t>(a)*n+b];\n             \
    \   if (set) to_mask[a]+=c; else to_mask[a]-=c;\n            }\n        }\n  \
    \      dp[mask]=total;\n        for (Mask bits=mask;bits;bits&=bits-1) {\n   \
    \         const int v=std::countr_zero(bits);\n            const Cost candidate=dp[mask^(Mask{1}<<v)]+to_mask[v];\n\
    \            if (candidate<=dp[mask]) { dp[mask]=candidate; last[mask]=static_cast<unsigned\
    \ char>(v); }\n        }\n    }\n    FeedbackArcSet out{dp.back()+loops,{},{}};\n\
    \    for (Mask mask=bound-1;mask;mask^=Mask{1}<<last[mask]) out.order.push_back(last[mask]);\n\
    \    std::reverse(out.order.begin(),out.order.end());\n    std::vector<int> pos(n);\n\
    \    for (int i=0;i<n;++i) pos[out.order[i]]=i;\n    for (std::size_t i=0;i<edges.size();++i)\
    \ if (pos[edges[i].from]>=pos[edges[i].to]) out.removed.push_back(i);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumFeedbackArcSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinimumFeedbackArcSet.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct FeedbackArcEdge { int from,to; std::uint64_t\
    \ cost; };\nstruct FeedbackArcSet {\n    std::uint64_t cost;\n    std::vector<int>\
    \ order;\n    std::vector<std::size_t> removed;\n};\n\ninline FeedbackArcSet minimum_feedback_arc_set(int\
    \ n,std::span<const FeedbackArcEdge> edges) {\n    using Mask=std::uint32_t;\n\
    \    using Cost=std::uint64_t;\n    if (n<0 || n>22) throw std::invalid_argument(\"\
    feedback arc set requires 0 <= n <= 22\");\n    std::vector<Cost> matrix(static_cast<std::size_t>(n)*static_cast<std::size_t>(n));\n\
    \    Cost total=0,loops=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 ||\
    \ a>=n || b<0 || b>=n) throw std::out_of_range(\"feedback arc endpoint\");\n \
    \       if (w>std::numeric_limits<Cost>::max()-total) throw std::overflow_error(\"\
    feedback cost sum\");\n        total+=w;\n        if (a==b) loops+=w;\n      \
    \  else matrix[static_cast<std::size_t>(a)*n+b]+=w;\n    }\n    const Mask bound=Mask{1}<<n;\n\
    \    std::vector<Cost> dp(bound),to_mask(n);\n    std::vector<unsigned char> last(bound);\n\
    \    for (Mask mask=1;mask<bound;++mask) {\n        for (Mask change=mask^(mask-1);change;change&=change-1)\
    \ {\n            const int b=std::countr_zero(change);\n            const bool\
    \ set=bool(mask&(Mask{1}<<b));\n            for (int a=0;a<n;++a) {\n        \
    \        const Cost c=matrix[static_cast<std::size_t>(a)*n+b];\n             \
    \   if (set) to_mask[a]+=c; else to_mask[a]-=c;\n            }\n        }\n  \
    \      dp[mask]=total;\n        for (Mask bits=mask;bits;bits&=bits-1) {\n   \
    \         const int v=std::countr_zero(bits);\n            const Cost candidate=dp[mask^(Mask{1}<<v)]+to_mask[v];\n\
    \            if (candidate<=dp[mask]) { dp[mask]=candidate; last[mask]=static_cast<unsigned\
    \ char>(v); }\n        }\n    }\n    FeedbackArcSet out{dp.back()+loops,{},{}};\n\
    \    for (Mask mask=bound-1;mask;mask^=Mask{1}<<last[mask]) out.order.push_back(last[mask]);\n\
    \    std::reverse(out.order.begin(),out.order.end());\n    std::vector<int> pos(n);\n\
    \    for (int i=0;i<n;++i) pos[out.order[i]]=i;\n    for (std::size_t i=0;i<edges.size();++i)\
    \ if (pos[edges[i].from]>=pos[edges[i].to]) out.removed.push_back(i);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/MinimumFeedbackArcSet.hpp
  requiredBy:
  - tests/daily_graph_cuts_paths_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinimumFeedbackArcSet.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u3092\u975E\u5DE1\u56DE\u306B\u3059\u308B\u6700\
  \u5C0F\u91CD\u307F\u8FBA\u96C6\u5408"
---

非負の削除費用が付いた有向グラフに対し、残りを有向非巡回にする削除辺集合の最小費用と、そのときのトポロジカル順序を求める。

頂点数は $0$ 以上 $22$ 以下（範囲外は `std::invalid_argument`）。全辺の削除費用の和は符号なし64ビットに収まること。自己ループは費用 0 でも必ず削除し、平行辺は入力 ID ごとに扱う。
範囲外の頂点は `std::out_of_range`、費用の総和が表現範囲を超えれば `std::overflow_error`。総和が `UINT64_MAX` と等しい入力も有効。

## 問題例

再構成費用が付いた依存関係から、循環参照がなくなるように最小費用で依存辺を取り除き、残りの実行順を出力する。

## API

`minimum_feedback_arc_set(n, edges)` に `FeedbackArcEdge{from,to,cost}` の列を渡す。結果の `cost` は最小費用、`order` は残るグラフのトポロジカル順序。`removed` はその順序で後ろ向きの辺とループの入力 ID（入力順）。
最小化するのは費用であり、同じ費用の解の中で削除本数を最小化するとは限らない。頂点 0 個なら費用 0・両列空。

## 計算量

時間 $O(N2^N+M)$、出力を除く領域 $O(2^N)$。平行辺を重み行列にまとめる $O(N^2+M)$ の時間はこの上界に含む。配置済み頂点集合に次の頂点を追加する集合 DP を行う。連続するビットマスクの反転総数は $O(2^N)$ なので、後ろ向き辺の重み和の更新も全体で $O(N2^N)$。

```cpp
#include "daily/graph/MinimumFeedbackArcSet.hpp"
int main() {
    std::vector<eez::daily::FeedbackArcEdge> e={ {0,1,4},{1,0,2} };
    auto a=eez::daily::minimum_feedback_arc_set(2,e);
    return !(a.cost==2 && a.order==std::vector<int>{0,1});
}
```
