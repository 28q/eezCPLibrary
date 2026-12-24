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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualChipWaffleCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualChipWaffleCuts.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualChipWaffleCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualChipWaffleCuts.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct WaffleCuts {\n    std::vector<int> row_ends,\
    \ col_ends;\n};\ninline std::optional<WaffleCuts> equal_chip_waffle_cuts(const\
    \ Bits &g, int rows, int cols) {\n    auto [h, w] = detail::bits(g);\n    detail::positive(rows,\
    \ cols);\n    if (rows > h || cols > w)\n        return std::nullopt;\n    std::vector<int>\
    \ a(h), b(w);\n    int chips = 0;\n    for (int i = 0; i < h; ++i)\n        for\
    \ (int j = 0; j < w; ++j)\n            if (g[i][j] == '1') {\n               \
    \ ++a[i];\n                ++b[j];\n                ++chips;\n            }\n\
    \    if (chips % (rows * cols))\n        return std::nullopt;\n    auto split\
    \ = [&](const std::vector<int> &v, int parts) {\n        std::vector<int> ends;\n\
    \        int target = chips / parts, sum = 0;\n        for (int i = 0; i < int(v.size());\
    \ ++i) {\n            sum += v[i];\n            if (int(ends.size()) < parts -\
    \ 1 && sum == target) {\n                ends.push_back(i + 1);\n            \
    \    sum = 0;\n            }\n        }\n        if (int(ends.size()) + 1 != parts\
    \ || sum != target)\n            return std::vector<int>{};\n        ends.push_back(static_cast<int>(v.size()));\n\
    \        return ends;\n    };\n    WaffleCuts z{split(a, rows), split(b, cols)};\n\
    \    if (z.row_ends.empty() || z.col_ends.empty())\n        return std::nullopt;\n\
    \    int t = 0;\n    for (int y : z.row_ends) {\n        int l = 0;\n        for\
    \ (int x : z.col_ends) {\n            int num = 0;\n            for (int i = t;\
    \ i < y; ++i)\n                for (int j = l; j < x; ++j)\n                 \
    \   num += g[i][j] == '1';\n            if (num != chips / (rows * cols))\n  \
    \              return std::nullopt;\n            l = x;\n        }\n        t\
    \ = y;\n    }\n    return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualChipWaffleCuts.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualChipWaffleCuts.hpp
layout: document
title: "\u5168\u3066\u306E\u9577\u65B9\u5F62\u306B\u540C\u3058\u500B\u6570\u306E\u30C1\
  \u30C3\u30D7\u304C\u5165\u308B\u683C\u5B50\u5207\u65AD"
---

二値盤を $R$ 個の水平帯と $C$ 個の垂直帯に切り、$RC$ 個全ての非空長方形に等しい黒マス数を含められるかを判定する。

## API

`equal_chip_waffle_cuts(P,rows,cols)`（名前空間 `eez::daily::board`）

正の帯数を指定する（切断本数ではない）。`row_ends`, `col_ends` は最終辺を含む排他的な終端の列。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualChipWaffleCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=equal_chip_waffle_cuts({"11","11"},2,2); assert(r && r->row_ends[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各水平帯の合計と各垂直帯の合計は強制される。累積和が必要量に達した最初の位置で切る。別の切り方で動かせるのは黒を一個も含まない行・列だけなので、最後に区画ごとの個数を照合すれば十分。

## 計算量と契約

時間 $O(HW+H+W)$、追加領域 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
