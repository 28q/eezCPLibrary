---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderedDifferenceMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderedDifferenceMoments.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RandomOrderedDifferenceMoments.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderedDifferenceMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderedDifferenceMoments.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    struct DifferenceMoments {\n  int sum_square = 0, squares_sum = 0;\n};\ninline\
    \ std::vector<DifferenceMoments> random_ordered_difference_moments(const std::vector<int>\
    \ &a) {\n  using I = std::int64_t;\n  constexpr I M = 998244353;\n  if (a.empty()\
    \ || a.size() >= M) {\n    throw std::invalid_argument(\"invalid size\");\n  }\n\
    \  int n = int(a.size());\n  I sum = 0, sq = 0;\n  for (int v : a) {\n    I x\
    \ = (I(v) % M + M) % M;\n    sum = (sum + x) % M;\n    sq = (sq + x * x) % M;\n\
    \  }\n  std::vector<I> inv(n + 1);\n  inv[1] = 1;\n  for (int j = 2; j <= n; ++j)\
    \ {\n    inv[j] = M - M / j * inv[M % j] % M;\n  }\n  std::vector<DifferenceMoments>\
    \ out(n + 1);\n  out[n] = {int(sum * sum % M), int(sq)};\n  for (int j = n; j\
    \ >= 2; --j) {\n    I s = out[j].sum_square, u = out[j].squares_sum, d = (u -\
    \ s + M) % M;\n    out[j - 1] = {int((s + 4 * inv[j] % M * d) % M),\n        \
    \          int((u + 2 * inv[j] % M * inv[j - 1] % M * d) % M)};\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RandomOrderedDifferenceMoments.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RandomOrderedDifferenceMoments.hpp
layout: document
title: "\u7121\u4F5C\u70BA\u306B\u4E8C\u9805\u3092\u5DEE\u3067\u7E2E\u7D04\u3057\u305F\
  \u5217\u306E\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8\u3092\u6C42\u3081\u308B"
---

整数列の相異なる二位置を順序つき一様に選び、両方を除いて差を追加する。各残存長で総和の二乗と各項二乗和の期待値を求める。

## API

`eez::daily::random_ordered_difference_moments(a)`

添字 k に残り k 項の sum_square と squares_sum を法998244353で返す。1≤N<998244353。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RandomOrderedDifferenceMoments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(random_ordered_difference_moments({1,4})[1].sum_square==9);
}
~~~

## 成立する理由

二項 x,y の代わりに x−y を残すと、総和 S は S−2y、二乗和 U は U−2xy。順序つき二位置で平均すれば、次の時刻の二つの期待値は現在の S² と U の期待値だけから決まる。

**関連問題：** [ABC450G](https://atcoder.jp/contests/abc450/tasks/abc450_g)
