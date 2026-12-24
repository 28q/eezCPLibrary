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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GravityFourHistory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GravityFourHistory.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GravityFourHistory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GravityFourHistory.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nenum class FourVerdict { possible, impossible,\
    \ state_limit };\nstruct FourHistory {\n    FourVerdict verdict;\n    std::vector<int>\
    \ columns;\n};\ninline FourHistory gravity_four_history(const Bits &g, std::size_t\
    \ cap = 2000000) {\n    auto [h, w] = detail::shape(g);\n    if (h > 6 || w >\
    \ 7)\n        throw std::invalid_argument(\"standard board up to 6 by 7\");\n\
    \    std::vector<std::string> cols(w);\n    int total = 0;\n    for (int j = 0;\
    \ j < w; ++j) {\n        bool gap = false;\n        for (int i = h; i--;) {\n\
    \            char c = g[i][j];\n            if (c != '.' && c != 'o' && c != 'x')\n\
    \                throw std::invalid_argument(\"bad piece\");\n            if (c\
    \ == '.')\n                gap = true;\n            else {\n                if\
    \ (gap)\n                    return {FourVerdict::impossible, {}};\n         \
    \       cols[j] += c;\n                ++total;\n            }\n        }\n  \
    \  }\n    std::vector<int> mult(w), heights(w);\n    int size = 1;\n    for (int\
    \ j = 0; j < w; ++j) {\n        mult[j] = size;\n        size *= static_cast<int>(cols[j].size()\
    \ + 1);\n    }\n    if (static_cast<std::size_t>(size) > cap)\n        return\
    \ {FourVerdict::state_limit, {}};\n    std::vector<signed char> par(size, -1);\n\
    \    par[0] = -2;\n    for (int s = 0; s < size; ++s) {\n        if (par[s] ==\
    \ -1)\n            continue;\n        int depth = 0;\n        for (int j = 0;\
    \ j < w; ++j) {\n            heights[j] = s / mult[j] % (cols[j].size() + 1);\n\
    \            depth += heights[j];\n        }\n        if (s == size - 1)\n   \
    \         break;\n        char need = depth % 2 ? 'x' : 'o';\n        for (int\
    \ j = 0; j < w; ++j) {\n            int a = heights[j];\n            if (a ==\
    \ int(cols[j].size()) || cols[j][a] != need)\n                continue;\n    \
    \        bool win = false;\n            for (auto [du, dv] : std::array<Cell,\
    \ 4>{{{1, 0}, {0, 1}, {1, 1}, {1, -1}}}) {\n                int count = 1;\n \
    \               for (int sign : {-1, 1})\n                    for (int u = a +\
    \ sign * du, v = j + sign * dv;\n                         v >= 0 && v < w && u\
    \ >= 0 && u < heights[v] && cols[v][u] == need;\n                         u +=\
    \ sign * du, v += sign * dv)\n                        ++count;\n             \
    \   win |= count >= 4;\n            }\n            if (!win || depth + 1 == total)\n\
    \                par[s + mult[j]] = static_cast<signed char>(j);\n        }\n\
    \    }\n    if (par[size - 1] == -1)\n        return {FourVerdict::impossible,\
    \ {}};\n    FourHistory out{FourVerdict::possible, {}};\n    for (int s = size\
    \ - 1; s;) {\n        int j = par[s];\n        out.columns.push_back(j);\n   \
    \     s -= mult[j];\n    }\n    std::reverse(out.columns.begin(), out.columns.end());\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GravityFourHistory.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GravityFourHistory.hpp
layout: document
title: "\u91CD\u529B\u3064\u304D\u56DB\u76EE\u4E26\u3079\u306E\u5408\u6CD5\u306A\u6295\
  \u5165\u5C65\u6B74"
---

空の盤で先手・後手が交互に列を選び、石を底へ落とす。縦横斜めの四連で即終了する規則の下、目標盤を作れるかを判定する。

## API

`gravity_four_history(P,cap=2000000)`（名前空間 `eez::daily::board`）

6行7列以下、`o` が先手、`x` が後手、`.` は空。列の途中に空きがあれば不可能。`columns` が底詰めの投入順。状態上限は不可能と別に返す。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GravityFourHistory.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=gravity_four_history({"oxox","oxox"}); assert(r.verdict==FourVerdict::possible && r.columns.size()==8);
}
~~~
{% endraw %}

## 判定の根拠

各列で下から何個まで投入したかを混合進数の状態にする。次の石の色と手番が合う遷移だけを使い、最終盤以外での四連を禁止する。各合法ゲームはこのDAGの経路に対応する。

## 計算量と契約

各列の石数を $h_j$、状態数を $S=\prod_j(h_j+1)$ として時間 $O(SW(H+W))$、領域 $O(S+HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
