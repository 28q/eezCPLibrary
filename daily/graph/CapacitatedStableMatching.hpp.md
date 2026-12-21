---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_capacity_and_euler.cpp
    title: tests/daily_capacity_and_euler.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CapacitatedStableMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CapacitatedStableMatching.hpp
  bundledCode: "#line 2 \"daily/graph/CapacitatedStableMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CapacitatedStableMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CapacitatedStableMatching {\n    std::vector<int>\
    \ resident_match;\n    std::vector<std::vector<int>> assigned;\n};\n\ninline CapacitatedStableMatching\
    \ capacitated_stable_matching(\n    std::span<const std::vector<int>> resident_preference,\n\
    \    std::span<const std::vector<int>> facility_preference,\n    std::span<const\
    \ std::size_t> capacity) {\n    using Id=std::size_t;\n    using Entry=std::pair<int,int>;\n\
    \    constexpr Id limit=std::numeric_limits<int>::max();\n    if(resident_preference.size()>limit\
    \ || facility_preference.size()>limit)\n        throw std::length_error(\"capacitated\
    \ matching size\");\n    const int nr=static_cast<int>(resident_preference.size()),nf=static_cast<int>(facility_preference.size());\n\
    \    if(capacity.size()!=Id(nf)) throw std::invalid_argument(\"wrong capacity\
    \ count\");\n    std::vector<int> stamp(nf,-1);\n    for(int r=0;r<nr;++r) for(int\
    \ f:resident_preference[r]) {\n        if(f<0 || f>=nf) throw std::out_of_range(\"\
    resident preference\");\n        if(stamp[f]==r) throw std::invalid_argument(\"\
    duplicate resident preference\");\n        stamp[f]=r;\n    }\n    std::vector<std::vector<Entry>>\
    \ rank(nf);\n    stamp.assign(nr,-1);\n    for(int f=0;f<nf;++f) {\n        auto&\
    \ table=rank[f];\n        table.reserve(facility_preference[f].size());\n    \
    \    for(int r:facility_preference[f]) {\n            if(r<0 || r>=nr) throw std::out_of_range(\"\
    facility preference\");\n            if(stamp[r]==f) throw std::invalid_argument(\"\
    duplicate facility preference\");\n            stamp[r]=f;\n            table.emplace_back(r,static_cast<int>(table.size()));\n\
    \        }\n        std::sort(table.begin(),table.end());\n    }\n    std::vector<std::priority_queue<Entry>>\
    \ accepted(nf);\n    std::vector<Id> cursor(nr);\n    std::queue<int> free;\n\
    \    for(int r=0;r<nr;++r) free.push(r);\n    CapacitatedStableMatching result{std::vector<int>(nr,-1),std::vector<std::vector<int>>(nf)};\n\
    \    while(!free.empty()) {\n        const int r=free.front();free.pop();\n  \
    \      while(cursor[r]<resident_preference[r].size()) {\n            const int\
    \ f=resident_preference[r][cursor[r]++];\n            if(!capacity[f]) continue;\n\
    \            const auto it=std::lower_bound(rank[f].begin(),rank[f].end(),Entry{r,-1});\n\
    \            if(it==rank[f].end() || it->first!=r) continue;\n            auto&\
    \ holder=accepted[f];\n            if(holder.size()==capacity[f]) {\n        \
    \        if(it->second>=holder.top().first) continue;\n                const int\
    \ drop=holder.top().second;\n                holder.pop();result.resident_match[drop]=-1;free.push(drop);\n\
    \            }\n            holder.emplace(it->second,r);result.resident_match[r]=f;\n\
    \            break;\n        }\n    }\n    for(int f=0;f<nf;++f) {\n        while(!accepted[f].empty())\
    \ {\n            result.assigned[f].push_back(accepted[f].top().second);accepted[f].pop();\n\
    \        }\n        std::reverse(result.assigned[f].begin(),result.assigned[f].end());\n\
    \    }\n    return result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CapacitatedStableMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CapacitatedStableMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CapacitatedStableMatching {\n    std::vector<int>\
    \ resident_match;\n    std::vector<std::vector<int>> assigned;\n};\n\ninline CapacitatedStableMatching\
    \ capacitated_stable_matching(\n    std::span<const std::vector<int>> resident_preference,\n\
    \    std::span<const std::vector<int>> facility_preference,\n    std::span<const\
    \ std::size_t> capacity) {\n    using Id=std::size_t;\n    using Entry=std::pair<int,int>;\n\
    \    constexpr Id limit=std::numeric_limits<int>::max();\n    if(resident_preference.size()>limit\
    \ || facility_preference.size()>limit)\n        throw std::length_error(\"capacitated\
    \ matching size\");\n    const int nr=static_cast<int>(resident_preference.size()),nf=static_cast<int>(facility_preference.size());\n\
    \    if(capacity.size()!=Id(nf)) throw std::invalid_argument(\"wrong capacity\
    \ count\");\n    std::vector<int> stamp(nf,-1);\n    for(int r=0;r<nr;++r) for(int\
    \ f:resident_preference[r]) {\n        if(f<0 || f>=nf) throw std::out_of_range(\"\
    resident preference\");\n        if(stamp[f]==r) throw std::invalid_argument(\"\
    duplicate resident preference\");\n        stamp[f]=r;\n    }\n    std::vector<std::vector<Entry>>\
    \ rank(nf);\n    stamp.assign(nr,-1);\n    for(int f=0;f<nf;++f) {\n        auto&\
    \ table=rank[f];\n        table.reserve(facility_preference[f].size());\n    \
    \    for(int r:facility_preference[f]) {\n            if(r<0 || r>=nr) throw std::out_of_range(\"\
    facility preference\");\n            if(stamp[r]==f) throw std::invalid_argument(\"\
    duplicate facility preference\");\n            stamp[r]=f;\n            table.emplace_back(r,static_cast<int>(table.size()));\n\
    \        }\n        std::sort(table.begin(),table.end());\n    }\n    std::vector<std::priority_queue<Entry>>\
    \ accepted(nf);\n    std::vector<Id> cursor(nr);\n    std::queue<int> free;\n\
    \    for(int r=0;r<nr;++r) free.push(r);\n    CapacitatedStableMatching result{std::vector<int>(nr,-1),std::vector<std::vector<int>>(nf)};\n\
    \    while(!free.empty()) {\n        const int r=free.front();free.pop();\n  \
    \      while(cursor[r]<resident_preference[r].size()) {\n            const int\
    \ f=resident_preference[r][cursor[r]++];\n            if(!capacity[f]) continue;\n\
    \            const auto it=std::lower_bound(rank[f].begin(),rank[f].end(),Entry{r,-1});\n\
    \            if(it==rank[f].end() || it->first!=r) continue;\n            auto&\
    \ holder=accepted[f];\n            if(holder.size()==capacity[f]) {\n        \
    \        if(it->second>=holder.top().first) continue;\n                const int\
    \ drop=holder.top().second;\n                holder.pop();result.resident_match[drop]=-1;free.push(drop);\n\
    \            }\n            holder.emplace(it->second,r);result.resident_match[r]=f;\n\
    \            break;\n        }\n    }\n    for(int f=0;f<nf;++f) {\n        while(!accepted[f].empty())\
    \ {\n            result.assigned[f].push_back(accepted[f].top().second);accepted[f].pop();\n\
    \        }\n        std::reverse(result.assigned[f].begin(),result.assigned[f].end());\n\
    \    }\n    return result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/CapacitatedStableMatching.hpp
  requiredBy:
  - tests/daily_capacity_and_euler.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CapacitatedStableMatching.hpp
