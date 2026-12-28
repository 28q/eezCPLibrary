---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_58.cpp
    title: tests/sequence_transforms/range2_58.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatCyclicScoreLaw.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatCyclicScoreLaw.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NoRepeatCyclicScoreLaw.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatCyclicScoreLaw.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatCyclicScoreLaw.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct CyclicScoreLaw {\n  int offset;\n  std::vector<int> count;\n};\ninline\
    \ CyclicScoreLaw no_repeat_cyclic_score_law(const std::vector<int> &opponent,\n\
    \                                                 int mod = 1000000007) {\n  if\
    \ (mod <= 0) {\n    throw std::invalid_argument(\"positive modulus required\"\
    );\n  }\n  if (opponent.size() > std::size_t(std::numeric_limits<int>::max() /\
    \ 4)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n = int(opponent.size());\n\
    \  for (int x : opponent) {\n    if (x < 0 || x > 2) {\n      throw std::invalid_argument(\"\
    invalid cyclic move\");\n    }\n  }\n  if (!n) {\n    return {0, {1 % mod}};\n\
    \  }\n  using Row = std::array<int, 3>;\n  std::vector<Row> dp(2 * n + 1);\n \
    \ auto points = [](int me, int you) {\n    int d = (me - you + 3) % 3;\n    return\
    \ int(d == 1) - int(d == 2);\n  };\n  for (int s = 0; s < 3; ++s) {\n    dp[n\
    \ + points(s, opponent[0])][s] = 1 % mod;\n  }\n  for (int i = 1; i < n; ++i)\
    \ {\n    std::vector<Row> next(2 * n + 1);\n    for (int t = -i; t <= i; ++t)\
    \ {\n      for (int s = 0; s < 3; ++s) {\n        next[n + t + points(s, opponent[i])][s]\
    \ =\n            int((std::int64_t(dp[n + t][(s + 1) % 3]) + dp[n + t][(s + 2)\
    \ % 3]) % mod);\n      }\n    }\n    dp.swap(next);\n  }\n  CyclicScoreLaw res{n,\
    \ std::vector<int>(2 * n + 1)};\n  for (int i = 0; i <= 2 * n; ++i) {\n    res.count[i]\
    \ = int((std::int64_t(dp[i][0]) + dp[i][1] + dp[i][2]) % mod);\n  }\n  return\
    \ res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoRepeatCyclicScoreLaw.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoRepeatCyclicScoreLaw.hpp
layout: document
title: "\u9023\u7D9A\u540C\u624B\u3092\u7981\u6B62\u3057\u305F\u4E09\u3059\u304F\u307F\
  \u306E\u5F97\u70B9\u5DEE\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

相手の手列が与えられる。自分は直前と異なる手を選ぶとき、各最終得点差になる選び方の個数を求める。

## API

`eez::daily::no_repeat_cyclic_score_law(opponent,mod=1000000007)`

count[offset+d] が得点差 d の個数。正の d を足すと勝ち手列数。 手は0,1,2。1は0に、2は1に、0は2に勝つ。勝ち+1、負け−1、あいこ0。法は正。列長は INT_MAX/4 以下。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoRepeatCyclicScoreLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=no_repeat_cyclic_score_law({0,0,0}); int w=0; for(int d=1;d<=3;++d) w+=z.count[z.offset+d]; assert(w==3);
}
~~~

## 成立する理由

最後の自手と得点差が等しければ未来の選択肢は同じ。直前と異なる二手から個数を足し、相手の次の手に応じて得点軸を −1、0、+1 のいずれかだけ平行移動する。

**関連問題：** [LC3320](https://leetcode.com/problems/count-the-number-of-winning-sequences/)
