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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumHeadsLineFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumHeadsLineFlips.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumHeadsLineFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumHeadsLineFlips.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    struct HeadsLinePlan {\n    int heads;\n    std::vector<int> rows, columns;\n\
    };\ninline std::optional<HeadsLinePlan> maximum_heads_line_flips(const Bits &g)\
    \ {\n    auto [h, w] = detail::bits(g);\n    int n = std::min(h, w), k = std::max(h,\
    \ w);\n    if (n > 20)\n        return std::nullopt;\n    std::vector<int> ones(k);\n\
    \    auto at = [&](int i, int j) { return (h <= w ? g[i][j] : g[j][i]) == '1';\
    \ };\n    for (int i = 0; i < n; ++i)\n        for (int j = 0; j < k; ++j)\n \
    \           ones[j] += at(i, j);\n    int best = -1, mask = 0;\n    for (int m\
    \ = 0; m < (1 << n); ++m) {\n        int gray = m ^ (m >> 1);\n        if (m)\
    \ {\n            int bit = std::countr_zero(static_cast<unsigned>(m)), sign =\
    \ (gray >> bit & 1) ? 1 : -1;\n            for (int j = 0; j < k; ++j)\n     \
    \           ones[j] += sign * (at(bit, j) ? -1 : 1);\n        }\n        int score\
    \ = 0;\n        for (int x : ones)\n            score += std::max(x, n - x);\n\
    \        if (score > best) {\n            best = score;\n            mask = gray;\n\
    \        }\n    }\n    HeadsLinePlan plan{best, {}, {}};\n    auto &short_flip\
    \ = h <= w ? plan.rows : plan.columns, &long_flip = h <= w ? plan.columns : plan.rows;\n\
    \    for (int i = 0; i < n; ++i)\n        if (mask >> i & 1)\n            short_flip.push_back(i);\n\
    \    for (int j = 0; j < k; ++j) {\n        int cnt = 0;\n        for (int i =\
    \ 0; i < n; ++i)\n            cnt += at(i, j) ^ (mask >> i & 1);\n        if (cnt\
    \ < n - cnt)\n            long_flip.push_back(j);\n    }\n    return plan;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumHeadsLineFlips.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumHeadsLineFlips.hpp
layout: document
title: "\u4EFB\u610F\u884C\u30FB\u5217\u306E\u53CD\u8EE2\u306B\u3088\u308B\u4E8C\u5024\
  1\u30BB\u30EB\u6570\u306E\u6700\u5927\u5316"
---

一行または一列をまとめて反転できる硬貨盤に対し、表の枚数の最大値と、それを実現する反転を求める。

## API

`maximum_heads_line_flips(P)`（名前空間 `eez::daily::board`）

`'1'` が表。短辺20以下で厳密解。超える場合は `nullopt`。`rows` と `columns` は一度ずつ反転する添字であり、手数は最小化しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumHeadsLineFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=maximum_heads_line_flips({"01","10"}); assert(p && p->heads==4);
}
~~~
{% endraw %}

## 判定の根拠

短辺側の反転集合を固定すると、残る各線は多数側が表になるように独立に選べる。短辺の反転はグレイ順に全列挙し、各線の表数を一箇所ずつ更新する。

## 計算量と契約

短辺 $S$、長辺 $L$ で時間 $O(HW+2^S(L+1))$、追加領域 $O(L)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
