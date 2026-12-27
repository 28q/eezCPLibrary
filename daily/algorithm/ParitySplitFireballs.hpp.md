---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParitySplitFireballs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParitySplitFireballs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ParitySplitFireballs.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ParitySplitFireballs.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParitySplitFireballs.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ToroidBall {\n  Cell at;\n  std::int64_t mass, speed;\n  int direction;\n\
    \  friend bool operator==(const ToroidBall &, const ToroidBall &) = default;\n\
    };\ninline std::vector<ToroidBall> parity_split_fireballs(int n, std::vector<ToroidBall>\
    \ balls,\n                                                      int rounds) {\n\
    \  if (n <= 0 || std::int64_t(n) * n > std::numeric_limits<int>::max() - 1 ||\
    \ rounds < 0) {\n    throw std::invalid_argument(\"size\");\n  }\n  constexpr\
    \ int dr[] = {-1, -1, 0, 1, 1, 1, 0, -1}, dc[] = {0, 1, 1, 1, 0, -1, -1, -1};\n\
    \  for (auto b : balls) {\n    if (b.at.r < 0 || b.at.r >= n || b.at.c < 0 ||\
    \ b.at.c >= n || b.mass <= 0 || b.speed < 0 ||\n        b.direction < 0 || b.direction\
    \ > 7) {\n      throw std::invalid_argument(\"ball\");\n    }\n  }\n  for (int\
    \ k = 0; k < rounds && !balls.empty(); ++k) {\n    struct Bucket {\n      std::size_t\
    \ count = 0;\n      std::int64_t m = 0, s = 0;\n      int mask = 0, d = 0;\n \
    \   };\n    std::vector<Bucket> bank(n * n);\n    for (auto b : balls) {\n   \
    \   int d = b.direction, step = static_cast<int>(b.speed % n),\n          r =\
    \ (b.at.r + step * dr[d] + n) % n, c = (b.at.c + step * dc[d] + n) % n;\n    \
    \  auto &t = bank[r * n + c];\n      if (t.m > std::numeric_limits<std::int64_t>::max()\
    \ - b.mass ||\n          t.s > std::numeric_limits<std::int64_t>::max() - b.speed)\
    \ {\n        throw std::overflow_error(\"bucket totals\");\n      }\n      ++t.count;\n\
    \      t.m += b.mass;\n      t.s += b.speed;\n      t.mask |= 1 << (d & 1);\n\
    \      t.d = d;\n    }\n    balls.clear();\n    for (int i = 0; i < n * n; ++i)\
    \ {\n      auto t = bank[i];\n      if (t.count == 1) {\n        balls.push_back({{i\
    \ / n, i % n}, t.m, t.s, t.d});\n      } else if (t.count > 1 && t.m >= 5) {\n\
    \        for (int d = t.mask == 3; d < 8; d += 2) {\n          balls.push_back({{i\
    \ / n, i % n}, t.m / 5, t.s / static_cast<std::int64_t>(t.count), d});\n     \
    \   }\n      }\n    }\n  }\n  return balls;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParitySplitFireballs.hpp
  requiredBy:
  - tests/sequence_grid2_10_samples.cpp
  - tests/sequence_grid2_10.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParitySplitFireballs.hpp
layout: document
title: "\u30C8\u30FC\u30E9\u30B9\u4E0A\u3067\u540C\u7740\u3057\u305F\u7C92\u3092\u65B9\
  \u5411\u306E\u5076\u5947\u306B\u5FDC\u3058\u30664\u5206\u88C2\u3055\u305B\u308B"
---

質量・速度・8方向を持つ粒を正方形トーラス上で同時移動する。同着した2粒以上を合体後、方向の偶奇がそろうかで定まる4方向に同一質量・速度で分裂させ、指定回数後の配置を求める。

## API

`parity_split_fireballs(n,balls,rounds)`。方向は上から時計回りに0..7。複数同着時は新質量＝合計質量/5、新速さ＝平均速さ（切り捨て）、新質量0なら消滅。初期質量和と各手での速度和は int64 内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParitySplitFireballs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=parity_split_fireballs(3,{{{0,0},5,1,2},{{0,2},5,1,6}},1);
    assert(x.size()==4 && x.front().mass==2);
}
~~~
{% endraw %}

## 正当性

移動元を一斉に読む段階で行先別に束ねてから、同着数・速度和・質量和・偶奇マスクで次世代を生成する。分裂したばかりの粒が同じ世代でもう一度移動することはない。

## 計算量・制約

初期 $P$ 粒、$R$ 手で時間 $O((R+1)(N^2+P))$、領域 $O(N^2+P)$。初手以降は1セルに最大4粒。
