---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StockedSquareCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedSquareCover.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StockedSquareCover.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedSquareCover.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedSquareCover.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct SquarePaper {\n  Cell at;\n  int side;\n\
    };\ninline std::optional<std::vector<SquarePaper>> stocked_square_cover(Bits g,\n\
    \                                                                    std::array<int,\
    \ 5> stock) {\n  auto [h, w] = detail::bits(g);\n  if (h > 10 || w > 10) {\n \
    \   throw std::invalid_argument(\"board bound\");\n  }\n  for (int v : stock)\
    \ {\n    if (v < 0 || v > 5) {\n      throw std::invalid_argument(\"stock\");\n\
    \    }\n  }\n  int left = 0;\n  for (auto const &row : g) {\n    left += std::count(row.begin(),\
    \ row.end(), '1');\n  }\n  std::optional<std::vector<SquarePaper>> best;\n  std::vector<SquarePaper>\
    \ path;\n  auto rec = [&](auto &&self, int start, int remain) -> void {\n    if\
    \ (!remain) {\n      if (!best || path.size() < best->size()) {\n        best\
    \ = path;\n      }\n      return;\n    }\n    if (best && path.size() + static_cast<std::size_t>((remain\
    \ + 24) / 25) >= best->size()) {\n      return;\n    }\n    int supply = 0;\n\
    \    for (int i = 0; i < 5; ++i) {\n      supply += (i + 1) * (i + 1) * stock[i];\n\
    \    }\n    if (supply < remain) {\n      return;\n    }\n    while (g[start /\
    \ w][start % w] == '0') {\n      ++start;\n    }\n    int r = start / w, c = start\
    \ % w;\n    for (int z = 5; z; --z) {\n      if (!stock[z - 1] || r + z > h ||\
    \ c + z > w) {\n        continue;\n      }\n      bool fits = true;\n      for\
    \ (int i = r; i < r + z && fits; ++i) {\n        for (int j = c; j < c + z; ++j)\
    \ {\n          if (g[i][j] == '0') {\n            fits = false;\n            break;\n\
    \          }\n        }\n      }\n      if (!fits) {\n        continue;\n    \
    \  }\n      auto fill = [&](char ch) {\n        for (int i = r; i < r + z; ++i)\
    \ {\n          std::fill_n(g[i].begin() + c, z, ch);\n        }\n      };\n  \
    \    fill('0');\n      --stock[z - 1];\n      path.push_back({{r, c}, z});\n \
    \     self(self, start + 1, remain - z * z);\n      path.pop_back();\n      ++stock[z\
    \ - 1];\n      fill('1');\n    }\n  };\n  rec(rec, 0, left);\n  return best;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StockedSquareCover.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StockedSquareCover.hpp
layout: document
title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u6B63\u65B9\u5F62\u306B\u3088\u308B\u4E8C\
  \u50241\u30BB\u30EB\u306E\u975E\u91CD\u8907\u5B8C\u5168\u88AB\u8986\u306E\u6700\u5C11\
  \u500B\u6570"
---

10×10以下の二値盤で、1..5の各辺長に有限の在庫がある。1セルちょうど全部を、0セルにかからず重ならない正方形紙で覆うときの最少枚数と貼り方を求める。

## API

`stocked_square_cover(target,stock)`。長さ5の stock の i 番が辺長 i+1 の枚数で各0..5。空目標なら空の貼り方に成功する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StockedSquareCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=stocked_square_cover({"11","11"},{1,1,0,0,0});
    assert(t&&t->size()==1 && (*t)[0].side==2);
}
~~~
{% endraw %}

## 正当性

最初の未被覆1セルを見つける。それを覆う次の紙の左上はこのセル以外にできない。上または左に広げれば、より早いセルに重複するか0セルを覆ってしまうためである。そこに合法な各辺長を置いて再帰し、得られた最短証人を保持する。

## 計算量・制約

枚数上限 $P=\sum stock_i\le25$、セル数 $S\le100$ とし、保守的な時間上界 $O(S5^P)$、領域 $O(S+P)$。
