---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_constructive_graph.cpp
    title: tests/daily_constructive_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/StableMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StableMatching.hpp
  bundledCode: "#line 2 \"daily/graph/StableMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StableMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct StableMatching {\n    std::vector<int> left_match,right_match;\n\
    };\n\n// Preferences are strict, best first. A pair is acceptable only if both\
    \ list it.\ninline StableMatching stable_matching(std::span<const std::vector<int>>\
    \ left,\n                                      std::span<const std::vector<int>>\
    \ right) {\n    using Size=std::size_t;\n    constexpr auto max=Size(std::numeric_limits<int>::max());\n\
    \    if (left.size()>max || right.size()>max) throw std::length_error(\"stable\
    \ matching side too large\");\n    std::vector<int> stamp(right.size(),-1),queue;\n\
    \    for (int u=0;u<int(left.size());++u) {\n        if (!left[u].empty()) queue.push_back(u);\n\
    \        for (int v:left[u]) {\n            if (v<0 || Size(v)>=right.size() ||\
    \ stamp[v]==u)\n                throw std::invalid_argument(\"invalid or duplicate\
    \ left preference\");\n            stamp[v]=u;\n        }\n    }\n    std::vector<std::vector<std::pair<int,Size>>>\
    \ rank(right.size());\n    for (Size v=0;v<right.size();++v) {\n        for (Size\
    \ i=0;i<right[v].size();++i) {\n            int u=right[v][i];\n            if\
    \ (u<0 || Size(u)>=left.size()) throw std::invalid_argument(\"invalid right preference\"\
    );\n            rank[v].emplace_back(u,i);\n        }\n        auto& row=rank[v];\n\
    \        std::sort(row.begin(),row.end());\n        for (Size i=1;i<row.size();++i)\n\
    \            if (row[i-1].first==row[i].first) throw std::invalid_argument(\"\
    duplicate right preference\");\n    }\n    StableMatching r{std::vector<int>(left.size(),-1),std::vector<int>(right.size(),-1)};\n\
    \    std::vector<Size> next(left.size()),chosen(right.size());\n    for (Size\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        while (next[u]<left[u].size())\
    \ {\n            int v=left[u][next[u]++];\n            const auto& row=rank[v];\n\
    \            auto k=std::lower_bound(row.begin(),row.end(),u,[](auto entry,int\
    \ key) { return entry.first<key; });\n            if (k==row.end() || k->first!=u)\
    \ continue;\n            int other=r.right_match[v];\n            if (other!=-1\
    \ && chosen[v]<k->second) continue;\n            if (other!=-1) { r.left_match[other]=-1;\
    \ queue.push_back(other); }\n            r.left_match[u]=v; r.right_match[v]=u;\
    \ chosen[v]=k->second;\n            break;\n        }\n    }\n    return r;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StableMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/StableMatching.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct StableMatching {\n    std::vector<int> left_match,right_match;\n};\n\n\
    // Preferences are strict, best first. A pair is acceptable only if both list\
    \ it.\ninline StableMatching stable_matching(std::span<const std::vector<int>>\
    \ left,\n                                      std::span<const std::vector<int>>\
    \ right) {\n    using Size=std::size_t;\n    constexpr auto max=Size(std::numeric_limits<int>::max());\n\
    \    if (left.size()>max || right.size()>max) throw std::length_error(\"stable\
    \ matching side too large\");\n    std::vector<int> stamp(right.size(),-1),queue;\n\
    \    for (int u=0;u<int(left.size());++u) {\n        if (!left[u].empty()) queue.push_back(u);\n\
    \        for (int v:left[u]) {\n            if (v<0 || Size(v)>=right.size() ||\
    \ stamp[v]==u)\n                throw std::invalid_argument(\"invalid or duplicate\
    \ left preference\");\n            stamp[v]=u;\n        }\n    }\n    std::vector<std::vector<std::pair<int,Size>>>\
    \ rank(right.size());\n    for (Size v=0;v<right.size();++v) {\n        for (Size\
    \ i=0;i<right[v].size();++i) {\n            int u=right[v][i];\n            if\
    \ (u<0 || Size(u)>=left.size()) throw std::invalid_argument(\"invalid right preference\"\
    );\n            rank[v].emplace_back(u,i);\n        }\n        auto& row=rank[v];\n\
    \        std::sort(row.begin(),row.end());\n        for (Size i=1;i<row.size();++i)\n\
    \            if (row[i-1].first==row[i].first) throw std::invalid_argument(\"\
    duplicate right preference\");\n    }\n    StableMatching r{std::vector<int>(left.size(),-1),std::vector<int>(right.size(),-1)};\n\
    \    std::vector<Size> next(left.size()),chosen(right.size());\n    for (Size\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        while (next[u]<left[u].size())\
    \ {\n            int v=left[u][next[u]++];\n            const auto& row=rank[v];\n\
    \            auto k=std::lower_bound(row.begin(),row.end(),u,[](auto entry,int\
    \ key) { return entry.first<key; });\n            if (k==row.end() || k->first!=u)\
    \ continue;\n            int other=r.right_match[v];\n            if (other!=-1\
    \ && chosen[v]<k->second) continue;\n            if (other!=-1) { r.left_match[other]=-1;\
    \ queue.push_back(other); }\n            r.left_match[u]=v; r.right_match[v]=u;\
    \ chosen[v]=k->second;\n            break;\n        }\n    }\n    return r;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/StableMatching.hpp
  requiredBy:
  - tests/daily_constructive_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/StableMatching.hpp
layout: document
title: "\u4E8C\u90E8\u5B89\u5B9A\u30DE\u30C3\u30C1\u30F3\u30B0"
---

左右の各参加者の希望順位に対して、安定マッチングを求める。
互いに受け入れ可能で、現在は互いに組んでいない二人が、ともに現在の相手（または未マッチ）より相手を好むことがない組合せを返す。

左右の番号はそれぞれ 0 始まり。各順位列は上位から順に並べる。同順位・重複は不可。
両者が相手を列挙した組だけがマッチ可能。片側だけの希望はマッチ候補にしません。
空の希望列や空の側も許します。範囲外の相手や同じ希望列の重複は `std::invalid_argument`。相互でない希望も入力値として検査します。各側の人数が `INT_MAX` を超えると `std::length_error`。

## API

`stable_matching(left,right)` に左右それぞれの希望順位列を渡す。
`left_match[u]`、`right_match[v]` は相手の番号。相手なしは `-1`。
安定マッチングが複数あるとき、左側の各参加者にとって安定解の中で最善の相手を持つものを返します。
重み和の最適化や、安定性を課さない最大マッチングとは異なります。

## 計算量

両側の総人数 $N$、希望順位列の総要素数 $P$ として、時間 $O(N+P\log N)$、領域 $O(N+P)$。総人数が $1$ 以下では空でない有効な希望順位列がなく、処理は定数時間。
右側の順位の逆引きに二分探索を使う。

```cpp
#include "daily/graph/StableMatching.hpp"
int main() {
    std::vector<std::vector<int>> left = { {0,1}, {0} }, right = { {1,0}, {0} };
    auto r=eez::daily::stable_matching(left,right);
    return !(r.left_match==std::vector<int>{1,0});
}
```
