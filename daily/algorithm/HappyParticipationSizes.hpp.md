---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HappyParticipationSizes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HappyParticipationSizes.hpp
  bundledCode: "#line 2 \"daily/algorithm/HappyParticipationSizes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HappyParticipationSizes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> happy_participation_sizes(std::span<const\
    \ std::int32_t> thresholds){\n    if(thresholds.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"participants\");\n    std::vector<std::int32_t>a(thresholds.begin(),thresholds.end());std::sort(a.begin(),a.end());std::vector<std::size_t>\
    \ out;\n    for(std::size_t k=0;;++k){auto n=std::int64_t(k);if((!k||a[k-1]<n)&&(k==a.size()||n<a[k]))out.push_back(k);if(k==a.size())break;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HappyParticipationSizes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HappyParticipationSizes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> happy_participation_sizes(std::span<const\
    \ std::int32_t> thresholds){\n    if(thresholds.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"participants\");\n    std::vector<std::int32_t>a(thresholds.begin(),thresholds.end());std::sort(a.begin(),a.end());std::vector<std::size_t>\
    \ out;\n    for(std::size_t k=0;;++k){auto n=std::int64_t(k);if((!k||a[k-1]<n)&&(k==a.size()||n<a[k]))out.push_back(k);if(k==a.size())break;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HappyParticipationSizes.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HappyParticipationSizes.hpp
layout: document
title: "\u95BE\u5024\u306B\u3088\u3063\u3066\u9078\u629E\u53EF\u5426\u304C\u6C7A\u307E\
  \u308B\u90E8\u5206\u96C6\u5408\u30B5\u30A4\u30BA\u306E\u5217\u6319"
---

各人にしきい値がある。参加者は参加人数が自分の値より大きいときだけ、不参加者は参加人数が自分の値より小さいときだけ満足する。 全員が満足できる参加人数を昇順に返す。

## API

`happy_participation_sizes(thresholds)` は人数の列を返す。人数は非負32ビット、しきい値は符号付き32ビット。各解 $k$ の参加者はしきい値が $k$ 未満の人に一意に決まる。

~~~cpp
#include "daily/algorithm/HappyParticipationSizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1}; assert((happy_participation_sizes(a)==std::vector<std::size_t>{0,2}));
}
~~~

## 正当性と計算量

$k$ 人の場合、しきい値 $k$ と等しい人は参加・不参加のどちらでも不満。他はしきい値が $k$ 未満の人だけを参加させればよい。この人の数が $k$ で、同値がない条件を整列後の左右の境界で調べる。

時間 $O(N\log N)$、空間 $O(N)$。
