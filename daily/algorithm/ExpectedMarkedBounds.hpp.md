---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedMarkedBounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpectedMarkedBounds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExpectedMarkedBounds.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedMarkedBounds.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpectedMarkedBounds.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int expected_marked_bounds(int h, int w, int k) {\n  constexpr std::int64_t\
    \ p = 998244353;\n  if (h <= 0 || w <= 0 || std::int64_t(h) * w >= p || k < 1\
    \ || k > h * w) {\n    throw std::invalid_argument(\"size or count\");\n  }\n\
    \  int n = h * w;\n  auto power = [](std::int64_t a, std::int64_t e) {\n    std::int64_t\
    \ v = 1;\n    while (e) {\n      if (e & 1) {\n        v = v * a % p;\n      }\n\
    \      a = a * a % p;\n      e >>= 1;\n    }\n    return v;\n  };\n  std::vector<int>\
    \ fact(n + 1), inv(n + 1);\n  fact[0] = 1;\n  for (int i = 1; i <= n; ++i) {\n\
    \    fact[i] = std::int64_t(fact[i - 1]) * i % p;\n  }\n  inv[n] = power(fact[n],\
    \ p - 2);\n  for (int i = n; i; --i) {\n    inv[i - 1] = std::int64_t(inv[i])\
    \ * i % p;\n  }\n  auto choose = [&](int m) -> std::int64_t {\n    if (m < k)\
    \ {\n      return 0;\n    }\n    return std::int64_t(fact[m]) * inv[k] % p * inv[m\
    \ - k] % p;\n  };\n  std::int64_t sum = 0;\n  constexpr int bin[] = {1, 2, 1};\n\
    \  for (int y = 1; y <= h; ++y) {\n    for (int x = 1; x <= w; ++x) {\n      std::int64_t\
    \ count = 0;\n      for (int a = 0; a <= 2; ++a) {\n        for (int b = 0; b\
    \ <= 2; ++b) {\n          auto v = choose(std::max(y - a, 0) * std::max(x - b,\
    \ 0)) * bin[a] * bin[b];\n          count += ((a + b) & 1) ? -v : v;\n       \
    \ }\n      }\n      count = (count % p + p) % p;\n      sum = (sum + count * (y\
    \ * x) % p * (h - y + 1) % p * (w - x + 1)) % p;\n    }\n  }\n  return static_cast<int>(sum\
    \ * power(choose(n), p - 2) % p);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExpectedMarkedBounds.hpp
  requiredBy:
  - tests/sequence_grid2_12.cpp
  - tests/sequence_grid2_12_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExpectedMarkedBounds.hpp
layout: document
title: "K\u30BB\u30EB\u3092\u5747\u7B49\u306B\u9078\u3076\u3068\u304D\u306E\u6700\u5C0F\
  \u5916\u63A5\u77E9\u5F62\u306E\u671F\u5F85\u9762\u7A4D"
---

H×W 個の全セルから相異なる K セルを等確率に選ぶ。選んだセルをすべて含む最小軸平行矩形の期待面積を法 998244353 で求める。

## API

`expected_marked_bounds(h,w,k)`。1≤K≤HW<998244353。K=1 は常に1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExpectedMarkedBounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(expected_marked_bounds(2,2,4)==4);
}
~~~
{% endraw %}

## 正当性

各候補矩形がちょうど外接矩形になるには上下左右の各辺に少なくとも1個の選択点が必要。空の辺を包除して場合の数を求め、面積と配置数を掛ける。全組合せ数で割れば期待値になる。1行・1列で重なった辺を除く際は残余辺長を0未満にしない。

## 計算量・制約

法を $p$ として時間 $O(HW+\log p)$、領域 $O(HW)$。
