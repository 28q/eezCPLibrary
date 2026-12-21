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
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumMonotoneChainCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumMonotoneChainCover.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumMonotoneChainCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumMonotoneChainCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct MonotoneChainCover {\n    std::vector<std::vector<std::size_t>>\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumMonotoneChainCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumMonotoneChainCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct MonotoneChainCover {\n    std::vector<std::vector<std::size_t>>\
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
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumMonotoneChainCover.hpp
  requiredBy:
  - tests/daily_chain_and_anchored_plans.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumMonotoneChainCover.hpp
layout: document
title: "\u5217\u3092\u6700\u5C11\u672C\u6570\u306E\u5358\u8ABF\u90E8\u5206\u5217\u306B\
  \u5206\u5272"
---

列に対して、すべての添字を一度ずつ用いる広義増加または狭義増加部分列への分割と、その最小本数を証明する逆方向の部分列を求める。要素の並べ替えはしない。

## API

- `minimum_monotone_chain_cover(a,strict=false,less={})`： `chains` に各部分列の元の添字を昇順で返す。`strict=true` は狭義増加で、比較上同値の値を同じ鎖に入れない。既定の広義では同値も入れられる。
- `obstruction` は同一の部分列に2個以上入れられない添字列。広義増加で分割する場合は狭義減少、狭義増加で分割する場合は広義減少になり、その長さは最小本数と等しい。各添字は 0 始まりで、障害列の添字も元の順序に従う。空列では両方空。

## 制約（適用条件）

- 比較器は狭義弱順序を与えること。`std::greater<>{}` なら通常の値での減少列へ分け、障害列の向きも逆になる。列は `size()` と $0$ 始まりの添字で読み出せること。鎖の外側の並び順には意味を持たせない。
- 追加できる末尾のうち、比較順で最後のものへ割り当てる。障害列のうち二つを同じ鎖へ入れられないため、その長さが必要本数の下界になる。最小本数を $C$、列長を $N$ とすると、二分探索する末尾の数は高々 $C$。$C\ge2$ では時間 $O(N\log C)$、$C=1$ では線形。領域 $O(N)$。空列なら定数時間・領域。

検索例：列を最少本数の昇順列に分ける、Dilworthの証拠列、minimum monotone subsequence chain cover.
