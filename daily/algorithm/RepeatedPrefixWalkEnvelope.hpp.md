---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedPrefixWalkEnvelope.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RepeatedPrefixWalkEnvelope {\n  std::int64_t low, high, final;\n};\ninline\
    \ RepeatedPrefixWalkEnvelope repeated_prefix_walk_envelope(const std::vector<int>\
    \ &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"walk too long\");\n  }\n  auto add =\
    \ [](I a, I b) {\n    if ((b > 0 && a > std::numeric_limits<I>::max() - b) ||\n\
    \        (b < 0 && a < std::numeric_limits<I>::min() - b)) {\n      throw std::overflow_error(\"\
    coordinate overflow\");\n    }\n    return a + b;\n  };\n  I sum = 0, mn = 0,\
    \ mx = 0;\n  RepeatedPrefixWalkEnvelope q{0, 0, 0};\n  for (int v : a) {\n   \
    \ sum += v;\n    mn = std::min(mn, sum);\n    mx = std::max(mx, sum);\n    q.low\
    \ = std::min(q.low, add(q.final, mn));\n    q.high = std::max(q.high, add(q.final,\
    \ mx));\n    q.final = add(q.final, sum);\n  }\n  return q;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
layout: document
title: "\u5404\u63A5\u982D\u8F9E\u3092\u9806\u306B\u305F\u3069\u308B\u6B69\u884C\u306E\
  \u6700\u5C0F\u30FB\u6700\u5927\u5EA7\u6A19\u3092\u6C42\u3081\u308B"
---

整数の変位列が与えられる。長さ $1,2,\ldots,N$ の各接頭辞を順に、直前の終点から実行する。全行程の最小座標・最大座標・終点を求める。

## API

`eez::daily::repeated_prefix_walk_envelope(steps)`

開始位置 0 を含む三つの座標を、全行程を展開せずに返す。 途中の座標が int64_t の範囲外なら overflow_error。空列の三座標は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixWalkEnvelope.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=repeated_prefix_walk_envelope({2,-1,-2}); assert(q.high==5 && q.final==2);
}
~~~

## 成立する理由

その回の部分歩行の最小・最大変位は元列の累積和の最小・最大値である。これを回の開始座標に足し、次の開始座標はその接頭辞の合計だけ移す。

**関連問題：** [ABC182D](https://atcoder.jp/contests/abc182/tasks/abc182_d)
