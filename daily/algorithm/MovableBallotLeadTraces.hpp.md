---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MovableBallotLeadTraces.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableBallotLeadTraces.hpp
  bundledCode: "#line 2 \"daily/algorithm/MovableBallotLeadTraces.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableBallotLeadTraces.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string_view>\n\nnamespace\
    \ eez::daily {\ninline std::size_t movable_ballot_lead_traces(std::string_view\
    \ fixed, char movable) {\n    if (fixed.size() > 1000000000)\n        throw std::length_error(\"\
    ballot count\");\n    auto v = [](char c) {\n        if (c == 'A')\n         \
    \   return 1;\n        if (c == 'B')\n            return -1;\n        throw std::invalid_argument(\"\
    A or B\");\n    };\n    auto sign = [](int x) { return (x > 0) - (x < 0); };\n\
    \    int add = v(movable), d = 0;\n    std::size_t ans = 1;\n    for (auto c :\
    \ fixed) {\n        auto q = v(c);\n        ans += sign(d + add) != sign(d + q);\n\
    \        d += q;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableBallotLeadTraces.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovableBallotLeadTraces.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string_view>\n\nnamespace\
    \ eez::daily {\ninline std::size_t movable_ballot_lead_traces(std::string_view\
    \ fixed, char movable) {\n    if (fixed.size() > 1000000000)\n        throw std::length_error(\"\
    ballot count\");\n    auto v = [](char c) {\n        if (c == 'A')\n         \
    \   return 1;\n        if (c == 'B')\n            return -1;\n        throw std::invalid_argument(\"\
    A or B\");\n    };\n    auto sign = [](int x) { return (x > 0) - (x < 0); };\n\
    \    int add = v(movable), d = 0;\n    std::size_t ans = 1;\n    for (auto c :\
    \ fixed) {\n        auto q = v(c);\n        ans += sign(d + add) != sign(d + q);\n\
    \        d += q;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MovableBallotLeadTraces.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MovableBallotLeadTraces.hpp
layout: document
title: "\u4E00\u7968\u3060\u3051\u3092\u597D\u304D\u306A\u4F4D\u7F6E\u306B\u633F\u305B\
  \u308B\u958B\u7968\u3067\u3001\u9014\u4E2D\u512A\u52E2\u306E\u767A\u8868\u5217\u306E\
  \u7A2E\u985E\u6570\u3092\u6C42\u3081\u308B"
---

A票・B票が固定順に並び、もう一枚だけ自由な位置に挿入できる。開票ごとにA優勢、B優勢、同点のどれかを発表する。 挿入位置をすべて変えたときの相異なる発表列の数を返す。

## API

`movable_ballot_lead_traces(fixed,movable)`。票の文字はAかB。固定票が空なら発表列は一種類。

~~~cpp
#include "daily/algorithm/MovableBallotLeadTraces.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(movable_ballot_lead_traces("ABB",'A')==3);
}
~~~

## 正当性と計算量

自由票を左から右へ一票ずつ越えて動かす。隣り合う二票を交換すると、一票目の直後以外はすべて同じ。そこだけの優勢が変われば新しい列で、この位置の発表は以後二度と変わらないため過去の列に戻らない。固定接頭辞の得票差からその一箇所の変化だけを数える。

時間 $O(N)$、空間 $O(1)$。
