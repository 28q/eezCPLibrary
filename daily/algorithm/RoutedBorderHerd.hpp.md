---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoutedBorderHerd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoutedBorderHerd.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RoutedBorderHerd.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RoutedBorderHerd.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoutedBorderHerd.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass RoutedBorderHerd {\n  Bits a;\n  int h, w;\n  std::vector<int> right,\
    \ bottom, count;\n  std::int64_t bill = 0;\n  int trace(int r, int c, int delta)\
    \ {\n    while (r < h && c < w) {\n      count[r * w + c] += delta;\n      if\
    \ (a[r][c] == 'R') {\n        ++c;\n      } else {\n        ++r;\n      }\n  \
    \  }\n    return c == w ? right[r] : bottom[c];\n  }\n\npublic:\n  RoutedBorderHerd(Bits\
    \ directions, std::vector<int> row_exit, std::vector<int> col_exit)\n      : a(std::move(directions)),\
    \ right(std::move(row_exit)), bottom(std::move(col_exit)) {\n    auto sh = detail::shape(a);\n\
    \    h = sh.h;\n    w = sh.w;\n    if (!h || !w || right.size() != static_cast<std::size_t>(h)\
    \ ||\n        bottom.size() != static_cast<std::size_t>(w)) {\n      throw std::invalid_argument(\"\
    exit counts\");\n    }\n    for (int v : right) {\n      if (v < 0) {\n      \
    \  throw std::invalid_argument(\"fee\");\n      }\n    }\n    for (int v : bottom)\
    \ {\n      if (v < 0) {\n        throw std::invalid_argument(\"fee\");\n     \
    \ }\n    }\n    count.assign(h * w, 1);\n    for (int r = 0; r < h; ++r) {\n \
    \     for (int c = 0; c < w; ++c) {\n        int i = r * w + c;\n        bool\
    \ east = a[r][c] == 'R';\n        if (!east && a[r][c] != 'D') {\n          throw\
    \ std::invalid_argument(\"arrow\");\n        }\n        if (east && c + 1 < w)\
    \ {\n          count[i + 1] += count[i];\n        } else if (!east && r + 1 <\
    \ h) {\n          count[i + w] += count[i];\n        } else {\n          bill\
    \ += std::int64_t(count[i]) * (east ? right[r] : bottom[c]);\n        }\n    \
    \  }\n    }\n  }\n  std::int64_t total() const { return bill; }\n  std::int64_t\
    \ flip(Cell x) {\n    auto [r, c] = x;\n    if (r < 0 || r >= h || c < 0 || c\
    \ >= w) {\n      throw std::out_of_range(\"cell\");\n    }\n    int n = count[r\
    \ * w + c];\n    bool e = a[r][c] == 'R';\n    int old = trace(r + !e, c + e,\
    \ -n);\n    a[r][c] = e ? 'D' : 'R';\n    int now = trace(r + e, c + !e, n);\n\
    \    bill += std::int64_t(n) * (now - old);\n    return bill;\n  }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoutedBorderHerd.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoutedBorderHerd.hpp
layout: document
title: "\u53F3\u30FB\u4E0B\u306E\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u4E00\u70B9\u53CD\
  \u8EE2\u3068\u51FA\u53E3\u91CD\u307F\u306E\u5168\u59CB\u70B9\u7DCF\u548C"
---

各マスに1頭ずついる長方形の盤で、全員が各マスの東・南の標識に従い、出口別の料金を払う。一点の標識を反転するたびに全員の合計料金を求める。

## API

`RoutedBorderHerd(arrows, right, bottom)`、`total()`、`flip(Cell)`。標識は R/D。料金は非負の int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoutedBorderHerd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RoutedBorderHerd h({"R"},{2},{7}); assert(h.total()==2 && h.flip({0,0})==7);
}
~~~
{% endraw %}

## 正当性

行順・列順の流量累積で各点の通過頭数が決まる。反転点の頭数を旧経路から引き新経路に加えると、出口別頭数の変化が料金に反映される。

## 計算量・制約

構築 $O(HW)$、更新 $O(H+W)$、合計取得 $O(1)$、空間 $O(HW)$。
