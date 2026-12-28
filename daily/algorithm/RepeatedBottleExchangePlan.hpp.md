---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedBottleExchangePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedBottleExchangePlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedBottleExchangePlan.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedBottleExchangePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedBottleExchangePlan.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct BottleExchangePlan {\n  std::uint64_t\
    \ exchanges, remaining;\n  std::vector<std::uint64_t> times;\n};\ninline BottleExchangePlan\n\
    repeated_bottle_exchange_plan(std::uint64_t held, const std::vector<std::pair<int,\
    \ int>> &offers) {\n  using U = std::uint64_t;\n  if (offers.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many offers\");\n  }\n  for (auto\
    \ [need, back] : offers) {\n    if (need <= 0 || back < 0 || need <= back) {\n\
    \      throw std::invalid_argument(\"exchange must consume net positive bottles\"\
    );\n    }\n  }\n  std::vector<int> order(offers.size());\n  std::iota(order.begin(),\
    \ order.end(), 0);\n  std::sort(order.begin(), order.end(), [&](int i, int j)\
    \ {\n    auto [a, b] = offers[i];\n    auto [c, d] = offers[j];\n    return std::pair{a\
    \ - b, a} < std::pair{c - d, c};\n  });\n  BottleExchangePlan out{0, held, std::vector<U>(offers.size())};\n\
    \  for (int i : order) {\n    auto [a, b] = offers[i];\n    U fee = U(a - b);\n\
    \    if (out.remaining < U(a)) {\n      continue;\n    }\n    U num = (out.remaining\
    \ - U(a)) / fee + 1;\n    out.times[i] = num;\n    out.remaining -= num * fee;\n\
    \    out.exchanges += num;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedBottleExchangePlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedBottleExchangePlan.hpp
layout: document
title: "\u6D88\u8CBB\u3068\u8FD4\u5374\u306E\u7570\u306A\u308B\u4EA4\u63DB\u3092\u884C\
  \u3048\u308B\u6700\u5927\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

保有個数と交換規則 $(A_i,B_i)$ が与えられる。高々保有数の $A_i$ 個を渡して $B_i<A_i$ 個取り戻す交換を繰り返す。最多交換回数を求める。

## API

`eez::daily::repeated_bottle_exchange_plan(held,offers)`

exchanges、remaining、各規則の使用回数 times。 初期在庫は uint64。必要数は正、返却数は0以上。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 規則数 $M$ に対して $O(M\log M)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedBottleExchangePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=repeated_bottle_exchange_plan(8,{ {5,4},{3,0} }); assert(q.exchanges==5 && q.remaining==1);
}
~~~

## 成立する理由

使える規則のうち純減が最小のものを選べば、交換後の保有数を最大に保てる。使用不能になった規則はもう復活しないため、純減順に同じ規則を商でまとめて適用する。

**関連問題：** [ABC415D](https://atcoder.jp/contests/abc415/tasks/abc415_d)
