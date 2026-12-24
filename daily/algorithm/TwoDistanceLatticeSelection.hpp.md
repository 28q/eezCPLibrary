---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDistanceLatticeSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDistanceLatticeSelection.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDistanceLatticeSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDistanceLatticeSelection.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    inline std::vector<Cell> two_distance_lattice_selection(int n, std::uint64_t d1,\
    \ std::uint64_t d2) {\n    if (n <= 0 || d1 == 0 || d2 == 0)\n        throw std::invalid_argument(\"\
    positive arguments required\");\n    if (n > 23170)\n        throw std::length_error(\"\
    selection grid too large\");\n    auto form = [](std::uint64_t d) {\n        int\
    \ s = 0;\n        while (d % 4 == 0) {\n            d /= 4;\n            ++s;\n\
    \        }\n        return std::pair{s, d % 2 != 0};\n    };\n    auto [s, a]\
    \ = form(d1);\n    auto [t, b] = form(d2);\n    auto color = [](int x, int y,\
    \ int k, bool both) { return ((x >> k) ^ (both ? (y >> k) : 0)) & 1; };\n    auto\
    \ label = [&](int x, int y) { return 2 * color(x, y, s, a) + color(x, y, t, b);\
    \ };\n    int cnt[4] = {};\n    for (int i = 0; i < 2 * n; ++i)\n        for (int\
    \ j = 0; j < 2 * n; ++j)\n            ++cnt[label(i, j)];\n    int k = 0;\n  \
    \  while (cnt[k] < n * n)\n        ++k;\n    std::vector<Cell> out;\n    out.reserve(n\
    \ * n);\n    for (int i = 0; i < 2 * n && int(out.size()) < n * n; ++i)\n    \
    \    for (int j = 0; j < 2 * n && int(out.size()) < n * n; ++j)\n            if\
    \ (label(i, j) == k)\n                out.push_back({i, j});\n    return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoDistanceLatticeSelection.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDistanceLatticeSelection.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u5E73\u65B9\u8DDD\u96E2\u3092\u907F\u3051\u308B\u683C\
  \u5B50\u70B9\u9078\u629E"
---

$2N\times 2N$ の格子点から、選んだどの二点間の距離の二乗も $D_1,D_2$ のいずれにもならないように $N^2$ 点を選ぶ。

## API

`two_distance_lattice_selection(n,d1,d2)`（名前空間 `eez::daily::board`）

$N$ と二つの二乗距離は正。距離は `uint64_t`。点には重複がなく、距離は普通のユークリッド距離の二乗。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDistanceLatticeSelection.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=two_distance_lattice_selection(2,1,2); assert(v.size()==4);
}
~~~
{% endraw %}

## 判定の根拠

$D$ が4の倍数なら実現する差の両座標は偶数で、4を取り除くごとに一段縮める。残りが奇数なら座標和の偶奇、2 modulo 4 なら一方の座標の偶奇が必ず異なる。同じ二色の組に属する点は両方の距離を避ける。鳩の巣原理で十分な組がある。

## 計算量と契約

時間 $O(N^2+\log D_1+\log D_2)$、返値を除く追加領域 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
