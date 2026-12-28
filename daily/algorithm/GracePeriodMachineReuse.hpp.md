---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GracePeriodMachineReuse.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GracePeriodMachineReuse.hpp
  bundledCode: "#line 2 \"daily/algorithm/GracePeriodMachineReuse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GracePeriodMachineReuse.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::size_t grace_period_machine_reuse(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> visits,\n                                              std::uint32_t\
    \ grace) {\n    using U = std::uint64_t;\n    std::sort(visits.begin(), visits.end());\n\
    \    std::priority_queue<U, std::vector<U>, std::greater<>> q;\n    std::size_t\
    \ z = 0;\n    for (auto [a, d] : visits) {\n        if (!d)\n            throw\
    \ std::invalid_argument(\"zero duration\");\n        while (!q.empty() && q.top()\
    \ + grace < a)\n            q.pop();\n        if (!q.empty() && q.top() <= a)\
    \ {\n            ++z;\n            q.pop();\n        }\n        q.push(U(a) +\
    \ d);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GracePeriodMachineReuse.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GracePeriodMachineReuse.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::size_t grace_period_machine_reuse(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> visits,\n                                              std::uint32_t\
    \ grace) {\n    using U = std::uint64_t;\n    std::sort(visits.begin(), visits.end());\n\
    \    std::priority_queue<U, std::vector<U>, std::greater<>> q;\n    std::size_t\
    \ z = 0;\n    for (auto [a, d] : visits) {\n        if (!d)\n            throw\
    \ std::invalid_argument(\"zero duration\");\n        while (!q.empty() && q.top()\
    \ + grace < a)\n            q.pop();\n        if (!q.empty() && q.top() <= a)\
    \ {\n            ++z;\n            q.pop();\n        }\n        q.push(U(a) +\
    \ d);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GracePeriodMachineReuse.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GracePeriodMachineReuse.hpp
layout: document
title: "\u4F7F\u7528\u5F8C\u306E\u6E96\u5099\u72B6\u614B\u304C\u7336\u4E88\u6642\u9593\
  \u3060\u3051\u7D9A\u304F\u8A2D\u5099\u306B\u4E88\u7D04\u3092\u5272\u308A\u5F53\u3066\
  \u3001\u518D\u6E96\u5099\u3092\u6E1B\u3089\u3059"
---

各予約は決まった時刻に始まり一定時間だけ設備を独占する。直前の利用が終了し、猶予を過ぎていない設備を使えば再準備がいらない。 再準備を省ける最大の予約件数を返す。

## API

`grace_period_machine_reuse(visits,grace)`。予約は(開始,正の所要時間)の非負32ビット、終了・猶予終了ちょうどの再利用は許す。

~~~cpp
#include "daily/algorithm/GracePeriodMachineReuse.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>v{ {1,2},{5,2},{8,3} };assert(grace_period_machine_reuse(v,2)==2);
}
~~~

## 正当性と計算量

開始時刻順に見て、再利用できるもののうち最も早く終了した設備を選ぶ。別の利用可能な設備を使った解と交換しても、後で期限がより長く残る方を使えるので不利にならない。

時間 $O(N\log(N+2))$、空間 $O(N)$。
