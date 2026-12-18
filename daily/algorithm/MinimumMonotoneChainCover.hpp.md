---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_chain_and_anchored_plans.cpp
    title: tests/daily_chain_and_anchored_plans.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MinimumMonotoneChainCover.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct MonotoneChainCover {\n    std::vector<std::vector<std::size_t>>\
    \ chains;\n    std::vector<std::size_t> obstruction;\n};\n\ntemplate<class Sequence,class\
    \ Compare=std::less<>>\nMonotoneChainCover minimum_monotone_chain_cover(\n   \
    \ const Sequence& a,bool strict=false,Compare less={}) {\n    MonotoneChainCover\
    \ ans;\n    std::vector<std::size_t> tail,prev(a.size(),a.size());\n    const\
    \ auto reverse_value=[&](auto x,auto y){return less(a[y],a[x]);};\n    for(std::size_t\
    \ i=0;i<a.size();++i){\n        const auto at=strict?std::upper_bound(tail.begin(),tail.end(),i,reverse_value)\n\
    \                            :std::lower_bound(tail.begin(),tail.end(),i,reverse_value);\n\
    \        const auto p=std::size_t(at-tail.begin());\n        if(p)prev[i]=tail[p-1];\n\
    \        if(at==tail.end()){\n            tail.push_back(i);\n            ans.chains.push_back({i});\n\
    \        }else{\n            *at=i;ans.chains[p].push_back(i);\n        }\n  \
    \  }\n    if(!tail.empty())for(auto i=tail.back();i!=a.size();i=prev[i])ans.obstruction.push_back(i);\n\
    \    std::reverse(ans.obstruction.begin(),ans.obstruction.end());\n    return\
    \ ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <functional>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MonotoneChainCover {\n \
    \   std::vector<std::vector<std::size_t>> chains;\n    std::vector<std::size_t>\
    \ obstruction;\n};\n\ntemplate<class Sequence,class Compare=std::less<>>\nMonotoneChainCover\
    \ minimum_monotone_chain_cover(\n    const Sequence& a,bool strict=false,Compare\
    \ less={}) {\n    MonotoneChainCover ans;\n    std::vector<std::size_t> tail,prev(a.size(),a.size());\n\
    \    const auto reverse_value=[&](auto x,auto y){return less(a[y],a[x]);};\n \
    \   for(std::size_t i=0;i<a.size();++i){\n        const auto at=strict?std::upper_bound(tail.begin(),tail.end(),i,reverse_value)\n\
    \                            :std::lower_bound(tail.begin(),tail.end(),i,reverse_value);\n\
    \        const auto p=std::size_t(at-tail.begin());\n        if(p)prev[i]=tail[p-1];\n\
    \        if(at==tail.end()){\n            tail.push_back(i);\n            ans.chains.push_back({i});\n\
    \        }else{\n            *at=i;ans.chains[p].push_back(i);\n        }\n  \
    \  }\n    if(!tail.empty())for(auto i=tail.back();i!=a.size();i=prev[i])ans.obstruction.push_back(i);\n\
    \    std::reverse(ans.obstruction.begin(),ans.obstruction.end());\n    return\
    \ ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumMonotoneChainCover.hpp
  requiredBy:
  - tests/daily_chain_and_anchored_plans.cpp
  timestamp: '2026-12-19 02:36:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumMonotoneChainCover.hpp
layout: document
title: "\u5217\u3092\u6700\u5C11\u672C\u6570\u306E\u5358\u8ABF\u90E8\u5206\u5217\u306B\
  \u5206\u5272"
---

列に対して、全要素を重複なく広義増加または狭義増加の部分列へ分け、必要本数を最小にする。

## API

- `minimum_monotone_chain_cover(a,strict=false,less={})`： `chains` に各部分列の元の添字を昇順で返す。`strict=true` は狭義増加。
- `obstruction` は同一の部分列に2個以上入れられない添字列。広義増加で分割する場合は狭義減少、狭義増加で分割する場合は広義減少になり、その長さは最小本数と等しい。

## 制約（適用条件）

- 比較器は狭義弱順序を与えること。`std::greater<>{}` なら減少列へ分ける。
- 各部分列の末尾のうち追加できる値が最も大きいものに割り当てる。時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：列を最少本数の昇順列に分ける、Dilworthの証拠列、minimum monotone subsequence chain cover.
