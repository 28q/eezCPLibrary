---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_07.cpp
    title: tests/sequence_grid_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorGridCompletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorGridCompletions.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorGridCompletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorGridCompletions.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ GridColorCount {\n    bool within_width;\n    std::uint32_t count;\n};\n// Fill\
    \ '.' with 0,1,2, keeping given digits. Orthogonal neighbours must differ.\ninline\
    \ GridColorCount three_color_grid_completions(const Bits &p, std::uint32_t mod,\
    \ int width_limit = 6) {\n    if (!mod || width_limit < 0 || width_limit > 8)\n\
    \        throw std::invalid_argument(\"invalid color count parameters\");\n  \
    \  auto [h, w] = detail::shape(p);\n    for (auto const &row : p)\n        for\
    \ (auto c : row)\n            if (c != '.' && (c < '0' || c > '2'))\n        \
    \        throw std::invalid_argument(\"invalid color clue\");\n    if (!h || !w)\n\
    \        return {true, 1 % mod};\n    bool tr = w > h;\n    if (tr)\n        std::swap(h,\
    \ w);\n    if (w > width_limit)\n        return {false, 0};\n    std::vector<std::string>\
    \ profiles{\"\"};\n    for (int j = 0; j < w; ++j) {\n        std::vector<std::string>\
    \ q;\n        for (auto const &s : profiles)\n            for (char c = '0'; c\
    \ <= '2'; ++c)\n                if (s.empty() || c != s.back())\n            \
    \        q.push_back(s + c);\n        profiles = std::move(q);\n    }\n    int\
    \ n = static_cast<int>(profiles.size());\n    std::vector<std::vector<int>> adj(n);\n\
    \    for (int a = 0; a < n; ++a)\n        for (int b = 0; b < n; ++b) {\n    \
    \        bool ok = true;\n            for (int i = 0; i < w; ++i)\n          \
    \      if (profiles[a][i] == profiles[b][i]) {\n                    ok = false;\n\
    \                    break;\n                }\n            if (ok)\n        \
    \        adj[a].push_back(b);\n        }\n    std::vector<std::uint32_t> ways(n),\
    \ next(n);\n    for (int i = 0; i < h; ++i) {\n        std::fill(next.begin(),\
    \ next.end(), 0);\n        for (int a = 0; a < n; ++a) {\n            bool ok\
    \ = true;\n            for (int j = 0; j < w; ++j) {\n                char c =\
    \ tr ? p[j][i] : p[i][j];\n                if (c != '.' && c != profiles[a][j])\
    \ {\n                    ok = false;\n                    break;\n           \
    \     }\n            }\n            if (!ok)\n                continue;\n    \
    \        if (!i) {\n                next[a] = 1 % mod;\n                continue;\n\
    \            }\n            std::uint64_t sum = 0;\n            for (int b : adj[a])\n\
    \                sum += ways[b];\n            next[a] = static_cast<std::uint32_t>(sum\
    \ % mod);\n        }\n        ways.swap(next);\n    }\n    std::uint64_t total\
    \ = 0;\n    for (auto x : ways)\n        total += x;\n    return {true, static_cast<std::uint32_t>(total\
    \ % mod)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeColorGridCompletions.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeColorGridCompletions.hpp
layout: document
title: "\u65E2\u77E5\u8272\u3092\u4FDD\u3064\u4E09\u8272\u683C\u5B50\u5F69\u8272\u3092\
  \u6570\u3048\u308B"
---

一部が 0,1,2 で塗られた格子の残りを三色で埋め、上下左右の隣同士が異色になる完成盤面の個数を、指定した正整数の法で求める。

## API

`three_color_grid_completions(p,mod,width_limit=6)`（名前空間 `eez::daily::board`）

`.` が未定セル。`GridColorCount{within_width,count}`。短辺上限は $0$～$8$。上限超過は未計算であり、解なしの意味ではない。空盤面に対する完成は一通り。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeColorGridCompletions.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=three_color_grid_completions({"..",".."},1000);
    assert(r.within_width && r.count==18);
}
~~~
{% endraw %}

## 判定の根拠

短辺の一列について隣り合う相異なる色列だけ列挙する。隣の二列は各位置の色が異なるときに限り接続できる。手掛かりに合う列状態だけで DP を進めれば各完成形はちょうど一度ずつ数えられる。

## 計算量と契約

短辺 $S$、長辺 $L$、列状態数 $P=3\cdot2^{S-1}$、接続対数 $E$。時間 $O(SP^2+L(SP+E))$、空間 $O(SP+E)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
