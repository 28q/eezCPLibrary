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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FreeSquareRectangleTiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeSquareRectangleTiling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FreeSquareRectangleTiling.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeSquareRectangleTiling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeSquareRectangleTiling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\nstruct FreeSquareTile {\n  Cell at;\n  int side;\n\
    };\ninline std::vector<FreeSquareTile> free_square_rectangle_tiling(int h, int\
    \ w) {\n  if (h < 1 || w < 1 || h > 13 || w > 13) {\n    throw std::invalid_argument(\"\
    1..13\");\n  }\n  bool tr = h < w;\n  if (tr) {\n    std::swap(h, w);\n  }\n \
    \ std::vector<int> level(w);\n  std::vector<FreeSquareTile> cur, best;\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      best.push_back({{r,\
    \ c}, 1});\n    }\n  }\n  std::unordered_map<std::uint64_t, int> memo;\n  auto\
    \ dfs = [&](auto &&self) -> void {\n    if (cur.size() >= best.size()) {\n   \
    \   return;\n    }\n    int p = std::min_element(level.begin(), level.end()) -\
    \ level.begin(), v = level[p];\n    if (v == h) {\n      best = cur;\n      return;\n\
    \    }\n    std::uint64_t key = 0;\n    for (int a : level) {\n      key = key\
    \ * 14 + a;\n    }\n    auto [it, ins] = memo.emplace(key, int(cur.size()));\n\
    \    if (!ins) {\n      if (it->second <= int(cur.size())) {\n        return;\n\
    \      }\n      it->second = cur.size();\n    }\n    int m = 0;\n    while (p\
    \ + m < w && v + m < h && level[p + m] == v) {\n      ++m;\n    }\n    for (int\
    \ s = m; s > 0; --s) {\n      for (int j = 0; j < s; ++j) {\n        level[p +\
    \ j] += s;\n      }\n      cur.push_back({{v, p}, s});\n      self(self);\n  \
    \    cur.pop_back();\n      for (int j = 0; j < s; ++j) {\n        level[p + j]\
    \ -= s;\n      }\n    }\n  };\n  dfs(dfs);\n  if (tr) {\n    for (auto &v : best)\
    \ {\n      std::swap(v.at.r, v.at.c);\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FreeSquareRectangleTiling.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FreeSquareRectangleTiling.hpp
layout: document
title: "\u5207\u65AD\u65B9\u5411\u306B\u5236\u7D04\u3092\u8AB2\u3055\u305A\u9577\u65B9\
  \u5F62\u3092\u6700\u5C11\u679A\u6570\u306E\u6B63\u65B9\u5F62\u3067\u6577\u304D\u8A70\
  \u3081\u308B"
---

辺長が13以下の整数長方形を、任意の整数辺長の正方形で隙間も重なりもなく埋める。途中で長方形を二分する必要はなく、非ギロチン配置も含め最少枚数と配置を求める。

## API

`free_square_rectangle_tiling(h,w)`。両辺は1..13。11×13は6枚。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FreeSquareRectangleTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=free_square_rectangle_tiling(2,3); assert(z.size()==3);
}
~~~
{% endraw %}

## 正当性

高さの最も低い未充填位置を左から選ぶ。その位置を埋める次の正方形は、同じ高さが連続する列範囲でそこを左端として必ず置ける。全合法サイズを試し、同じ高さ列へより少ない枚数で到達した状態のみ残せば最適解を失わない。

## 計算量・制約

$W=\min(H_0,W_0),H=\max(H_0,W_0)$。高さ状態は最大 $(H+1)^W$。同一状態での採用枚数更新は $HW$ 回以下、各更新に $O(W^2)$ で、指数時間の小盤専用。
