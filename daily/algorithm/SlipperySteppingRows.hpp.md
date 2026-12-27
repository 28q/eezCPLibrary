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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlipperySteppingRows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlipperySteppingRows.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SlipperySteppingRows.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SlipperySteppingRows.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlipperySteppingRows.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::int64_t>\nslippery_stepping_rows(const\
    \ std::vector<std::vector<std::pair<int, int>>> &rows, int k) {\n  if (k < 0 ||\
    \ rows.size() > 100000) {\n    throw std::invalid_argument(\"bounds\");\n  }\n\
    \  int n = rows.size();\n  for (const auto &row : rows) {\n    for (auto [x, s]\
    \ : row) {\n      if (x < -100000 || x > 100000 || s < 0 || s > 100000) {\n  \
    \      throw std::invalid_argument(\"stone\");\n      }\n    }\n  }\n  k = std::min(k,\
    \ (n + 1) / 2);\n  const std::vector<std::pair<int, int>> bank{{0, 0}};\n  auto\
    \ rocks = [&](int i) -> const auto & { return i == 0 || i == n + 1 ? bank : rows[i\
    \ - 1]; };\n  using I = std::int64_t;\n  I inf = std::numeric_limits<I>::max();\n\
    \  std::array<std::vector<I>, 3> dp;\n  for (int i = 0; i <= n + 1; ++i) {\n \
    \   const auto &to = rocks(i);\n    if (to.size() > std::size_t(20000000 / (k\
    \ + 1))) {\n      throw std::length_error(\"states per row\");\n    }\n    auto\
    \ &layer = dp[i % 3];\n    layer.assign(to.size() * std::size_t(k + 1), inf);\n\
    \    if (!i) {\n      layer[0] = 0;\n      continue;\n    }\n    for (int step\
    \ = 1; step <= 2 && step <= i; ++step) {\n      int j = i - step;\n      const\
    \ auto &from = rocks(j);\n      const auto &old = dp[j % 3];\n      for (std::size_t\
    \ s = 0; s < from.size(); ++s) {\n        for (std::size_t t = 0; t < to.size();\
    \ ++t) {\n          const auto [x, a] = from[s];\n          const auto [y, b]\
    \ = to[t];\n          I cost = j == 0 || i == n + 1 ? 0 : I(a + b) * std::abs(x\
    \ - y);\n          for (int c = 0; c + step - 1 <= k; ++c) {\n            I d\
    \ = old[s * (k + 1) + c];\n            if (d == inf) {\n              continue;\n\
    \            }\n            auto &e = layer[t * (k + 1) + c + step - 1];\n   \
    \         e = std::min(e, d + cost);\n          }\n        }\n      }\n    }\n\
    \  }\n  const auto &end = dp[(n + 1) % 3];\n  I v = *std::min_element(end.begin(),\
    \ end.end());\n  if (v == inf) {\n    return std::nullopt;\n  }\n  return v;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlipperySteppingRows.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlipperySteppingRows.hpp
layout: document
title: "\u4E00\u884C\u98DB\u3070\u3057\u56DE\u6570\u3092\u5236\u9650\u3057\u3066\u6ED1\
  \u308B\u77F3\u306E\u5DDD\u3092\u6700\u5C11\u5371\u967A\u3067\u6E21\u308B"
---

各行の石に列座標と滑り度がある。次行へのジャンプのほか、高々 K 回だけ二行進める。石同士の危険度は滑り度の和×列差の絶対値、岸の発着は0。総危険度を最小化する。

## API

`slippery_stepping_rows(rows,k)`。石は {column,slipperiness}。座標の絶対値・滑り度・行数は10万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlipperySteppingRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using P=std::pair<int,int>; std::vector<std::vector<P>> a={{{0,1}},{{5,2}}};
    assert(slippery_stepping_rows(a,0)==15 && slippery_stepping_rows(a,1)==0);
}
~~~
{% endraw %}

## 正当性

行・着地石・使用券数を状態とし、次の行か二つ先の行へ遷移する。両岸を仮想の一石として足せば岸に接する飛び越しも扱える。

## 計算量・制約

一行最大 $P$ 石、行数 $N$、予算 $K$ として時間 $O((N+1)(K+1)(P+1)^2)$、入力を除く空間 $O((K+1)(P+1))$。
