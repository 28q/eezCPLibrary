---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWalkExit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWalkExit.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingWalkExit.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWalkExit.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWalkExit.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Cell alternating_walk_exit(const Bits &a, std::uint64_t k) {\n  auto\
    \ [h, w] = detail::bits(a);\n  if (!h || !w || !k) {\n    throw std::invalid_argument(\"\
    positive dimensions and visit\");\n  }\n  std::vector<std::uint64_t> v(h * w);\n\
    \  v[0] = k - 1;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w;\
    \ ++c) {\n      auto x = v[r * w + c], e = x / 2 + (a[r][c] == '1' && x % 2);\n\
    \      if (c + 1 < w) {\n        v[r * w + c + 1] += e;\n      }\n      if (r\
    \ + 1 < h) {\n        v[(r + 1) * w + c] += x - e;\n      }\n    }\n  }\n  int\
    \ r = 0, c = 0;\n  while (r < h && c < w) {\n    bool east = (a[r][c] == '1')\
    \ != bool(v[r * w + c] % 2);\n    if (east) {\n      ++c;\n    } else {\n    \
    \  ++r;\n    }\n  }\n  return {r, c};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingWalkExit.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingWalkExit.hpp
layout: document
title: "\u5357\u6771\u306E\u77E2\u5370\u3092\u53CD\u8EE2\u3057\u306A\u304C\u3089\u6B69\
  \u304F\u7B2C K \u56DE\u306E\u51FA\u53E3\u3092\u6C42\u3081\u308B"
---

各マスに東または南の初期矢印がある。毎回左上から歩き、矢印に従い進んだ直後にその矢印を反転する。盤外に出たら次の回を始める。第 K 回の出口を求める。

## API

`alternating_walk_exit(initial,k)`。1は東、0は南、Kは1以上のuint64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingWalkExit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=alternating_walk_exit({"1"},2); assert((p==Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

第 K 回の前に各マスを通る合計回数を行優先に伝播する。偶数回なら半々、奇数回なら初期方向が一回多い。通過数の奇偶から第 K 回の矢印が決まるので、その一回だけをなぞる。

## 計算量・制約

時間・空間 $O(HW)$。K の大きさに依存しない。
