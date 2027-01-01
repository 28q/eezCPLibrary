---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixCommandSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixCommandSurvival.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SuffixCommandSurvival.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixCommandSurvival.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixCommandSurvival.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<int> suffix_command_survival(int h, int w, Cell start,\
    \ const std::string &word) {\n  if (h <= 0 || w <= 0 || start.r < 0 || start.c\
    \ < 0 || start.r >= h || start.c >= w) {\n    throw std::invalid_argument(\"start\"\
    );\n  }\n  if (word.size() > std::size_t(INT32_MAX / 2 - 2)) {\n    throw std::length_error(\"\
    commands\");\n  }\n  int l = word.size();\n  std::vector<Cell> p(l + 1);\n  for\
    \ (int i = 0; i < l; ++i) {\n    auto q = p[i];\n    switch (word[i]) {\n    case\
    \ 'U':\n      --q.r;\n      break;\n    case 'D':\n      ++q.r;\n      break;\n\
    \    case 'L':\n      --q.c;\n      break;\n    case 'R':\n      ++q.c;\n    \
    \  break;\n    default:\n      throw std::invalid_argument(\"command\");\n   \
    \ }\n    p[i + 1] = q;\n  }\n  std::vector<int> rr(2 * l + 1, l + 1), cc = rr,\
    \ ans(l);\n  auto get = [&](const auto &v, std::int64_t k) { return k < -l ||\
    \ k > l ? l + 1 : v[int(k) + l]; };\n  for (int i = l - 1; i >= 0; --i) {\n  \
    \  rr[p[i + 1].r + l] = cc[p[i + 1].c + l] = i + 1;\n    auto [r, c] = p[i];\n\
    \    ans[i] =\n        std::min({get(rr, std::int64_t(r) - start.r - 1), get(rr,\
    \ std::int64_t(r) + h - start.r),\n                  get(cc, std::int64_t(c) -\
    \ start.c - 1), get(cc, std::int64_t(c) + w - start.c)}) -\n        i - 1;\n \
    \ }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SuffixCommandSurvival.hpp
  requiredBy:
  - tests/sequence_grid2_33_samples.cpp
  - tests/sequence_grid2_33.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SuffixCommandSurvival.hpp
layout: document
title: "\u5168\u3066\u306E\u547D\u4EE4\u63A5\u5C3E\u8F9E\u306B\u5BFE\u3057\u3066\u76E4\
  \u5916\u306B\u51FA\u308B\u76F4\u524D\u306E\u5B9F\u884C\u53EF\u80FD\u9577\u3092\u6C42\
  \u3081\u308B"
---

長方形の同じ始点に毎回戻り、上下左右の命令列の各接尾辞を先頭から実行する。初めて盤外へ出る前に完了する命令数を各接尾辞について求める。

## API

`suffix_command_survival(h,w,start,word)`。命令は U,D,L,R。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SuffixCommandSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=suffix_command_survival(1,3,{0,1},"RRL"); assert((v==std::vector<int>{1,2,1}));
}
~~~
{% endraw %}

## 正当性

変位の累積値を用いると、開始時の変位から見た盤外の最初の位置は、上下左右の境界を1だけ越えた4本の直線のどれかにある。開始時刻を後ろへずらしながら各行変位・列変位が次に現れる時刻を記録する。

## 計算量・制約

命令数を $L$ として時間・空間ともに $O(L)$。
