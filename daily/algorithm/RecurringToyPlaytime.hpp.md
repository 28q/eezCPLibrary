---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecurringToyPlaytime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurringToyPlaytime.hpp
  bundledCode: "#line 2 \"daily/algorithm/RecurringToyPlaytime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RecurringToyPlaytime.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RecurringToyPlan {\n    std::size_t removed;\n    std::optional<std::uint64_t>\
    \ duration;\n};\ninline RecurringToyPlan\nrecurring_toy_playtime(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> toys) {\n    using U = std::uint64_t;\n\
    \    if (toys.empty() || toys.size() > 1000000)\n        throw std::invalid_argument(\"\
    nonempty bounded toy list\");\n    U sum = 0;\n    for (auto x : toys) {\n   \
    \     if (!x.first)\n            throw std::invalid_argument(\"positive play time\"\
    );\n        sum += x.first;\n    }\n    U repeat = 0;\n    std::size_t removed\
    \ = 0;\n    RecurringToyPlan best{0, sum};\n    std::priority_queue<std::pair<U,\
    \ std::uint32_t>> h;\n    for (auto [e, r] : toys) {\n        h.emplace(U(e) +\
    \ r, e);\n        repeat += e;\n        while (!h.empty() && h.top().first > sum)\
    \ {\n            U t = h.top().second;\n            h.pop();\n            sum\
    \ -= t;\n            repeat -= t;\n            ++removed;\n        }\n       \
    \ U total = sum + repeat;\n        if (total > *best.duration)\n            best\
    \ = {removed, total};\n    }\n    if (!h.empty())\n        return {removed, std::nullopt};\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurringToyPlaytime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecurringToyPlaytime.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RecurringToyPlan {\n    std::size_t removed;\n    std::optional<std::uint64_t>\
    \ duration;\n};\ninline RecurringToyPlan\nrecurring_toy_playtime(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> toys) {\n    using U = std::uint64_t;\n\
    \    if (toys.empty() || toys.size() > 1000000)\n        throw std::invalid_argument(\"\
    nonempty bounded toy list\");\n    U sum = 0;\n    for (auto x : toys) {\n   \
    \     if (!x.first)\n            throw std::invalid_argument(\"positive play time\"\
    );\n        sum += x.first;\n    }\n    U repeat = 0;\n    std::size_t removed\
    \ = 0;\n    RecurringToyPlan best{0, sum};\n    std::priority_queue<std::pair<U,\
    \ std::uint32_t>> h;\n    for (auto [e, r] : toys) {\n        h.emplace(U(e) +\
    \ r, e);\n        repeat += e;\n        while (!h.empty() && h.top().first > sum)\
    \ {\n            U t = h.top().second;\n            h.pop();\n            sum\
    \ -= t;\n            repeat -= t;\n            ++removed;\n        }\n       \
    \ U total = sum + repeat;\n        if (total > *best.duration)\n            best\
    \ = {removed, total};\n    }\n    if (!h.empty())\n        return {removed, std::nullopt};\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecurringToyPlaytime.hpp
  requiredBy:
  - tests/multiset_expansion_18.cpp
  - tests/multiset_expansion_18_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecurringToyPlaytime.hpp
layout: document
title: "\u4F11\u6B62\u6642\u9593\u306E\u5FC5\u8981\u306A\u304A\u3082\u3061\u3083\u3092\
  \u9593\u5F15\u304D\u3001\u4E00\u5468\u9806\u3092\u7E70\u308A\u8FD4\u305B\u308B\u6642\
  \u9593\u3092\u6700\u5927\u5316\u3059\u308B"
---

各おもちゃには一回の遊び時間 $E_i$ と、遊び終えてから再使用までの最短待ち時間 $R_i$ がある。いくつか捨て、残りを元順で一周ずつ繰り返す。次のおもちゃが間に合わなければ終了する。 可能なら無限に遊ぶ最少廃棄数、そうでなければ最長の遊び時間とその最少廃棄数を返す。

## API

`recurring_toy_playtime(toys)`。$1\le N\le10^6$、各遊び時間は正、待ち時間は非負の32ビット整数。結果の `duration==nullopt` は無限を表す。

~~~cpp
#include "daily/algorithm/RecurringToyPlaytime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {5,10},{10,3} }; auto z=recurring_toy_playtime(a); assert(!z.duration && z.removed==0);
}
~~~

## 正当性と計算量

一周の時間を $S$ とすると、二周目で再使用できる条件は $E_i+R_i\le S$。二周目のどの接頭辞まで続けるかを順に伸ばし、通過させる必要があるのに条件違反のおもちゃを大きい $E_i+R_i$ から除く。違反は他を除いても解消しないので削除は強制。それ以外を残すと $S$ と通過済み時間がともに最大。各接頭辞で一周時間と通過済み時間を合わせて比較し、最後まで非空で通過できれば無限になる。

時間 $O(N\log N)$、空間 $O(N)$。
