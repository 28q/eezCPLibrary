---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalTargetSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalTargetSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/EndRemovalTargetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalTargetSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nstruct TargetEndRemovals {\n    std::size_t left_count,\
    \ right_count;\n};\n// Remove from either end so the sum REMOVED equals target;\
    \ minimize the number removed.\ninline std::optional<TargetEndRemovals> end_removal_target_sum(std::span<const\
    \ int> p,\n                                                               std::int64_t\
    \ target) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"end removal length\");\n    std::int64_t positive\
    \ = 0, negative = 0;\n    for (int x : p) {\n        if (x >= 0)\n           \
    \ positive += x;\n        else\n            negative += x;\n    }\n    if (target\
    \ < negative || target > positive)\n        return std::nullopt;\n    const auto\
    \ need = positive + negative - target;\n    std::map<std::int64_t, std::size_t>\
    \ first;\n    std::optional<TargetEndRemovals> ans;\n    std::size_t best = 0;\n\
    \    std::int64_t sum = 0;\n    for (std::size_t r = 0;; ++r) {\n        first.try_emplace(sum,\
    \ r);\n        auto it = first.find(sum - need);\n        if (it != first.end()\
    \ && (!ans || r - it->second > best)) {\n            best = r - it->second;\n\
    \            ans = TargetEndRemovals{it->second, p.size() - r};\n        }\n \
    \       if (r == p.size())\n            break;\n        sum += p[r];\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalTargetSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalTargetSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nstruct TargetEndRemovals {\n    std::size_t left_count,\
    \ right_count;\n};\n// Remove from either end so the sum REMOVED equals target;\
    \ minimize the number removed.\ninline std::optional<TargetEndRemovals> end_removal_target_sum(std::span<const\
    \ int> p,\n                                                               std::int64_t\
    \ target) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"end removal length\");\n    std::int64_t positive\
    \ = 0, negative = 0;\n    for (int x : p) {\n        if (x >= 0)\n           \
    \ positive += x;\n        else\n            negative += x;\n    }\n    if (target\
    \ < negative || target > positive)\n        return std::nullopt;\n    const auto\
    \ need = positive + negative - target;\n    std::map<std::int64_t, std::size_t>\
    \ first;\n    std::optional<TargetEndRemovals> ans;\n    std::size_t best = 0;\n\
    \    std::int64_t sum = 0;\n    for (std::size_t r = 0;; ++r) {\n        first.try_emplace(sum,\
    \ r);\n        auto it = first.find(sum - need);\n        if (it != first.end()\
    \ && (!ans || r - it->second > best)) {\n            best = r - it->second;\n\
    \            ans = TargetEndRemovals{it->second, p.size() - r};\n        }\n \
    \       if (r == p.size())\n            break;\n        sum += p[r];\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EndRemovalTargetSum.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndRemovalTargetSum.hpp
layout: document
title: "\u4E21\u7AEF\u304B\u3089\u53D6\u3063\u305F\u5408\u8A08\u3092\u6307\u5B9A\u5024\
  \u306B\u5408\u308F\u305B\u308B"
---

符号付き整数列 P の左端または右端を順に消し、消した値の総和をちょうど X にする。 最少削除の左端個数と右端個数。

## API

`eez::daily::end_removal_target_sum(p,target)`

X も負でよい。空の除去・全除去とも可。不能なら std::nullopt。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndRemovalTargetSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,4,2,3};
    auto a=end_removal_target_sum(p,5);
    assert(a && a->left_count==0 && a->right_count==2);
}
~~~

## 成立する理由

削除後には一つの連続区間だけが残り、その和は全和から X を引いた値。残す区間を最長化すれば削除回数が最少になる。各右端で必要な接頭辞和の最早位置を辞書から引く。負数が混在しても二分探索やスライドの単調性を仮定しない。
