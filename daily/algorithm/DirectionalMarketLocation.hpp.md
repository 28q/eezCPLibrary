---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalMarketLocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalMarketLocation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DirectionalMarketLocation.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalMarketLocation.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalMarketLocation.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct MarketVoter {\n  int x, y;\n  char direction;\n\
    };\nstruct MarketLocation {\n  int x, y, votes;\n};\ninline MarketLocation directional_market_location(int\
    \ q, const std::vector<MarketVoter> &a) {\n  if (q < 0 || a.size() > static_cast<unsigned>(INT32_MAX))\
    \ {\n    throw std::invalid_argument(\"market size\");\n  }\n  using I = std::int64_t;\n\
    \  std::array<std::map<I, int>, 2> events;\n  for (auto &m : events) {\n    m[0]\
    \ = 0;\n  }\n  for (auto p : a) {\n    if (p.x < 0 || p.y < 0 || p.x > q || p.y\
    \ > q) {\n      throw std::invalid_argument(\"coordinate\");\n    }\n    int axis\
    \ = (p.direction == 'N' || p.direction == 'S');\n    if (!axis && p.direction\
    \ != 'E' && p.direction != 'W') {\n      throw std::invalid_argument(\"direction\"\
    );\n    }\n    I pos = axis ? p.y : p.x, lo = 0, hi = q;\n    if (p.direction\
    \ == 'N' || p.direction == 'E') {\n      lo = pos + 1;\n    } else {\n      hi\
    \ = pos - 1;\n    }\n    if (lo <= hi) {\n      ++events[axis][lo];\n      --events[axis][hi\
    \ + 1];\n    }\n  }\n  int where[2] = {}, votes = 0;\n  for (int d = 0; d < 2;\
    \ ++d) {\n    int cur = 0, best = -1;\n    for (auto [x, v] : events[d]) {\n \
    \     if (x > q) {\n        break;\n      }\n      cur += v;\n      if (cur >\
    \ best) {\n        where[d] = int(x);\n        best = cur;\n      }\n    }\n \
    \   votes += best;\n  }\n  return {where[0], where[1], votes};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DirectionalMarketLocation.hpp
  requiredBy:
  - tests/sequence_grid2_29.cpp
  - tests/sequence_grid2_29_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DirectionalMarketLocation.hpp
layout: document
title: "\u65B9\u5411\u5225\u534A\u5E73\u9762\u306E\u652F\u6301\u6570\u304C\u6700\u5927\
  \u306E\u683C\u5B50\u70B9"
---

0からQまでの格子座標と、各人の位置・方位に対し、その人より厳密に東・西・北・南のうち指定側にある格子点を1点支持するとする。支持数最大の点を辞書順最小で求める。

## API

`directional_market_location(q,voters)`。北は y 増加、東は x 増加。返値は x 優先でタイを解決する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DirectionalMarketLocation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=directional_market_location(5,{{1,2,'E'},{2,2,'N'}}); assert(p.x==2 && p.y==3 && p.votes==2);
}
~~~
{% endraw %}

## 正当性

東西は x のみ、南北は y のみを評価するので最大化は独立。一人の支持する軸範囲は連続区間であり、差分イベントを小さい座標から走査して最初の最大点を選ぶ。

## 計算量・制約

$P$ 人に対し時間 $O(P\log(P+2))$、空間 $O(P+1)$。座標幅には依存しない。
