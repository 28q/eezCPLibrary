---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSingleCellCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSingleCellCut.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneSingleCellCut.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSingleCellCut.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSingleCellCut.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MonotoneCellCut {\n  bool already_disconnected;\n  std::optional<Cell>\
    \ cell;\n};\ninline MonotoneCellCut monotone_single_cell_cut(const Bits &a) {\n\
    \  auto [h, w] = detail::bits(a);\n  int n = h * w;\n  if (!n) {\n    return {true,\
    \ {}};\n  }\n  std::vector<bool> from(n), to(n);\n  for (int i = 0; i < n; ++i)\
    \ {\n    from[i] =\n        a[i / w][i % w] == '1' && (i == 0 || (i >= w && from[i\
    \ - w]) || (i % w && from[i - 1]));\n  }\n  if (!from.back()) {\n    return {true,\
    \ {}};\n  }\n  std::vector<int> num(h + w - 1), who(h + w - 1);\n  for (int i\
    \ = n - 1; i >= 0; --i) {\n    int r = i / w, c = i % w;\n    to[i] = a[r][c]\
    \ == '1' && (i == n - 1 || (r + 1 < h && to[i + w]) || (c + 1 < w && to[i + 1]));\n\
    \    if (from[i] && to[i]) {\n      ++num[r + c];\n      who[r + c] = i;\n   \
    \ }\n  }\n  for (int d = 1; d + 1 < int(num.size()); ++d) {\n    if (num[d] ==\
    \ 1) {\n      return {false, Cell{who[d] / w, who[d] % w}};\n    }\n  }\n  return\
    \ {false, {}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneSingleCellCut.hpp
  requiredBy:
  - tests/sequence_grid2_33.cpp
  - tests/sequence_grid2_33_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneSingleCellCut.hpp
layout: document
title: "\u53F3\u4E0B\u8DEF\u3092\u3059\u3079\u3066\u906E\u308B\u5185\u90E8\u30BB\u30EB\
  \u4E00\u3064\u3092\u898B\u3064\u3051\u308B"
---

0/1盤で、1を通り左上から右または下へ移動して右下に到達する。端点以外の1を高々一つ0にして全経路を切れるかを求める。

## API

`monotone_single_cell_cut(bits)`。端点は変更しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSingleCellCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=monotone_single_cell_cut({"11","01"}); assert((v.cell==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

入口から到達でき出口へ進めるセルだけが経路上にある。各経路は各反対角線を1セルずつ通るため、有効セルが1個だけの中間層があればそれが全路を遮る。逆にあるセルが全路を通るなら、同層の別の有効セルを通る経路は存在できない。

## 計算量・制約

時間・空間ともに $O(HW)$。
