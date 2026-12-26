---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VacantRectangleSizeInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VacantRectangleSizeInventory.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/VacantRectangleSizeInventory.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/VacantRectangleSizeInventory.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VacantRectangleSizeInventory.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::vector<std::int64_t>> vacant_rectangle_size_inventory(const\
    \ Bits &g) {\n  auto [h, w] = detail::bits(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  std::vector<std::vector<std::int64_t>> out(h, std::vector<std::int64_t>(w));\n\
    \  std::vector<int> height(w), prev(w), stack;\n  stack.reserve(w);\n  for (auto\
    \ &row : g) {\n    for (int j = 0; j < w; ++j) {\n      height[j] = row[j] ==\
    \ '0' ? height[j] + 1 : 0;\n    }\n    stack.clear();\n    for (int j = 0; j <\
    \ w; ++j) {\n      while (!stack.empty() && height[stack.back()] >= height[j])\
    \ {\n        stack.pop_back();\n      }\n      prev[j] = stack.empty() ? -1 :\
    \ stack.back();\n      stack.push_back(j);\n    }\n    stack.clear();\n    for\
    \ (int j = w - 1; j >= 0; --j) {\n      while (!stack.empty() && height[stack.back()]\
    \ > height[j]) {\n        stack.pop_back();\n      }\n      int end = stack.empty()\
    \ ? w : stack.back();\n      stack.push_back(j);\n      if (!height[j]) {\n  \
    \      continue;\n      }\n      int a = j - prev[j], b = end - j;\n      auto\
    \ &diff = out[height[j] - 1];\n      ++diff[0];\n      if (a < w) {\n        --diff[a];\n\
    \      }\n      if (b < w) {\n        --diff[b];\n      }\n      if (std::int64_t(a)\
    \ + b < w) {\n        ++diff[a + b];\n      }\n    }\n  }\n  for (int i = 0; i\
    \ < h; ++i) {\n    std::int64_t delta = 0, total = 0;\n    for (auto &x : out[i])\
    \ {\n      delta += x;\n      total += delta;\n      x = total;\n    }\n  }\n\
    \  for (int i = h - 2; i >= 0; --i) {\n    for (int j = 0; j < w; ++j) {\n   \
    \   out[i][j] += out[i + 1][j];\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VacantRectangleSizeInventory.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VacantRectangleSizeInventory.hpp
layout: document
title: "\u5168\u30B5\u30A4\u30BA\u306E\u9577\u65B9\u5F62\u30B9\u30BF\u30F3\u30D7\u3092\
  \u7A7A\u304D\u30DE\u30B9\u306B\u7F6E\u304F\u65B9\u6CD5\u6570"
---

空き・障害物の盤面に対し、すべての高さと幅の組について、障害物に重ならずに長方形を置ける左上隅の個数をまとめて求める。

## API

`vacant_rectangle_size_inventory(g)`。0は空き、1は障害物。配置は移動したものを区別し、高さ・幅は交換しない。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VacantRectangleSizeInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=vacant_rectangle_size_inventory({"00","00"});
    assert((a==std::vector<std::vector<std::int64_t>>{{4,2},{2,1}}));
}
~~~
{% endraw %}

## 正当性

各底行について縦の空き連長を並べる。横区間の高さはその区間の最小連長まで選べる。各区間を最小値の最右列に割り当てると、そこから伸ばせる左側選択肢 A 個・右側 B 個に対し、幅ごとの個数は二つの連続した1列の畳み込みで台形になる。幅方向の二階差分の4点に加算し、最後に最小連長以上を高さ方向に累積する。

## 計算量・制約

時間・領域 $O(HW)$。総配置数ではなく各サイズの個数を64ビットで返す。
