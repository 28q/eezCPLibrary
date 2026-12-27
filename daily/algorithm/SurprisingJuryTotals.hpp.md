---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SurprisingJuryTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurprisingJuryTotals.hpp
  bundledCode: "#line 2 \"daily/algorithm/SurprisingJuryTotals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SurprisingJuryTotals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ surprising_jury_totals(std::span<const unsigned> totals, std::size_t s,\n  \
    \                                                       unsigned p) {\n    std::array<std::array<int,\
    \ 2>, 31> t;\n    for (auto &x : t)\n        x = {-1, -1};\n    for (unsigned\
    \ a = 0; a <= 10; ++a)\n        for (unsigned b = a; b <= std::min(10u, a + 2);\
    \ ++b)\n            for (unsigned c = b; c <= std::min(10u, a + 2); ++c) {\n \
    \               auto &v = t[a + b + c][c - a == 2];\n                v = std::max(v,\
    \ int(c >= p));\n            }\n    std::size_t good = 0, possible = 0, improve\
    \ = 0;\n    for (auto total : totals) {\n        if (total > 30)\n           \
    \ throw std::out_of_range(\"jury total\");\n        auto z = t[total];\n     \
    \   good += z[0];\n        possible += z[1] >= 0;\n        improve += z[1] > z[0];\n\
    \    }\n    if (s > possible)\n        return std::nullopt;\n    return good +\
    \ std::min(s, improve);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurprisingJuryTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SurprisingJuryTotals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ surprising_jury_totals(std::span<const unsigned> totals, std::size_t s,\n  \
    \                                                       unsigned p) {\n    std::array<std::array<int,\
    \ 2>, 31> t;\n    for (auto &x : t)\n        x = {-1, -1};\n    for (unsigned\
    \ a = 0; a <= 10; ++a)\n        for (unsigned b = a; b <= std::min(10u, a + 2);\
    \ ++b)\n            for (unsigned c = b; c <= std::min(10u, a + 2); ++c) {\n \
    \               auto &v = t[a + b + c][c - a == 2];\n                v = std::max(v,\
    \ int(c >= p));\n            }\n    std::size_t good = 0, possible = 0, improve\
    \ = 0;\n    for (auto total : totals) {\n        if (total > 30)\n           \
    \ throw std::out_of_range(\"jury total\");\n        auto z = t[total];\n     \
    \   good += z[0];\n        possible += z[1] >= 0;\n        improve += z[1] > z[0];\n\
    \    }\n    if (s > possible)\n        return std::nullopt;\n    return good +\
    \ std::min(s, improve);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SurprisingJuryTotals.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SurprisingJuryTotals.hpp
layout: document
title: "\u4F8B\u5916\u7684\u306A\u70B9\u5DEE\u306E\u4EBA\u6570\u3092\u3061\u3087\u3046\
  \u3069\u6307\u5B9A\u3057\u3001\u6700\u9AD8\u70B9\u306E\u57FA\u6E96\u3092\u6E80\u305F\
  \u3059\u4EBA\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

各人に三つの整数点（0から10）が付き、合計だけが与えられる。点差は最大2で、最大と最小の差が2の人をちょうど $S$ 人とする。 三点中の最高点が基準 $P$ 以上になる人数の最大値を返す。

## API

`surprising_jury_totals(totals,s,p)`。合計は0..30。例外人数が実現できないなら `nullopt`。閾値10超は全員未達。

~~~cpp
#include "daily/algorithm/SurprisingJuryTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{15,13,11}; assert(surprising_jury_totals(a,1,5)==3 && !surprising_jury_totals(a,4,5));
}
~~~

## 正当性と計算量

三点の全組を定数個調べ、合計ごとに通常と例外それぞれで閾値達成可能かを得る。通常の得点から例外に切り替えたとき増える達成人数を計算し、可能な人から増分上位 $S$ 人を採用する。

人数 $N$ に対し時間 $O(N)$、空間 $O(1)$（点域0..10）。
