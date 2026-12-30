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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingPaperFoldPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingPaperFoldPlan.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingPaperFoldPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingPaperFoldPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ PaperFold {\n    bool row, drop_low;\n    int crease;\n}; // crease before line\
    \ index in original coordinates\nenum class FoldVerdict { solved, impossible,\
    \ axis_limit };\nstruct PaperPlan {\n    FoldVerdict verdict;\n    std::vector<PaperFold>\
    \ folds;\n};\n// Fold the shorter side onto the longer (either if tied); overlapping\
    \ printed cells must match.\ninline PaperPlan matching_paper_fold_plan(const Matrix\
    \ &p, const Matrix &q, int max_axis = 120) {\n    if (max_axis < 0 || max_axis\
    \ > 1000)\n        throw std::invalid_argument(\"invalid max_axis\");\n    auto\
    \ [h, w] = detail::shape(p);\n    auto [a, b] = detail::shape(q);\n    if (p ==\
    \ q)\n        return {FoldVerdict::solved, {}};\n    if (!h || !w || !a || !b\
    \ || a > h || b > w)\n        return {FoldVerdict::impossible, {}};\n    if (h\
    \ > max_axis || w > max_axis)\n        return {FoldVerdict::axis_limit, {}};\n\
    \    struct Parent {\n        int l = -1, r = -1;\n    };\n    using Table = std::vector<std::vector<Parent>>;\n\
    \    auto axis = [&](bool row, int n, int other) {\n        auto equal = [&](int\
    \ i, int j) {\n            for (int k = 0; k < other; ++k)\n                if\
    \ ((row ? p[i][k] : p[k][i]) != (row ? p[j][k] : p[k][j]))\n                 \
    \   return false;\n            return true;\n        };\n        std::vector<int>\
    \ radius(n);\n        for (int k = 1; k < n; ++k)\n            while (radius[k]\
    \ < std::min(k, n - k) && equal(k - 1 - radius[k], k + radius[k]))\n         \
    \       ++radius[k];\n        Table par(n + 1, std::vector<Parent>(n + 1));\n\
    \        par[0][n] = {0, n};\n        for (int len = n; len >= 2; --len)\n   \
    \         for (int l = 0; l <= n - len; ++l) {\n                int r = l + len;\n\
    \                if (par[l][r].l < 0)\n                    continue;\n       \
    \         for (int k = l + 1; k < r; ++k) {\n                    int low = k -\
    \ l, high = r - k;\n                    if (radius[k] < std::min(low, high))\n\
    \                        continue;\n                    if (low <= high && par[k][r].l\
    \ < 0)\n                        par[k][r] = {l, r};\n                    if (high\
    \ <= low && par[l][k].l < 0)\n                        par[l][k] = {l, r};\n  \
    \              }\n            }\n        return par;\n    };\n    auto ro = axis(true,\
    \ h, w), co = axis(false, w, h);\n    for (int t = 0; t <= h - a; ++t)\n     \
    \   if (ro[t][t + a].l >= 0)\n            for (int l = 0; l <= w - b; ++l)\n \
    \               if (co[l][l + b].l >= 0) {\n                    bool match = true;\n\
    \                    for (int i = 0; i < a && match; ++i)\n                  \
    \      for (int j = 0; j < b; ++j)\n                            if (p[t + i][l\
    \ + j] != q[i][j]) {\n                                match = false;\n       \
    \                         break;\n                            }\n            \
    \        if (!match)\n                        continue;\n                    PaperPlan\
    \ ans{FoldVerdict::solved, {}};\n                    auto append = [&](const Table\
    \ &tab, int x, int y, bool row, int n) {\n                        std::vector<PaperFold>\
    \ v;\n                        while (x != 0 || y != n) {\n                   \
    \         auto prev = tab[x][y];\n                            bool lo = prev.l\
    \ != x;\n                            v.push_back({row, lo, lo ? x : y});\n   \
    \                         x = prev.l;\n                            y = prev.r;\n\
    \                        }\n                        ans.folds.insert(ans.folds.end(),\
    \ v.rbegin(), v.rend());\n                    };\n                    append(ro,\
    \ t, t + a, true, h);\n                    append(co, l, l + b, false, w);\n \
    \                   return ans;\n                }\n    return {FoldVerdict::impossible,\
    \ {}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MatchingPaperFoldPlan.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatchingPaperFoldPlan.hpp
layout: document
title: "\u5BFE\u5FDC\u30BB\u30EB\u304C\u4E00\u81F4\u3059\u308B\u90E8\u5206\u884C\u5217\
  \u306E\u53CD\u5C04\u6298\u308A\u91CD\u306D\u306B\u3088\u308B\u5909\u63DB"
---

整数の絵柄が印刷された長方形を格子線で折る。短い方を長い方へ重ね（同長ならどちらも可）、重なる全セルの絵柄が一致する場合だけ折れる。指定した目標盤面が残る折り順を求める。

## API

`matching_paper_fold_plan(p,q,max_axis=120)`（名前空間 `eez::daily::board`）

`PaperPlan{verdict,folds}`。`PaperFold{row,drop_low,crease}` の `crease` は元の行・列番号でその直前、`drop_low` は小さい添字側を折り畳む。`axis_limit` は未判定。最大辺上限 $0$～$1000$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchingPaperFoldPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=matching_paper_fold_plan({{1,2,2,1}},{{1,2}});
    assert(p.verdict==FoldVerdict::solved && p.folds.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

合法な列折りでは捨てる列と対応する残存列の全セルが等しい。従って任意の二行が同じかどうかは列折りで変わらない。行折りと列の比較も対称。各軸を独立に解き、残存区間から折り目の両側の短い側まで行（列）列が鏡映一致するか調べる。両軸で到達可能な区間の組から、目標と値が一致するものを選んで親をたどる。

## 計算量と契約

目標が $A\times B$ とすると時間 $O(H^3+W^3+HWAB)$、空間 $O(H^2+W^2)$。最短の折り回数は保証しない。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
