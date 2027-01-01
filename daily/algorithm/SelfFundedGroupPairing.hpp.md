---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SelfFundedGroupPairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfFundedGroupPairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/SelfFundedGroupPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SelfFundedGroupPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,\
    \ std::size_t>>\nself_funded_group_pairing(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    std::vector<std::pair<std::int64_t, std::size_t>>\
    \ v;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        v.emplace_back(std::int64_t(a[i].second)\
    \ - a[i].first, i);\n    std::sort(v.begin(), v.end());\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    std::size_t l = 0, r = v.size();\n    while (r - l >=\
    \ 2) {\n        if (v[l].first + v[r - 1].first >= 0) {\n            --r;\n  \
    \          z.emplace_back(v[l].second, v[r].second);\n        }\n        ++l;\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfFundedGroupPairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SelfFundedGroupPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,\
    \ std::size_t>>\nself_funded_group_pairing(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    std::vector<std::pair<std::int64_t, std::size_t>>\
    \ v;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        v.emplace_back(std::int64_t(a[i].second)\
    \ - a[i].first, i);\n    std::sort(v.begin(), v.end());\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    std::size_t l = 0, r = v.size();\n    while (r - l >=\
    \ 2) {\n        if (v[l].first + v[r - 1].first >= 0) {\n            --r;\n  \
    \          z.emplace_back(v[l].second, v[r].second);\n        }\n        ++l;\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SelfFundedGroupPairing.hpp
  requiredBy:
  - tests/multiset_expansion_38.cpp
  - tests/multiset_expansion_38_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SelfFundedGroupPairing.hpp
layout: document
title: "\u5404\u7D44\u306E\u5DEE\u5206\u7DCF\u548C\u304C\u975E\u8CA0\u3068\u306A\u308B\
  \u30B5\u30A4\u30BA2\u4EE5\u4E0A\u306E\u4E92\u3044\u306B\u7D20\u306A\u7D44\u6570\u6700\
  \u5927\u5316"
---

各参加者は費用と予算を一つずつ持つ。参加しない人がいてよい。各班では全員の予算合計が費用合計以上でなければならない。 二人以上の班の最大数と、それを達成する二人組の元添字列を返す。

## API

`self_funded_group_pairing(members)`。各組は(費用,予算)で非負32ビット。班数は返り値の長さ。

~~~cpp
#include "daily/algorithm/SelfFundedGroupPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {6,1},{1,6},{4,4} };assert(self_funded_group_pairing(a).size()==1);
}
~~~

## 正当性と計算量

総余剰が非負な二人以上の班には、上位二人を取れば非負のペアがあるので、各班を一組へ縮められる。余剰順で最小と最大を足して不足するなら最小の人は誰とも組めない。組めるなら、二端を組ませるように他の二組を交換しても組数を保てる。

時間 $O(N\log N)$、空間 $O(N)$。
