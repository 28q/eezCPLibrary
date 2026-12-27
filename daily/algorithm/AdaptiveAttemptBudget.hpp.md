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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveAttemptBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveAttemptBudget.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdaptiveAttemptBudget.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveAttemptBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveAttemptBudget.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline long double adaptive_attempt_budget(const std::vector<std::array<int, 3>>\
    \ &tasks,\n                                           int budget) {\n  if (budget\
    \ < 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  for (auto\
    \ [s, c, p] : tasks) {\n    if (s < 0 || c <= 0 || p < 0 || p > 100) {\n     \
    \ throw std::invalid_argument(\"invalid task\");\n    }\n  }\n  if (tasks.size()\
    \ > 20) {\n    throw std::length_error(\"too many tasks\");\n  }\n  int masks\
    \ = 1 << tasks.size();\n  std::int64_t width = std::int64_t(budget) + 1;\n  if\
    \ (width * masks > 8000000) {\n    throw std::length_error(\"attempt table too\
    \ large\");\n  }\n  std::vector<long double> v(std::size_t(width * masks), 0);\n\
    \  auto get = [&](int b, int mask) -> long double & { return v[std::size_t(b)\
    \ * masks + mask]; };\n  for (int b = 1; b <= budget; ++b) {\n    for (int mask\
    \ = 0; mask < masks; ++mask) {\n      for (int j = 0; j < int(tasks.size()); ++j)\
    \ {\n        if (!(mask >> j & 1)) {\n          auto [s, c, p] = tasks[j];\n \
    \         if (c <= b) {\n            long double win = s + get(b - c, mask | (1\
    \ << j)), lose = get(b - c, mask);\n            get(b, mask) = std::max(get(b,\
    \ mask), (win * p + lose * (100 - p)) / 100);\n          }\n        }\n      }\n\
    \    }\n  }\n  return get(budget, 0);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdaptiveAttemptBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdaptiveAttemptBudget.hpp
layout: document
title: "\u7D50\u679C\u3092\u898B\u3066\u6B21\u306E\u6311\u6226\u3092\u9078\u3076\u3068\
  \u304D\u306E\u6700\u5927\u671F\u5F85\u5F97\u70B9\u3092\u6C42\u3081\u308B"
---

得点・1回の費用・成功率が公開された課題列と予算が与えられる。挑戦結果を見て次の課題を選び、同じ課題の得点は一度だけ受け取るときの最大期待得点を求める。

## API

`eez::daily::adaptive_attempt_budget(tasks,budget)`

最適期待値を long double で返す。未成功の課題への再挑戦を許す。 課題は {非負得点,正の費用,成功率の整数%}。$N\le20$、予算非負、実装は最大 800 万状態。丸め誤差を含む。

**計算量：** $O(2^N N(B+1))$ 時間、$O(2^N(B+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdaptiveAttemptBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adaptive_attempt_budget({ {10,1,50} },2)==7.5L);
}
~~~

## 成立する理由

解決済み集合と残り予算が同じなら、過去の試行回数は独立な次の結果に影響しない。各候補について成功・失敗後の最適値の期待値を計算し、停止の 0 と比較する。

**関連問題：** [ABC402E](https://atcoder.jp/contests/abc402/tasks/abc402_e)
