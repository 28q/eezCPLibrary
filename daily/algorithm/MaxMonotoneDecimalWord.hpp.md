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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMonotoneDecimalWord.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMonotoneDecimalWord.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaxMonotoneDecimalWord.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMonotoneDecimalWord.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMonotoneDecimalWord.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::string> max_monotone_decimal_word(const Bits &a)\
    \ {\n  auto [h, w] = detail::shape(a);\n  auto less = [](auto const &u, auto const\
    \ &v) {\n    return u.size() != v.size() ? u.size() < v.size() : u < v;\n  };\n\
    \  std::vector<std::string> d(w);\n  std::string best;\n  for (int r = 0; r <\
    \ h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      char x = a[r][c];\n    \
    \  if (x < '0' || x > '9') {\n        d[c].clear();\n        continue;\n     \
    \ }\n      if (c && less(d[c], d[c - 1])) {\n        d[c] = d[c - 1];\n      }\n\
    \      if (d[c] == \"0\") {\n        d[c].clear();\n      }\n      d[c] += x;\n\
    \      if (less(best, d[c])) {\n        best = d[c];\n      }\n    }\n  }\n  if\
    \ (best.empty()) {\n    return {};\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaxMonotoneDecimalWord.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaxMonotoneDecimalWord.hpp
layout: document
title: "\u6570\u5B57\u30BB\u30EB\u3092\u53F3\u4E0B\u306B\u305F\u3069\u3063\u3066\u8AAD\
  \u3081\u308B\u6700\u5927\u306E\u5341\u9032\u6574\u6570\u3092\u6C42\u3081\u308B"
---

数字または障害記号の格子上で、任意の数字セルから右・下に進み数字を連結する。好きなセルで終わるとき数値として最大の十進表記を求める。

## API

`max_monotone_decimal_word(board)`。整数型に変換しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxMonotoneDecimalWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("09");assert(max_monotone_decimal_word(b)=="9");
}
~~~
{% endraw %}

## 正当性

同じ桁を末尾に足す操作は非負整数の順序を保つ。上と左から来た最大値を桁数と辞書順で比較し、現セルの桁を足す。

## 計算量・制約

時間 $O(HW(H+W))$、空間 $O(W(H+W))$。
