---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MovingIntervalWeightSweep.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingIntervalWeightSweep.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MovingIntervalWeightSweep.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingIntervalWeightSweep.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovingIntervalWeightSweep.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct MovingWeightInterval {\n  std::int64_t weight;\n  int anchor;\n\
    \  std::int64_t num, den;\n};\ninline MovingWeightInterval moving_interval_weight_sweep(const\
    \ std::vector<std::array<int, 3>> &pts,\n                                    \
    \                     int width) {\n  using I = std::int64_t;\n  if (width < 0\
    \ || width > 1000000000) {\n    throw std::invalid_argument(\"unsupported interval\
    \ width\");\n  }\n  if (pts.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many sites\");\n  }\n  for (auto\
    \ [w, x, v] : pts) {\n    if (w < 0 || x < -1000000000 || x > 1000000000 || v\
    \ < -1000000000 || v > 1000000000) {\n      throw std::invalid_argument(\"invalid\
    \ moving site\");\n    }\n  }\n  struct E {\n    I p, q;\n    int weight;\n  \
    \  bool end;\n  };\n  MovingWeightInterval res{0, pts.empty() ? -1 : 0, 0, 1};\n\
    \  for (int i = 0; i < int(pts.size()); ++i) {\n    I sum = 0;\n    std::vector<E>\
    \ ev;\n    for (auto [w, x, v] : pts) {\n      I dx = I(x) - pts[i][1], dv = I(v)\
    \ - pts[i][2];\n      if (!dv) {\n        if (0 <= dx && dx <= width) {\n    \
    \      sum += w;\n        }\n        continue;\n      }\n      I lo = dv > 0 ?\
    \ -dx : dx - width, hi = dv > 0 ? width - dx : dx, den = dv > 0 ? dv : -dv;\n\
    \      if (hi < 0) {\n        continue;\n      }\n      ev.push_back({std::max<I>(0,\
    \ lo), den, w, false});\n      ev.push_back({hi, den, w, true});\n    }\n    if\
    \ (sum > res.weight) {\n      res = {sum, i, 0, 1};\n    }\n    std::sort(ev.begin(),\
    \ ev.end(), [](const E &a, const E &b) {\n      I x = a.p * b.q, y = b.p * a.q;\n\
    \      return x != y ? x < y : a.end < b.end;\n    });\n    for (auto e : ev)\
    \ {\n      if (e.end) {\n        sum -= e.weight;\n      } else {\n        sum\
    \ += e.weight;\n        if (sum > res.weight) {\n          res = {sum, i, e.p,\
    \ e.q};\n        }\n      }\n    }\n  }\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MovingIntervalWeightSweep.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MovingIntervalWeightSweep.hpp
layout: document
title: "\u7B49\u901F\u904B\u52D5\u3059\u308B\u91CD\u307F\u4ED8\u304D\u70B9\u306E\u56FA\
  \u5B9A\u5E45\u533A\u9593\u5185\u306E\u6700\u5927\u91CD\u307F\u548C"
---

重み・初期座標・速度を持つ点が一直線上を進む。時刻 $t\ge0$ と幅 $A$ の閉区間を一度選ぶとき、区間内の点の最大総重量を求める。

## API

`eez::daily::moving_interval_weight_sweep(points,width)`

最大重量、左端となる点の番号、その時刻の厳密な有理数を返す。 各点は {非負重量,初期座標,速度}。座標・速度の絶対値と幅は最大 $10^9$。空なら anchor=-1, weight=0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/MovingIntervalWeightSweep.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=moving_interval_weight_sweep({ {1,0,2},{3,4,0} },0); assert(q.weight==4 && q.num==2*q.den);
}
~~~

## 成立する理由

重みが非負なので最適な閉区間の左端をある点に合わせられる。その点との相対座標が $[0,A]$ に入る時刻は各点につき一閉区間。同時刻の開始を加えた後、終了を引く前に最大を更新する。

**関連問題：** [ABC274F](https://atcoder.jp/contests/abc274/tasks/abc274_f)
