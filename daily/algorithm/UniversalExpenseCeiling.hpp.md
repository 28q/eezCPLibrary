---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalExpenseCeiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalExpenseCeiling.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniversalExpenseCeiling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalExpenseCeiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ universal_expense_ceiling(std::vector<std::uint64_t> a,\n                  \
    \                                            std::uint64_t budget) {\n    std::sort(a.begin(),\
    \ a.end());\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        auto x\
    \ = budget / (a.size() - i);\n        if (x < a[i])\n            return x;\n \
    \       budget -= a[i];\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalExpenseCeiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalExpenseCeiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ universal_expense_ceiling(std::vector<std::uint64_t> a,\n                  \
    \                                            std::uint64_t budget) {\n    std::sort(a.begin(),\
    \ a.end());\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        auto x\
    \ = budget / (a.size() - i);\n        if (x < a[i])\n            return x;\n \
    \       budget -= a[i];\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniversalExpenseCeiling.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniversalExpenseCeiling.hpp
layout: document
title: "\u5404\u4EBA\u306B\u5B9F\u8CBB\u3068\u5171\u901A\u4E0A\u9650\u306E\u5C0F\u3055\
  \u3044\u65B9\u3092\u652F\u7D66\u3057\u3001\u4E88\u7B97\u5185\u306E\u6700\u5927\u4E0A\
  \u9650\u3092\u6C42\u3081\u308B"
---

非負の個別交通費 $a_i$ があり、一律の非負整数上限 $x$ を決めて支給額を $\min(a_i,x)$ とする。総支給額が予算以下でなければならない。 最大の有限上限を返し、任意上限で可能なら上限なしを返す。

## API

`universal_expense_ceiling(expenses,budget)`。各実費は非負64ビット。 `nullopt` は全額支給可能なため上限なし。合計の64ビット溢れを生じない。

~~~cpp
#include "daily/algorithm/UniversalExpenseCeiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(universal_expense_ceiling({1,5,8},9)==4 && !universal_expense_ceiling({1,2},3));
}
~~~

## 正当性と計算量

実費の昇順に処理し、残り人数 $s$ で予算残額 $B$ を割る。最小の未処理実費まで全員に支給できなければ $\lfloor B/s\rfloor$ が最大。できればその最小者へ全額を確定し、対象から外せる。

人数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
