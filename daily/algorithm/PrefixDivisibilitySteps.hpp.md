---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixDivisibilitySteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixDivisibilitySteps.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixDivisibilitySteps.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixDivisibilitySteps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixDivisibilitySteps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixDivisibilityPlan\
    \ {\n  std::int64_t total;\n  std::vector<int> uses;\n};\ninline PrefixDivisibilityPlan\
    \ prefix_divisibility_steps(const std::vector<int> &a,\n                     \
    \                                   const std::vector<int> &div) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.size() != div.size())\
    \ {\n    throw std::invalid_argument(\"different lengths\");\n  }\n  PrefixDivisibilityPlan\
    \ p{0, std::vector<int>(a.size())};\n  for (int i = static_cast<int>(a.size())\
    \ - 1; i >= 0; --i) {\n    if (div[i] <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive divisor\");\n    }\n    auto rem = (a[i] + p.total) % div[i];\n  \
    \  p.uses[i] = static_cast<int>((div[i] - rem) % div[i]);\n    p.total += p.uses[i];\n\
    \  }\n  return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixDivisibilitySteps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixDivisibilitySteps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixDivisibilityPlan\
    \ {\n  std::int64_t total;\n  std::vector<int> uses;\n};\ninline PrefixDivisibilityPlan\
    \ prefix_divisibility_steps(const std::vector<int> &a,\n                     \
    \                                   const std::vector<int> &div) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.size() != div.size())\
    \ {\n    throw std::invalid_argument(\"different lengths\");\n  }\n  PrefixDivisibilityPlan\
    \ p{0, std::vector<int>(a.size())};\n  for (int i = static_cast<int>(a.size())\
    \ - 1; i >= 0; --i) {\n    if (div[i] <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive divisor\");\n    }\n    auto rem = (a[i] + p.total) % div[i];\n  \
    \  p.uses[i] = static_cast<int>((div[i] - rem) % div[i]);\n    p.total += p.uses[i];\n\
    \  }\n  return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixDivisibilitySteps.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixDivisibilitySteps.hpp
layout: document
title: "\u5404\u70B9\u304C\u6307\u5B9A\u6570\u306E\u500D\u6570\u306B\u306A\u308B\u307E\
  \u3067\u63A5\u982D\u8F9E\u3092\u52A0\u7B97\u3059\u308B"
---

接頭辞を選び、含まれる全要素に 1 加える。各位置の値がそれぞれに指定された正整数で割り切れるようにする最少回数を求める。

## API

`eez::daily::prefix_divisibility_steps(a, divisors)`

最小総手数と、各接頭辞に加える回数。 負の初期値も可。長さ不一致や正でない除数は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixDivisibilitySteps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prefix_divisibility_steps({3,4},{5,3}); assert(p.total==2);
}
~~~

## 成立する理由

右から見ると、その位置を今後動かせる接頭辞の回数は、右隣までに必要だった累計回数以上となる。その下限以上で指定剰余に合う最小の累計を採る。この丸め上げは下限に関して単調なので、より大きな累計を選んでも左側の最終必要回数を改善できない。

**関連問題：** [AGC009A](https://atcoder.jp/contests/agc009/tasks/agc009_a)
