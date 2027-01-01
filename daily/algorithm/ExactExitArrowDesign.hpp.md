---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactExitArrowDesign.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactExitArrowDesign.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactExitArrowDesign.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactExitArrowDesign.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactExitArrowDesign.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits> exact_exit_arrow_design(int h, int w, int k) {\n\
    \  if (h < 1 || w < 1 || std::int64_t(h) * w > INT32_MAX - 1 || k < 0 || k > h\
    \ * w) {\n    throw std::invalid_argument(\"escaping count\");\n  }\n  int n =\
    \ h * w;\n  if (n - k == 1) {\n    return {};\n  }\n  auto point = [&](int i)\
    \ {\n    int r = i / w, c = i % w;\n    return Cell{r, r % 2 ? w - 1 - c : c};\n\
    \  };\n  Bits a(h, std::string(w, 'N'));\n  for (int i = 0; i < n; ++i) {\n  \
    \  Cell p = point(i);\n    if (i == 0 && k) {\n      continue;\n    }\n    Cell\
    \ q = point(i < k || i == n - 1 ? i - 1 : i + 1);\n    a[p.r][p.c] = q.r < p.r\
    \ ? 'N' : q.r > p.r ? 'S' : q.c < p.c ? 'W' : 'E';\n  }\n  return a;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactExitArrowDesign.hpp
  requiredBy:
  - tests/sequence_grid2_30.cpp
  - tests/sequence_grid2_30_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactExitArrowDesign.hpp
layout: document
title: "\u76E4\u5916\u3078\u306E\u6709\u5411\u9077\u79FB\u3092\u6301\u3064\u9802\u70B9\
  \u6570\u3092\u6307\u5B9A\u3057\u305F\u6A5F\u80FD\u30B0\u30E9\u30D5\u69CB\u6210"
---

H×W盤の各マスに東西南北の矢印を一つ置く。出発点から矢印に従ったとき、ちょうど K 箇所の出発点でいずれ盤外へ出る配置を構成する。

## API

`exact_exit_arrow_design(h,w,k)`。全マスを一度訪問する順序は返さず、最終矢印を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactExitArrowDesign.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=exact_exit_arrow_design(2,3,4); assert(v && !exact_exit_arrow_design(2,3,5));
}
~~~
{% endraw %}

## 正当性

蛇行順で最初の K マスを順序の先頭から盤外へつなぐ。残りが2以上なら一列の末尾で隣同士を相互に向けることで全て閉路へ流せる。残りが1のとき、自分自身へ向く矢印がなく、単独では閉路を構成できない。

## 計算量・制約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。
