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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArithmeticCenterCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArithmeticCenterCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ArithmeticCenterCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ArithmeticCenterCompletion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArithmeticCenterCompletion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::pair<int, int> arithmetic_center_completion(const\
    \ Matrix &a) {\n  if (detail::shape(a) != detail::Shape{3, 3}) {\n    throw std::invalid_argument(\"\
    3 by 3\");\n  }\n  using I = std::int64_t;\n  int base = 0;\n  for (int i : {0,\
    \ 2}) {\n    base += (I(a[i][0]) + a[i][2] == 2LL * a[i][1]);\n    base += (I(a[0][i])\
    \ + a[2][i] == 2LL * a[1][i]);\n  }\n  std::map<int, int> cnt;\n  for (auto [u,\
    \ v] : std::array<std::pair<Cell, Cell>, 4>{\n           {{{0, 0}, {2, 2}}, {{0,\
    \ 1}, {2, 1}}, {{0, 2}, {2, 0}}, {{1, 0}, {1, 2}}}}) {\n    I sum = I(a[u.r][u.c])\
    \ + a[v.r][v.c];\n    if (sum % 2 == 0) {\n      ++cnt[int(sum / 2)];\n    }\n\
    \  }\n  int value = 0, hit = 0;\n  for (auto [x, f] : cnt) {\n    if (f > hit)\
    \ {\n      hit = f;\n      value = x;\n    }\n  }\n  return {base + hit, value};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ArithmeticCenterCompletion.hpp
  requiredBy:
  - tests/sequence_grid2_29_samples.cpp
  - tests/sequence_grid2_29.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArithmeticCenterCompletion.hpp
layout: document
title: "\u4E2D\u592E\u306E\u6574\u6570\u3092\u88DC\u3044\u3001\u7B49\u5DEE\u3068\u306A\
  \u308B3\u30DE\u30B9\u7DDA\u3092\u6700\u591A\u306B\u3059\u308B"
---

中央が未定の3×3整数盤に対し、3行・3列・2本の対角線のうち等差数列となる本数を最大化する中央値を一つ求める。

## API

`arithmetic_center_completion(matrix)`。入力の中央値は参照しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArithmeticCenterCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=arithmetic_center_completion({{1,2,3},{2,99,4},{3,4,5}}); assert(p.first==8 && p.second==3);
}
~~~
{% endraw %}

## 正当性

中央を通らない4線は固定。残る各線は両端の平均が整数のときだけ成立し、その値は一意。4候補を値ごとにまとめて最多のものを採用すればよい。

## 計算量・制約

時間・追加空間ともに $O(1)$。