layout: document
title: "\u5B9A\u54E1\u4ED8\u304D\u4E8C\u90E8\u5B89\u5B9A\u30DE\u30C3\u30C1\u30F3\u30B0\
  \ (CapacitatedStableMatching)"
---

応募者と受入先の希望順位、および各受入先の定員が与えられる。互いに現在より有利な組を作れる応募者と受入先が残らない割当を求める。

## 問題例

研究室の定員と教員・学生の希望順位に従い、学生にとって最も有利な安定配属を決める。

## API

- `capacitated_stable_matching(resident_preference,facility_preference,capacity)` に希望順の ID 列を渡す。各列は順位の高い順で、同順位・重複なし。
- 相互に列挙した組だけを許可する。片方のリストにあるだけの組は無視する。
  応募者は許可先なら未配属より好み、受入先は許可された応募者を空席より優先する。
- `resident_match[r]` は応募者の配属先 ID、未配属は `-1`。
- `assigned[f]` は受入先が採用した応募者を、その受入先の希望順に並べた列。
- 安定な割当のうち各応募者にとって最良の割当を返す。定員 0 と不完全リスト、空の側を許す。定員が応募者数を超えても構わず、空席数に比例した領域は確保しない。全応募者を配属できるとは限らない。
- 定員列の長さ不一致と同じリスト内の ID 重複は `std::invalid_argument`、範囲外の希望 ID は `std::out_of_range`。定員 0 の受入先についても希望列は検査します。

## 計算量

時間 $O(N+P\log N)$、領域 $O(N+P)$。総人数が $1$ 以下では空でない有効な希望順位列がなく、処理は定数時間。
$N$ は応募者数と受入先数の和、$P$ は両側の希望順位列の総要素数です。 C++20、AVX2 不要です。

応募者が希望順に申し込み、各受入先が定員まで好み順に仮採用する。定員に達したら最も順位が低い仮採用者と比較する。

```cpp
#include "daily/graph/CapacitatedStableMatching.hpp"

#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::vector<int>> applicants{ {0, 1}, {0}, {0} };
    const std::vector<std::vector<int>> facilities{ {2, 1, 0}, {0} };
    const std::vector<std::size_t> quota{2, 1};
    const auto x = capacitated_stable_matching(applicants, facilities, quota);
    assert((x.resident_match == std::vector<int>{1, 0, 0}));
}
```
