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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBallChutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBallChutes.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBallChutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBallChutes.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\ninline\
    \ std::optional<Bits> falling_ball_chutes(const std::vector<int> &counts) {\n\
    \    if (counts.empty())\n        throw std::invalid_argument(\"empty landing\
    \ row\");\n    if (counts.size() > std::numeric_limits<int>::max() - 1)\n    \
    \    throw std::length_error(\"width\");\n    int w = counts.size();\n    std::int64_t\
    \ sum = 0;\n    for (int x : counts) {\n        if (x < 0)\n            throw\
    \ std::invalid_argument(\"negative landing count\");\n        sum += x;\n    }\n\
    \    if (sum != w || counts.front() == 0 || counts.back() == 0)\n        return\
    \ std::nullopt;\n    std::vector<int> dest;\n    int depth = 0;\n    for (int\
    \ j = 0; j < w; ++j)\n        for (int k = 0; k < counts[j]; ++k) {\n        \
    \    depth = std::max(depth, std::abs(j - static_cast<int>(dest.size())));\n \
    \           dest.push_back(j);\n        }\n    if (std::int64_t(depth + 1) * w\
    \ > std::numeric_limits<int>::max() - 1)\n        throw std::length_error(\"chute\
    \ board\");\n    Bits rows(depth + 1, std::string(w, '.'));\n    for (int j =\
    \ 0; j < w; ++j) {\n        int d = dest[j] > j ? 1 : -1;\n        for (int t\
    \ = 0; t < std::abs(dest[j] - j); ++t)\n            rows[t][j + t * d] = d ==\
    \ 1 ? '\\\\' : '/';\n    }\n    return rows;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FallingBallChutes.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingBallChutes.hpp
layout: document
title: "\u5217\u3054\u3068\u306E\u5230\u9054\u500B\u6570\u6307\u5B9A\u3092\u6E80\u305F\
  \u3059\u6709\u5411\u683C\u5B50\u9077\u79FB\u884C\u5217\u306E\u6700\u5C0F\u9AD8\u3055"
---

各列の上端から一個ずつ落ちる玉を `/` と逆スラッシュで一行一列ずつ横へ送る。指定された着地数を実現する最少行数の板を求める。

## API

`falling_ball_chutes(counts)`（名前空間 `eez::daily::board`）

列の両端には斜板を置かず、最終行はすべて空き。`.` は直進。必要なら玉を同じ列へ合流させてよい。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBallChutes.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto g=falling_ball_chutes({1,0,2}); assert(g && g->size()==2 && (*g)[0][1]==char(92));
}
~~~
{% endraw %}

## 判定の根拠

到着先を左から並べ、出発順に対応させる。交差する二対応を入れ替えても最大横移動量は増えないので、最大変位が必要高さの下界。各玉を初行から目的列の方へ最短で送れば、経路は交差せず同じ行・セルで逆向きの板を要求しない。

## 計算量と契約

幅 $W$、出力行数 $H$ として時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
