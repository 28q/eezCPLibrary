---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaDominoRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaDominoRectangle.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaDominoRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaDominoRectangle.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Tile an empty H-by-W rectangle with exactly horizontal domino count k.\ninline\
    \ std::optional<std::vector<std::pair<Cell, Cell>>> quota_domino_rectangle(int\
    \ h, int w,\n                                                                \
    \                std::int64_t k) {\n    if (h < 0 || w < 0 || std::int64_t(h)\
    \ * w > INT32_MAX - 1)\n        throw std::length_error(\"domino board dimensions\"\
    );\n    int area = h * w;\n    if (k < 0 || k > area / 2 || area % 2)\n      \
    \  return {};\n    std::vector<std::pair<Cell, Cell>> out;\n    if (!area)\n \
    \       return out;\n    int top = h & 1, left = w & 1;\n    if (top)\n      \
    \  k -= w / 2;\n    auto rem = std::int64_t(h - top) * (w - left) / 2;\n    if\
    \ (k < 0 || k > rem || k % 2)\n        return {};\n    if (top)\n        for (int\
    \ j = 0; j < w; j += 2)\n            out.emplace_back(Cell{0, j}, Cell{0, j +\
    \ 1});\n    if (left)\n        for (int i = 0; i < h; i += 2)\n            out.emplace_back(Cell{i,\
    \ 0}, Cell{i + 1, 0});\n    for (int i = top; i < h; i += 2)\n        for (int\
    \ j = left; j < w; j += 2)\n            if (k) {\n                out.emplace_back(Cell{i,\
    \ j}, Cell{i, j + 1});\n                out.emplace_back(Cell{i + 1, j}, Cell{i\
    \ + 1, j + 1});\n                k -= 2;\n            } else {\n             \
    \   out.emplace_back(Cell{i, j}, Cell{i + 1, j});\n                out.emplace_back(Cell{i,\
    \ j + 1}, Cell{i + 1, j + 1});\n            }\n    return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuotaDominoRectangle.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuotaDominoRectangle.hpp
layout: document
title: "\u6A2A\u5411\u304D\u679A\u6570\u3092\u6307\u5B9A\u3057\u3066\u30C9\u30DF\u30CE\
  \u3067\u6577\u304D\u8A70\u3081\u308B"
---

空の長方形に対し、横向きドミノをちょうど $K$ 枚使い、残りを縦向きドミノにして全セルを一度ずつ覆う配置を求める。

## API

`quota_domino_rectangle(h,w,k)`（名前空間 `eez::daily::board`）

`optional<vector<pair<Cell,Cell>>>`。各要素は実際の一枚の両端。奇面積や数量不足では `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuotaDominoRectangle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=quota_domino_rectangle(3,4,2);
    assert(p && p->size()==6);
}
~~~
{% endraw %}

## 判定の根拠

高さが奇数なら各列で縦ドミノだけでは埋まらないため、少なくとも幅の半分の横ドミノが必要。最初の行を横で埋める。幅が奇数なら同様に一列を縦で埋める。残った偶数×偶数では横枚数は偶数でなければならない（交互の列にあるセル数を法二で数える）。$2\times2$ ごとに横二つか縦二つを選べば、許される全偶数を実現できる。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
