---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMarkedEdgeMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMarkedEdgeMoments.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneMarkedEdgeMoments.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMarkedEdgeMoments.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMarkedEdgeMoments.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::array<std::uint32_t, 3> monotone_marked_edge_moments(const\
    \ Bits &a, std::uint32_t mod) {\n  auto [h, w] = detail::bits(a);\n  if (!mod)\
    \ {\n    throw std::invalid_argument(\"modulus\");\n  }\n  using R = std::array<std::uint32_t,\
    \ 3>;\n  using U = std::uint64_t;\n  if (!h || !w) {\n    return {};\n  }\n  std::vector<R>\
    \ dp(w);\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      if (!r && !c) {\n        dp[0] = {1 % mod, 0, 0};\n        continue;\n\
    \      }\n      R out{};\n      auto add = [&](R v, bool d) {\n        out[0]\
    \ = (U(out[0]) + v[0]) % mod;\n        out[1] = (U(out[1]) + v[1] + (d ? v[0]\
    \ : 0)) % mod;\n        out[2] = (U(out[2]) + v[2] + (d ? 2ULL * v[1] + v[0] :\
    \ 0)) % mod;\n      };\n      if (r) {\n        add(dp[c], a[r][c] == '1' && a[r\
    \ - 1][c] == '1');\n      }\n      if (c) {\n        add(dp[c - 1], a[r][c] ==\
    \ '1' && a[r][c - 1] == '1');\n      }\n      dp[c] = out;\n    }\n  }\n  return\
    \ dp.back();\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneMarkedEdgeMoments.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneMarkedEdgeMoments.hpp
layout: document
title: "\u53F3\u4E0B\u7D4C\u8DEF\u306E\u9023\u7D9A\u3059\u308B\u5370\u306E\u6570\u3068\
  \u305D\u306E\u4E8C\u4E57\u3092\u5168\u7D4C\u8DEF\u3067\u96C6\u8A08\u3059\u308B"
---

左上から右下までの単調路について、隣り合う二マスがともに印なら一回と数える。全経路にわたる経路数・回数の総和・二乗の総和を法 mod で求める。

## API

`monotone_marked_edge_moments(mark,mod)`。1は印、0は通常。正の法。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneMarkedEdgeMoments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=monotone_marked_edge_moments({"11","01"},100); assert(v[0]==2 && v[1]==2 && v[2]==4);
}
~~~
{% endraw %}

## 正当性

延長でスコアが δ 増えるなら二乗は 2δs+δ² 増える。各セルへの到達数、一次和、二次和の三値にこの更新をかけ、上と左の寄与を足せば全ての路を一度ずつ数える。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
