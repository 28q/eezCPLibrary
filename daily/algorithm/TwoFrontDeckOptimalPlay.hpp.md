---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFrontDeckOptimalPlay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFrontDeckOptimalPlay.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoFrontDeckOptimalPlay.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFrontDeckOptimalPlay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFrontDeckOptimalPlay.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TwoDeckPlay {\n  std::int64_t first, second;\n  std::vector<int> decks;\n\
    };\ninline TwoDeckPlay two_front_deck_optimal_play(const std::vector<int> &a,\n\
    \                                               const std::vector<int> &b) {\n\
    \  using I = std::int64_t;\n  if (std::max(a.size(), b.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2) ||\n      a.size() + b.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  int n = int(a.size()),\
    \ m = int(b.size());\n  std::vector<std::vector<bool>> left(n, std::vector<bool>(m\
    \ + 1));\n  std::vector<I> dp(m + 1);\n  for (int j = m - 1; j >= 0; --j) {\n\
    \    dp[j] = I(b[j]) - dp[j + 1];\n  }\n  for (int i = n - 1; i >= 0; --i) {\n\
    \    for (int j = m; j >= 0; --j) {\n      I p = I(a[i]) - dp[j];\n      if (j\
    \ == m || p >= I(b[j]) - dp[j + 1]) {\n        dp[j] = p;\n        left[i][j]\
    \ = true;\n      } else {\n        dp[j] = I(b[j]) - dp[j + 1];\n      }\n   \
    \ }\n  }\n  TwoDeckPlay q{0, 0, {}};\n  for (int i = 0, j = 0; i < n || j < m;)\
    \ {\n    bool first = i < n && left[i][j];\n    I x = first ? a[i++] : b[j++];\n\
    \    (q.decks.size() % 2 ? q.second : q.first) += x;\n    q.decks.push_back(first\
    \ ? 0 : 1);\n  }\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoFrontDeckOptimalPlay.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoFrontDeckOptimalPlay.hpp
layout: document
title: "\u4E8C\u5C71\u306E\u5148\u982D\u3092\u4EA4\u4E92\u306B\u53D6\u308B\u30B2\u30FC\
  \u30E0\u306E\u5F97\u70B9\u3068\u624B\u9806\u3092\u6C42\u3081\u308B"
---

整数が上から順に並ぶ二つの山がある。二人が交互に好きな山の先頭を一枚取りその値を得る。すべて取るまで両者が最善を尽くしたときの得点と手順を求める。

## API

`eez::daily::two_front_deck_optimal_play(a,b)`

first, second が先手・後手の得点。decks は 0（左）／1（右）の選択列。 負の点数・空の山にも対応。同価値の手なら左を優先。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+1)(M+1))$ 時間・空間。得点は一行分のみ、手の復元用に各状態 1 ビット。

## 使用例

~~~cpp
#include "daily/algorithm/TwoFrontDeckOptimalPlay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=two_front_deck_optimal_play({5},{2}); assert(q.first==5 && q.second==2);
}
~~~

## 成立する理由

残り両山の先頭を状態とし、手番側から見た得点差を持つ。左を取る場合は左値から交代後の得点差を引き、右を取る場合も同様。この最大と手を保存して実際の取り順を復元する。

**関連問題：** [TDPC B](https://atcoder.jp/contests/tdpc/tasks/tdpc_game)
