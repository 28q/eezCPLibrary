---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleArmElbowPlots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleArmElbowPlots.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DoubleArmElbowPlots.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleArmElbowPlots.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleArmElbowPlots.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::int64_t double_arm_elbow_plots(const\
    \ Bits &a) {\n  auto [h, w] = detail::bits(a);\n  std::vector<std::array<int,\
    \ 4>> len(h * w);\n  for (int i = 0; i < h * w; ++i) {\n    if (a[i / w][i % w]\
    \ == '1') {\n      len[i][0] = (i >= w ? len[i - w][0] : 0) + 1;\n      len[i][3]\
    \ = (i % w ? len[i - 1][3] : 0) + 1;\n    }\n  }\n  for (int i = h * w - 1; i\
    \ >= 0; --i) {\n    if (a[i / w][i % w] == '1') {\n      len[i][2] = (i / w +\
    \ 1 < h ? len[i + w][2] : 0) + 1;\n      len[i][1] = (i % w + 1 < w ? len[i +\
    \ 1][1] : 0) + 1;\n    }\n  }\n  std::int64_t ans = 0;\n  for (auto &v : len)\
    \ {\n    for (int d = 0; d < 4; ++d) {\n      for (int e : {(d + 1) % 4, (d +\
    \ 3) % 4}) {\n        ans += std::max(0, std::min(v[d], v[e] / 2) - 1);\n    \
    \  }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubleArmElbowPlots.hpp
  requiredBy:
  - tests/sequence_grid2_28_samples.cpp
  - tests/sequence_grid2_28.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleArmElbowPlots.hpp
layout: document
title: "\u4E8C\u5024\u683C\u5B50\u3067\u76F4\u4EA4\u3059\u308B\u9577\u3055\u6BD4 1:2\
  \ \u306E\u9023\u7D9A\u533A\u9593\u306E\u7D44\u6570"
---

二値盤の1の連続列から、同じ端点で直交する2本の線分を選ぶ。両方の長さが2以上で、一方がもう一方のちょうど2倍となる異なる組の数を求める。

## API

`double_arm_elbow_plots(bits)`。両辺の長さに共通の角も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DoubleArmElbowPlots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(double_arm_elbow_plots({"1111","1000"})==1);
}
~~~
{% endraw %}

## 正当性

各角から四方向の連続長を前計算する。短辺側の上限を a、長辺側の上限を b とすると短辺長は2から min(a,⌊b/2⌋) まで。長短を区別した直交方向組を全て足す。

## 計算量・制約

時間・空間ともに $O(HW)$。
