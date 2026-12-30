---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FundedProjectSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FundedProjectSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/FundedProjectSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FundedProjectSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FundedProjectPlan{std::uint64_t\
    \ capital;std::vector<std::size_t> order;};\ninline FundedProjectPlan select_funded_projects(std::span<const\
    \ std::pair<std::uint64_t,std::uint64_t>> projects,std::uint64_t capital,std::size_t\
    \ k){\n    std::vector<std::size_t> ids(projects.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return projects[i].first<projects[j].first;});\n\
    \    std::priority_queue<std::pair<std::uint64_t,std::size_t>> pq;std::size_t\
    \ i=0;FundedProjectPlan out{capital,{}};\n    while(k--){\n        while(i<ids.size()\
    \ && projects[ids[i]].first<=out.capital){pq.emplace(projects[ids[i]].second,ids[i]);++i;}\n\
    \        if(pq.empty()||!pq.top().first)break;\n        auto [gain,j]=pq.top();pq.pop();\n\
    \        if(gain>std::numeric_limits<std::uint64_t>::max()-out.capital)throw std::overflow_error(\"\
    project capital\");\n        out.capital+=gain;out.order.push_back(j);\n    }return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FundedProjectSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FundedProjectSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FundedProjectPlan{std::uint64_t\
    \ capital;std::vector<std::size_t> order;};\ninline FundedProjectPlan select_funded_projects(std::span<const\
    \ std::pair<std::uint64_t,std::uint64_t>> projects,std::uint64_t capital,std::size_t\
    \ k){\n    std::vector<std::size_t> ids(projects.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return projects[i].first<projects[j].first;});\n\
    \    std::priority_queue<std::pair<std::uint64_t,std::size_t>> pq;std::size_t\
    \ i=0;FundedProjectPlan out{capital,{}};\n    while(k--){\n        while(i<ids.size()\
    \ && projects[ids[i]].first<=out.capital){pq.emplace(projects[ids[i]].second,ids[i]);++i;}\n\
    \        if(pq.empty()||!pq.top().first)break;\n        auto [gain,j]=pq.top();pq.pop();\n\
    \        if(gain>std::numeric_limits<std::uint64_t>::max()-out.capital)throw std::overflow_error(\"\
    project capital\");\n        out.capital+=gain;out.order.push_back(j);\n    }return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FundedProjectSelection.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FundedProjectSelection.hpp
layout: document
title: "\u8CC7\u672C\u4E0B\u9650\u3068\u975E\u8CA0\u5897\u5206\u306E\u3042\u308B K\
  \ \u64CD\u4F5C\u4EE5\u4E0B\u306E\u6700\u5927\u5230\u9054\u5024"
---

各事業には必要資金と非負の純利益がある。着手時の資金は減らず、完了後に利益がそのまま加わる。 初期資金から高々 $K$ 件を選び最終資金を最大化する。

## API

`select_funded_projects(projects,capital,k)` に `(必要資金,利益)` の列を渡す。結果の `capital` は最終額、`order` は実行する元添字。結果が64ビットに収まらなければ `overflow_error`。

~~~cpp
#include "daily/algorithm/FundedProjectSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint64_t>> a{ {0,1},{1,2},{1,3} };
    assert(select_funded_projects(a,0,2).capital==4);
}
~~~

## 正当性と計算量

現在可能な事業のうち最大利益のものを先に選べば以降の可用事業集合は小さくならない。この事業が後にある解なら順序交換し、ない解なら先頭を置換できる。必要資金で整列して、着手可能な事業をヒープに移す。利益 0 だけなら以降の資金も増えない。

時間 $O(N\log N)$、空間 $O(N)$。
