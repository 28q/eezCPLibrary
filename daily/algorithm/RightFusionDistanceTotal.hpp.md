---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightFusionDistanceTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightFusionDistanceTotal.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightFusionDistanceTotal.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightFusionDistanceTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RightFusionDistanceTotal.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int right_fusion_distance_total(const std::vector<int> &x) {\n  using I\
    \ = std::int64_t;\n  constexpr int mod = 1000000007;\n  if (x.size() >= std::size_t(mod))\
    \ {\n    throw std::length_error(\"n reaches modulus\");\n  }\n  for (std::size_t\
    \ i = 1; i < x.size(); ++i) {\n    if (x[i] <= x[i - 1]) {\n      throw std::invalid_argument(\"\
    positions must strictly increase\");\n    }\n  }\n  int n = int(x.size());\n \
    \ if (n < 2) {\n    return 0;\n  }\n  std::vector<I> inv(n);\n  inv[1] = 1;\n\
    \  I fac = 1, h = 0, ans = 0;\n  for (int j = 1; j < n; ++j) {\n    if (j >= 2)\
    \ {\n      inv[j] = (mod - I(mod / j) * inv[mod % j] % mod) % mod;\n    }\n  \
    \  fac = fac * j % mod;\n    h = (h + inv[j]) % mod;\n    ans = (ans + (I(x[j])\
    \ - x[j - 1]) % mod * h) % mod;\n  }\n  return int(ans * fac % mod);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightFusionDistanceTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightFusionDistanceTotal.hpp
layout: document
title: "\u53F3\u96A3\u3078\u306E\u5408\u4F53\u3092\u7E70\u308A\u8FD4\u3059\u5168\u9806\
  \u5E8F\u306E\u79FB\u52D5\u8DDD\u96E2\u3092\u5408\u8A08\u3059\u308B"
---

直線上の相異なる座標が昇順に与えられる。右端以外の一点を現在の右隣まで動かして統合する操作を一つになるまで行う。全操作順の移動距離の総和を求める。

## API

`eez::daily::right_fusion_distance_total(x)`

答えは $10^9+7$ で割った値。全順序が等確率なら、期待値に $(N-1)!$ を掛けた量に等しい。 座標は狭義昇順、$N<10^9+7$。0 または 1 点の結果は 0。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightFusionDistanceTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(right_fusion_distance_total({0,2,5})==13);
}
~~~

## 成立する理由

初期点は右端を除き各一度消え、選択順は順列。$i$ 番目の点が $j$ 番目の隙間を越える条件は、$i,\ldots,j$ のうち $i$ が最後に消えること。これを隙間ごとに合計すると係数は調和和となる。

**関連問題：** [DWACON6th予選B](https://atcoder.jp/contests/dwacon6th-prelims/tasks/dwacon6th_prelims_b)
