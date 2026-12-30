---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDiceFinishRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDiceFinishRace.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingDiceFinishRace.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDiceFinishRace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDiceFinishRace.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int alternating_dice_finish_race(int goal, int a, int b, int p, int q)\
    \ {\n  using I = std::int64_t;\n  constexpr int mod = 998244353;\n  if (goal <=\
    \ 0 || std::min(a, b) < 0 || std::max(a, b) >= goal || std::min(p, q) < 1 ||\n\
    \      std::max(p, q) >= mod) {\n    throw std::invalid_argument(\"invalid race\"\
    );\n  }\n  if (goal > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"\
    race too long\");\n  }\n  auto finish = [](int d, int sides) {\n    I inv = 1,\
    \ r = sides;\n    for (int e = mod - 2; e; e >>= 1) {\n      if (e & 1) {\n  \
    \      inv = inv * r % mod;\n      }\n      r = r * r % mod;\n    }\n    std::vector<I>\
    \ old(d), next(d), result(d + 1);\n    old[0] = 1;\n    I alive = 1;\n    for\
    \ (int t = 1; t <= d; ++t) {\n      I window = 0, after = 0;\n      for (int j\
    \ = 0; j < d; ++j) {\n        if (j) {\n          window += old[j - 1];\n    \
    \    }\n        if (j > sides) {\n          window -= old[j - sides - 1];\n  \
    \      }\n        window = (window + mod) % mod;\n        next[j] = window * inv\
    \ % mod;\n        after = (after + next[j]) % mod;\n      }\n      result[t] =\
    \ (alive - after + mod) % mod;\n      alive = after;\n      old.swap(next);\n\
    \    }\n    return result;\n  };\n  auto left = finish(goal - a, p), right = finish(goal\
    \ - b, q);\n  I surv = 1, ans = 0;\n  for (std::size_t t = 1; t < left.size();\
    \ ++t) {\n    ans = (ans + left[t] * surv) % mod;\n    if (t < right.size()) {\n\
    \      surv = (surv - right[t] + mod) % mod;\n    }\n  }\n  return int(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingDiceFinishRace.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingDiceFinishRace.hpp
layout: document
title: "\u7570\u306A\u308B\u96E2\u6563\u4E00\u69D8\u5897\u5206\u306E\u4EA4\u4E92\u524D\
  \u9032\u306B\u3088\u308B\u521D\u5230\u9054\u52DD\u7387"
---

異なる初期位置を持つ二つの確率過程が、交互にそれぞれの指定された正の整数の離散一様増分だけ前進する。終点以上に先に達する側が勝つ場合の先手の勝率を求める。

## API

`eez::daily::alternating_dice_finish_race(goal,a,b,p,q)`

先手が同じ投数で先に動くことを含めた確率を $998244353$ で返す。 初期位置は 0 以上ゴール未満、各サイコロは 1 から面数（法より小さい）まで。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 残り距離 $D_A,D_B$ として $O(D_A^2+D_B^2+\log p_0)$ 時間、$O(D_A+D_B)$ 空間（法 $p_0=998244353$）。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingDiceFinishRace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_dice_finish_race(4,0,0,1,1)==1);
}
~~~

## 成立する理由

各人の初到達投数分布は独立。未到達位置の確率をスライド和で一投更新すると、全生存確率の減少分がその投数での到達確率。先手の各投数に対し、後手がその直前までに終わっていない確率を掛ける。

**関連問題：** [ABC298E](https://atcoder.jp/contests/abc298/tasks/abc298_e)
