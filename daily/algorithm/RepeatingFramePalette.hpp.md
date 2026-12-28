---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingFramePalette.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingFramePalette.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatingFramePalette.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingFramePalette.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingFramePalette.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass RepeatingFramePalette {\n  int h, w, k;\n\npublic:\n  RepeatingFramePalette(int\
    \ a, int b, int p) : h(a), w(b), k(p) {\n    if (std::min({a, b, p}) < 1) {\n\
    \      throw std::invalid_argument(\"dimensions\");\n    }\n  }\n  int color(Cell\
    \ p) const {\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {\n      throw\
    \ std::out_of_range(\"cell\");\n    }\n    return std::min({p.r, p.c, h - 1 -\
    \ p.r, w - 1 - p.c}) % k;\n  }\n  std::vector<std::int64_t> counts() const {\n\
    \    int m = std::min(h, w), f = m / 2;\n    std::vector<std::int64_t> v(k);\n\
    \    for (int i = 0; i < k && i < f; ++i) {\n      std::int64_t q = 1 + (f - 1\
    \ - i) / k, first = 2 * (std::int64_t(h) + w - 4LL * i) - 4,\n               \
    \    last = first - 8LL * k * (q - 1);\n      v[i] = q * ((first + last) / 2);\n\
    \    }\n    if (m % 2) {\n      v[f % k] += std::int64_t(std::max(h, w)) - m +\
    \ 1;\n    }\n    return v;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatingFramePalette.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatingFramePalette.hpp
layout: document
title: "\u5916\u5468\u304B\u3089\u5468\u671F\u7684\u306B\u5857\u308B\u683C\u5B50\u306E\
  \u70B9\u8272\u3068\u8272\u5225\u306E\u7DCF\u6570\u3092\u6C42\u3081\u308B"
---

長方形を外側から内側に一周ずつ周期P色で塗る。各位置の色と、全体に必要な各色のタイル数を巨大な盤を展開せず返す。

## API

`RepeatingFramePalette(h,w,p)` の `color(cell),counts()`。色0..p−1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatingFramePalette.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RepeatingFramePalette z(5,5,2);assert(z.counts()[0]==17&&z.color({2,2})==0);
}
~~~
{% endraw %}

## 正当性

深さは四辺への最短距離。同色の通常枠の周長は等差列で、最内の1行・1列を最後に加算する。

## 計算量・制約

点照会 $O(1)$、全色 $O(P)$。正の32bit辺長・64bit枚数。
