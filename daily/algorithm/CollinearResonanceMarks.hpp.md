---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CollinearResonanceMarks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CollinearResonanceMarks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CollinearResonanceMarks.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CollinearResonanceMarks.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CollinearResonanceMarks.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ResonanceMarks {\n  Bits cells;\n  int count;\n};\ninline ResonanceMarks\
    \ collinear_resonance_marks(const std::vector<std::string> &a,\n             \
    \                                   char empty = '.') {\n  auto [h, w] = detail::shape(a);\n\
    \  std::map<char, std::vector<Cell>> group;\n  for (int r = 0; r < h; ++r) {\n\
    \    for (int c = 0; c < w; ++c) {\n      if (a[r][c] != empty) {\n        group[a[r][c]].push_back({r,\
    \ c});\n      }\n    }\n  }\n  ResonanceMarks z{Bits(h, std::string(w, '0')),\
    \ 0};\n  for (auto &[ch, v] : group) {\n    (void)ch;\n    for (auto p : v) {\n\
    \      for (auto q : v) {\n        if (p != q) {\n          std::int64_t r = 2LL\
    \ * p.r - q.r, c = 2LL * p.c - q.c;\n          if (r >= 0 && c >= 0 && r < h &&\
    \ c < w && z.cells[r][c] == '0') {\n            z.cells[r][c] = '1';\n       \
    \     ++z.count;\n          }\n        }\n      }\n    }\n  }\n  return z;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CollinearResonanceMarks.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CollinearResonanceMarks.hpp
layout: document
title: "\u540C\u3058\u8A18\u53F7\u306E\u4E8C\u70B9\u3092\u4E00\u9593\u9694\u3060\u3051\
  \u5916\u633F\u3057\u305F\u5171\u9CF4\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

同じ記号を持つセルの組P,Qごとに、PとQを結ぶ間隔をそのまま外側へ延長して2P−Q、2Q−Pを印とする。盤内で少なくとも一つの組の印となるセル集合を求める。

## API

`collinear_resonance_marks(board,empty='.')`。記号はバイト文字。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CollinearResonanceMarks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=collinear_resonance_marks({"AA.."}); assert(v.count==1 && v.cells[0]=="0010");
}
~~~
{% endraw %}

## 正当性

共鳴点は定義により同種の二点を順に選んだ2P−Qに限られる。同じ記号ごとの列挙で全候補を作り、座標を盤で一度だけ数える。

## 計算量・制約

記号別個数を $N_c$ として時間 $O(HW+\sum_c N_c^2)$、空間 $O(HW)$。
