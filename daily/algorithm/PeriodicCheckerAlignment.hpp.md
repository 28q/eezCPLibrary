---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_09.cpp
    title: tests/sequence_grid_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicCheckerAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicCheckerAlignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicCheckerAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicCheckerAlignment.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct CheckerWish {\n    std::int64_t row, col;\n\
    \    bool black;\n};\nstruct CheckerAlignment {\n    int row, col;\n    std::int64_t\
    \ matched;\n};\ninline CheckerAlignment periodic_checker_alignment(int k, const\
    \ std::vector<CheckerWish> &p) {\n    if (k <= 0)\n        throw std::invalid_argument(\"\
    positive tile size\");\n    if (k > 11584 || p.size() > std::numeric_limits<int>::max())\n\
    \        throw std::length_error(\"grid limit\");\n    int d = 2 * k;\n    auto\
    \ rem = [&](std::int64_t x) {\n        int y = static_cast<int>(x % d);\n    \
    \    return y < 0 ? y + d : y;\n    };\n    std::vector<std::vector<std::int64_t>>\
    \ a(d + 1, std::vector<std::int64_t>(d + 1));\n    for (auto x : p)\n        ++a[1\
    \ + (rem(x.row) + (x.black ? 0 : k)) % d][1 + rem(x.col)];\n    for (int i = 1;\
    \ i <= d; ++i) {\n        std::int64_t sum = 0;\n        for (int j = 1; j <=\
    \ d; ++j) {\n            sum += a[i][j];\n            a[i][j] = sum + a[i - 1][j];\n\
    \        }\n    }\n    auto rect = [&](int x, int y, int u, int v) { return (a[u][v]\
    \ - a[x][v]) - (a[u][y] - a[x][y]); };\n    auto square = [&](int i, int j) {\n\
    \        auto u = std::min(i + k, d), v = std::min(j + k, d);\n        return\
    \ rect(i, j, u, v) + rect(0, j, i + k - u, v) + rect(i, 0, u, j + k - v) +\n \
    \              rect(0, 0, i + k - u, j + k - v);\n    };\n    CheckerAlignment\
    \ out{0, 0, -1};\n    for (int i = 0; i < d; ++i)\n        for (int j = 0; j <\
    \ k; ++j) {\n            auto s = square(i, j) + square((i + k) % d, j + k);\n\
    \            if (s > out.matched)\n                out = {i, j, s};\n        }\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicCheckerAlignment.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicCheckerAlignment.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u5E02\u677E\u6A21\u69D8\u3092\u5E73\u884C\u79FB\u52D5\
  \u3057\u3066\u8272\u6307\u5B9A\u3092\u6700\u591A\u306B\u6E80\u305F\u3059"
---

整数格子上の点とその希望色、ブロック辺長 $K$ に対し、$K\times K$ ブロックの市松模様をずらして、合致する点を最大にする。

## API

`periodic_checker_alignment(k,wishes)`（名前空間 `eez::daily::board`）

`CheckerWish{row,col,black}` は負座標・重複を許す。返値の `(row,col)` は黒い正方形の左上で、両軸周期 $2K$。`matched` は満たす指定の個数。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicCheckerAlignment.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    std::vector<CheckerWish> p{{0,1,false},{1,2,false},{5,3,true},{5,4,true}}; assert(periodic_checker_alignment(3,p).matched==4);
}
~~~
{% endraw %}

## 判定の根拠

白希望を一軸 $K$ ずらして黒希望に直す。周期領域へ折り返し、各位相の黒正方形二枚の和を二次元累積和で得る。半周期ずらした反対色も候補に含まれる。

## 計算量と契約

時間 $O(N+K^2)$、領域 $O(K^2)$。実装の添字上限 $K\le11584$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
