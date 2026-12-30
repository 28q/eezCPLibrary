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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRampartInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRampartInventory.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareRampartInventory.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRampartInventory.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRampartInventory.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t square_rampart_inventory(const Bits &a, int l) {\n  auto\
    \ [h, w] = detail::bits(a);\n  if (l < 1) {\n    throw std::invalid_argument(\"\
    minimum side\");\n  }\n  if (l > std::min(h, w)) {\n    return 0;\n  }\n  int\
    \ n = h * w;\n  std::vector<int> f(n), b(n), col(w);\n  for (int r = h - 1; r\
    \ >= 0; --r) {\n    int run = 0;\n    for (int c = w - 1; c >= 0; --c) {\n   \
    \   if (a[r][c] == '0') {\n        ++run;\n        ++col[c];\n      } else {\n\
    \        run = col[c] = 0;\n      }\n      f[r * w + c] = std::min(run, col[c]);\n\
    \    }\n  }\n  std::fill(col.begin(), col.end(), 0);\n  for (int r = 0; r < h;\
    \ ++r) {\n    int run = 0;\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c]\
    \ == '0') {\n        ++run;\n        ++col[c];\n      } else {\n        run =\
    \ col[c] = 0;\n      }\n      b[r * w + c] = std::min(run, col[c]);\n    }\n \
    \ }\n  std::int64_t ans = 0;\n  auto diag = [&](int r, int c) {\n    int m = std::min(h\
    \ - r, w - c);\n    std::vector<std::pair<int, int>> ev;\n    std::vector<int>\
    \ bit(m + 1);\n    for (int j = 0; j < m; ++j) {\n      int v = b[(r + j) * w\
    \ + c + j];\n      if (v >= l) {\n        ev.push_back({j - v + 1, j});\n    \
    \  }\n    }\n    std::sort(ev.begin(), ev.end());\n    auto sum = [&](int p) {\n\
    \      int v = 0;\n      while (p) {\n        v += bit[p];\n        p -= p & -p;\n\
    \      }\n      return v;\n    };\n    std::size_t k = 0;\n    for (int i = 0;\
    \ i <= m - l; ++i) {\n      while (k < ev.size() && ev[k].first <= i) {\n    \
    \    for (int z = ev[k++].second + 1; z <= m; z += z & -z) {\n          ++bit[z];\n\
    \        }\n      }\n      int hi = std::min(m - i, f[(r + i) * w + c + i]);\n\
    \      if (hi >= l) {\n        ans += sum(i + hi) - sum(i + l - 1);\n      }\n\
    \    }\n  };\n  for (int r = 0; r < h; ++r) {\n    diag(r, 0);\n  }\n  for (int\
    \ c = 1; c < w; ++c) {\n    diag(0, c);\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareRampartInventory.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareRampartInventory.hpp
layout: document
title: "\u5916\u5468\u306B\u969C\u5BB3\u7269\u304C\u306A\u3044\u8FBA\u9577 L \u4EE5\
  \u4E0A\u306E\u5168\u6B63\u65B9\u5F62\u306E\u500B\u6570"
---

障害マスと最小辺長 L に対し、障害が外周に載らない辺長 L 以上の全正方形を数える。内部には障害があってもよい。

## API

`square_rampart_inventory(blocked,min_side)`。障害は1、Lは1以上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareRampartInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(square_rampart_inventory({"000","010","000"},3)==1);
}
~~~
{% endraw %}

## 正当性

各左上に右・下の連続空き長、各右下に左・上の連続空き長を割り当てる。同一対角線上で辺長が両方の長さ以下なら四辺が空く。有効化された右下を Fenwick 木に入れ、左上から届く距離内の登録数を足す。

## 計算量・制約

$S=HW, D=\min(H,W)$ として時間 $O(S\log(D+1))$、空間 $O(S)$。
