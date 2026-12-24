---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChocolateFullLineCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChocolateFullLineCuts.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChocolateFullLineCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChocolateFullLineCuts.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nenum\
    \ class ChocolateVerdict { solved, impossible, width_limit };\nstruct ChocolatePlan\
    \ {\n    ChocolateVerdict verdict;\n    std::vector<int> rows, columns;\n}; //\
    \ cut immediately before index\n// Entire horizontal/vertical cuts; at most k\
    \ one-cells in EVERY resulting rectangle.\ninline ChocolatePlan chocolate_full_line_cuts(const\
    \ Bits &p, int k, int short_limit = 15) {\n    if (k < 0 || short_limit < 0 ||\
    \ short_limit > 24)\n        throw std::invalid_argument(\"invalid cut capacity\
    \ or short_limit\");\n    auto [h, w] = detail::bits(p);\n    int ones = 0;\n\
    \    for (auto const &r : p)\n        ones += static_cast<int>(std::count(r.begin(),\
    \ r.end(), '1'));\n    if (ones <= k)\n        return {ChocolateVerdict::solved,\
    \ {}, {}};\n    if (!k)\n        return {ChocolateVerdict::impossible, {}, {}};\n\
    \    bool tr = h > w;\n    if (tr)\n        std::swap(h, w);\n    if (h > short_limit)\n\
    \        return {ChocolateVerdict::width_limit, {}, {}};\n    ChocolatePlan best{ChocolateVerdict::impossible,\
    \ {}, {}};\n    for (std::uint32_t mask = 0; mask < (std::uint32_t(1) << (h -\
    \ 1)); ++mask) {\n        std::vector<int> cuts, other, group(h);\n        for\
    \ (int i = 1; i < h; ++i) {\n            if ((mask >> (i - 1)) & 1)\n        \
    \        cuts.push_back(i);\n            group[i] = static_cast<int>(cuts.size());\n\
    \        }\n        std::vector<int> sum(cuts.size() + 1), v(sum.size());\n  \
    \      bool good = true;\n        for (int j = 0; j < w && good; ++j) {\n    \
    \        std::fill(v.begin(), v.end(), 0);\n            for (int i = 0; i < h;\
    \ ++i)\n                v[group[i]] += (tr ? p[j][i] : p[i][j]) - '0';\n     \
    \       bool need = false;\n            for (std::size_t x = 0; x < v.size();\
    \ ++x) {\n                if (v[x] > k)\n                    good = false;\n \
    \               if (v[x] + sum[x] > k)\n                    need = true;\n   \
    \         }\n            if (!good)\n                break;\n            if (need)\
    \ {\n                other.push_back(j);\n                sum = v;\n         \
    \   } else\n                for (std::size_t x = 0; x < v.size(); ++x)\n     \
    \               sum[x] += v[x];\n        }\n        if (good && (best.verdict\
    \ != ChocolateVerdict::solved ||\n                     cuts.size() + other.size()\
    \ < best.rows.size() + best.columns.size())) {\n            if (tr)\n        \
    \        std::swap(cuts, other);\n            best = {ChocolateVerdict::solved,\
    \ std::move(cuts), std::move(other)};\n        }\n    }\n    return best;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChocolateFullLineCuts.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChocolateFullLineCuts.hpp
layout: document
title: "\u5404\u7247\u306E 1 \u304C\u4E0A\u9650\u4EE5\u4E0B\u306B\u306A\u308B\u5168\
  \u5E45\u5207\u65AD"
---

二値盤面を、端から端まで通る水平線・垂直線で分ける。各長方形内の 1 が高々 $K$ 個になる最小切断数を求める。既存の片だけを切るギロチン分割とは異なる。

## API

`chocolate_full_line_cuts(p,k,short_limit=15)`（名前空間 `eez::daily::board`）

`ChocolatePlan{verdict,rows,columns}`。切れ目はその番号の直前。`solved,impossible,width_limit` を区別する。短辺上限 $0$～$24$、$K\ge0$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChocolateFullLineCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=chocolate_full_line_cuts({"11","11"},1);
    assert(v.verdict==ChocolateVerdict::solved && v.rows.size()+v.columns.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

短い軸の切れ目集合を列挙する。それを固定したら、各帯の 1 の合計を維持し、いずれかが超える最初の列の直前に切れ目を置く。非負なので、もっと早く切るより次の区間を狭めず、この貪欲法で切れ目数が最小。単独の一列で容量を超す帯があればその候補は不可。

## 計算量と契約

短辺を $S$ として時間 $O(HW2^S)$、追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
