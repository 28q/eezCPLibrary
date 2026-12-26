---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDoublingExponents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDoublingExponents.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedDoublingExponents.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDoublingExponents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDoublingExponents.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct OrderedDoublingPlan {\n  std::int64_t operations = 0;\n  std::vector<std::int64_t>\
    \ exponent;\n};\ninline OrderedDoublingPlan ordered_doubling_exponents(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  OrderedDoublingPlan\
    \ out;\n  std::int64_t e = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n \
    \   if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive entry\"\
    );\n    }\n    if (i) {\n      std::uint64_t u = a[i - 1], v = a[i];\n      int\
    \ d = static_cast<int>(std::bit_width(u)) - static_cast<int>(std::bit_width(v));\n\
    \      if (d >= 0 ? ((v << d) < u) : (v < (u << (-d)))) {\n        ++d;\n    \
    \  }\n      e = std::max<std::int64_t>(0, e + d);\n    }\n    if (e > std::numeric_limits<std::int64_t>::max()\
    \ - out.operations) {\n      throw std::overflow_error(\"doubling count\");\n\
    \    }\n    out.operations += e;\n    out.exponent.push_back(e);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDoublingExponents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDoublingExponents.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct OrderedDoublingPlan {\n  std::int64_t operations = 0;\n  std::vector<std::int64_t>\
    \ exponent;\n};\ninline OrderedDoublingPlan ordered_doubling_exponents(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  OrderedDoublingPlan\
    \ out;\n  std::int64_t e = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n \
    \   if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive entry\"\
    );\n    }\n    if (i) {\n      std::uint64_t u = a[i - 1], v = a[i];\n      int\
    \ d = static_cast<int>(std::bit_width(u)) - static_cast<int>(std::bit_width(v));\n\
    \      if (d >= 0 ? ((v << d) < u) : (v < (u << (-d)))) {\n        ++d;\n    \
    \  }\n      e = std::max<std::int64_t>(0, e + d);\n    }\n    if (e > std::numeric_limits<std::int64_t>::max()\
    \ - out.operations) {\n      throw std::overflow_error(\"doubling count\");\n\
    \    }\n    out.operations += e;\n    out.exponent.push_back(e);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedDoublingExponents.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedDoublingExponents.hpp
layout: document
title: "\u70B9\u500D\u5897\u3067\u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B\u6700\u5C11\
  \u6307\u6570\u5217\u3092\u51FA\u529B\u3059\u308B"
---

正整数列の一つの値を選び二倍にできる。全体を非減少にする最少操作回数と各点で二倍にする回数を求める。

## API

`eez::daily::ordered_doubling_exponents(a)`

最少総数と、実際の巨大整数を作らずに表す各位置の指数。 入力は正の int。最少総数が int64_t を超えたら overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（固定幅整数）。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedDoublingExponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_doubling_exponents({8,3,2}); assert(p.operations==5);
}
~~~

## 成立する理由

先頭から前の値以上になる最小指数を選べば、後続の制限も最も弱い。隣接する元の値のビット長の差から必要な指数差を二候補に絞り、整数比較で正確に切り上げる。

**関連問題：** [CF1883E](https://codeforces.com/contest/1883/problem/E)
