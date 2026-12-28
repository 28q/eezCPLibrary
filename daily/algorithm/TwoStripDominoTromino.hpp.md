---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStripDominoTromino.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStripDominoTromino.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoStripDominoTromino.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStripDominoTromino.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStripDominoTromino.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint32_t two_strip_domino_tromino(const\
    \ std::vector<int> &blocked, std::uint32_t mod) {\n  if (!mod) {\n    throw std::invalid_argument(\"\
    mod\");\n  }\n  for (int m : blocked) {\n    if (m < 0 || m > 3) {\n      throw\
    \ std::invalid_argument(\"column mask\");\n    }\n  }\n  std::array<std::uint32_t,\
    \ 4> d{1 % mod, 0, 0, 0};\n  for (std::size_t c = 0; c < blocked.size(); ++c)\
    \ {\n    std::array<std::uint32_t, 4> e{};\n    int next = c + 1 < blocked.size()\
    \ ? blocked[c + 1] : 3;\n    for (int mask = 0; mask < 4; ++mask) {\n      if\
    \ (mask & blocked[c]) {\n        continue;\n      }\n      auto dfs = [&](auto\
    \ &&self, int used, int out) -> void {\n        int cur = used & 3;\n        if\
    \ (cur == 3) {\n          e[out] = (std::uint64_t(e[out]) + d[mask]) % mod;\n\
    \          return;\n        }\n        int first = (cur & 1) ? 2 : 1;\n      \
    \  for (int piece : {3, 5, 10, 7, 11, 13, 14}) {\n          if ((piece & first)\
    \ && !(piece & used)) {\n            self(self, used | piece, out | (piece >>\
    \ 2));\n          }\n        }\n      };\n      dfs(dfs, mask | blocked[c] | (next\
    \ << 2), 0);\n    }\n    d = e;\n  }\n  return d[0];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoStripDominoTromino.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoStripDominoTromino.hpp
layout: document
title: "\u6B20\u3051\u306E\u3042\u308B\u4E8C\u884C\u5E2F\u3092\u30C9\u30DF\u30CE\u3068\
  L\u30C8\u30ED\u30DF\u30CE\u3067\u6577\u304D\u8A70\u3081\u308B\u6570\u3092\u6C42\u3081\
  \u308B"
---

二行の帯の各列について使用不能セルを指定する。全ての使用可能セルを、回転を許す二連ドミノとL字三連トロミノで敷き詰める方法を数える。

## API

`two_strip_domino_tromino(blocked,mod)`。blockedのbit0は上・bit1は下。空帯は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoStripDominoTromino.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_strip_domino_tromino({0,0,0},100)==5 && two_strip_domino_tromino({3,3},100)==1);
}
~~~
{% endraw %}

## 正当性

左列の最初の空きセルを取るピースを列挙する。任意の敷き詰めにはそのセルを取るピースが一枚だけあるので重複しない。次列に張り出した二ビットだけを境界状態として渡す。

## 計算量・制約

時間 $O(W)$、追加空間 $O(1)$。
