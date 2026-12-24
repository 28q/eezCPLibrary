---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwinHarvestDescent.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinHarvestDescent.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinHarvestDescent.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwinHarvestDescent.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ TwinHarvest {\n    std::int64_t sum;\n    std::vector<std::pair<int, int>> col_pairs;\n\
    };\ninline TwinHarvest twin_harvest_descent(const Matrix &g, int start1, int start2,\n\
    \                                        std::size_t max_states = 5000000) {\n\
    \    auto [h, w] = detail::shape(g);\n    if (!h || start1 < 0 || start2 < 0 ||\
    \ start1 >= w || start2 >= w)\n        throw std::invalid_argument(\"invalid starting\
    \ column\");\n    if (std::size_t(h) * w > max_states / static_cast<std::size_t>(w)\
    \ ||\n        1LL * w * w > std::numeric_limits<int>::max() - 1)\n        throw\
    \ std::length_error(\"harvest state budget\");\n    int n = w * w;\n    std::vector<signed\
    \ char> path(std::size_t(h) * n, -1);\n    std::vector<std::int64_t> dp(n), next(n);\n\
    \    auto gain = [&](int i, int a, int b) -> std::int64_t {\n        return std::int64_t(g[i][a])\
    \ + (a == b ? 0 : g[i][b]);\n    };\n    for (int a = 0; a < w; ++a)\n       \
    \ for (int b = 0; b < w; ++b)\n            dp[a * w + b] = gain(h - 1, a, b);\n\
    \    for (int i = h - 1; i--;) {\n        for (int a = 0; a < w; ++a)\n      \
    \      for (int b = 0; b < w; ++b) {\n                int u = a * w + b;\n   \
    \             std::int64_t best = std::numeric_limits<std::int64_t>::min();\n\
    \                for (int x = std::max(0, a - 1); x <= std::min(w - 1, a + 1);\
    \ ++x)\n                    for (int y = std::max(0, b - 1); y <= std::min(w -\
    \ 1, b + 1); ++y)\n                        if (dp[x * w + y] > best) {\n     \
    \                       best = dp[x * w + y];\n                            path[std::size_t(i)\
    \ * n + u] = 3 * (x - a + 1) + (y - b + 1);\n                        }\n     \
    \           next[u] = best + gain(i, a, b);\n            }\n        dp.swap(next);\n\
    \    }\n    int a = start1, b = start2;\n    TwinHarvest out{dp[a * w + b], {}};\n\
    \    for (int i = 0; i < h; ++i) {\n        out.col_pairs.emplace_back(a, b);\n\
    \        if (i + 1 < h) {\n            int d = path[std::size_t(i) * n + a * w\
    \ + b];\n            a += d / 3 - 1;\n            b += d % 3 - 1;\n        }\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwinHarvestDescent.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwinHarvestDescent.hpp
layout: document
title: "\u4E8C\u4EBA\u304C\u540C\u6642\u306B\u4E0B\u964D\u3059\u308B\u53CE\u7A6B\u8DEF\
  \u306E\u6700\u5927\u5F97\u70B9"
---

二人が指定列から始まり、各行でそれぞれの列を高々1変えて次の行へ降りる。訪れたマスの値を一度ずつ足すとき、最大得点と二人の経路を求める。

## API

`twin_harvest_descent(P,start1,start2,max_states=5000000)`（名前空間 `eez::daily::board`）

盤の値は `int32_t` で負でも可。二人が同じセルなら二重計上しない。`col_pairs` は全行の列対。状態予算超過は `length_error`、解なしを意味しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwinHarvestDescent.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=twin_harvest_descent({{1,2},{3,4}},0,1); assert(p.sum==10 && p.col_pairs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

行と二人の列を固定すれば直後の列対は高々9通り。二人が別々に最適化すると重複収穫を表せないので、同じ状態内で当該行の得点を一度だけ加える。後ろ向きDPの最大遷移を復元する。

## 計算量と契約

時間・領域 $O(HW^2)$。評価値自体は二行分だが、復元のため各状態に一バイトを残す。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
