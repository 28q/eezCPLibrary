---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FenceSpanSquare.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceSpanSquare.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FenceSpanSquare.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceSpanSquare.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceSpanSquare.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\nstruct FenceSpanSquare {\n  std::int64_t side;\n\
    \  int y, x;\n};\ninline std::optional<FenceSpanSquare> fence_span_square(std::vector<int>\
    \ a, std::vector<int> b) {\n  bool tr = a.size() > b.size();\n  if (tr) {\n  \
    \  a.swap(b);\n  }\n  auto norm = [](auto &v) {\n    std::sort(v.begin(), v.end());\n\
    \    v.erase(std::unique(v.begin(), v.end()), v.end());\n  };\n  norm(a);\n  norm(b);\n\
    \  std::unordered_map<std::int64_t, int> span;\n  for (std::size_t i = 0; i <\
    \ a.size(); ++i) {\n    for (std::size_t j = 0; j < i; ++j) {\n      span.emplace(std::int64_t(a[i])\
    \ - a[j], a[j]);\n    }\n  }\n  std::optional<FenceSpanSquare> z;\n  for (std::size_t\
    \ i = 0; i < b.size(); ++i) {\n    for (std::size_t j = 0; j < i; ++j) {\n   \
    \   auto v = std::int64_t(b[i]) - b[j];\n      auto it = span.find(v);\n     \
    \ if (it != span.end() && (!z || z->side < v)) {\n        z = FenceSpanSquare{v,\
    \ tr ? b[j] : it->second, tr ? it->second : b[j]};\n      }\n    }\n  }\n  return\
    \ z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FenceSpanSquare.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FenceSpanSquare.hpp
layout: document
title: "\u6C34\u5E73\u30FB\u5782\u76F4\u306E\u65E2\u5B58\u6574\u6570\u5883\u754C\u304B\
  \u3089\u7B49\u9593\u9694\u306E\u4E8C\u5BFE\u3092\u9078\u3076\u6700\u5927\u6B63\u65B9\
  \u5F62"
---

水平柵の座標集合と垂直柵の座標集合がある。任意の内部柵を撤去でき、残す水平二本と垂直二本を四辺とする最大の正方形を求める。

## API

`fence_span_square(horizontal,vertical)`。外周も柵として入力する。等間隔の限定された連続除去問題とは異なり任意座標の二本差を使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FenceSpanSquare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=fence_span_square({0,2,8},{1,7,10});assert(z&&z->side==6);
}
~~~
{% endraw %}

## 正当性

各軸の異なる二本の差の共通値が辺長の必要十分条件。片方の軸の差を全て記録し、他方の二本差と突き合わせる。

## 計算量・制約

本数 $H,W$ に対し、期待時間 $O(H^2+W^2)$、追加空間 $O(\min(H,W)^2)$。
