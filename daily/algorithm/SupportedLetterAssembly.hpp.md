---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SupportedLetterAssembly.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SupportedLetterAssembly.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SupportedLetterAssembly.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SupportedLetterAssembly.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SupportedLetterAssembly.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::string> supported_letter_assembly(const Bits &a)\
    \ {\n  auto [h, w] = detail::shape(a);\n  bool seen[26] = {}, dep[26][26] = {};\n\
    \  int deg[26] = {}, n = 0;\n  for (const auto &row : a) {\n    for (char c :\
    \ row) {\n      if (c < 'A' || c > 'Z') {\n        throw std::invalid_argument(\"\
    uppercase wall\");\n      }\n      if (!seen[c - 'A']) {\n        seen[c - 'A']\
    \ = true;\n        ++n;\n      }\n    }\n  }\n  for (int r = 1; r < h; ++r) {\n\
    \    for (int c = 0; c < w; ++c) {\n      int u = a[r][c] - 'A', v = a[r - 1][c]\
    \ - 'A';\n      if (u != v && !dep[u][v]) {\n        dep[u][v] = true;\n     \
    \   ++deg[v];\n      }\n    }\n  }\n  std::string out;\n  for (int i = 0; i <\
    \ n; ++i) {\n    int u = 0;\n    while (u < 26 && (!seen[u] || deg[u])) {\n  \
    \    ++u;\n    }\n    if (u == 26) {\n      return {};\n    }\n    seen[u] = false;\n\
    \    out += char('A' + u);\n    for (int v = 0; v < 26; ++v) {\n      if (dep[u][v])\
    \ {\n        --deg[v];\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SupportedLetterAssembly.hpp
  requiredBy:
  - tests/sequence_grid2_28_samples.cpp
  - tests/sequence_grid2_28.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SupportedLetterAssembly.hpp
layout: document
title: "\u76F4\u4E0B\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306E\u534A\u9806\u5E8F\u5236\
  \u7D04\u4ED8\u304D\u30E9\u30D9\u30EB\u914D\u7F6E\u9806"
---

大文字で表された長方形の壁に対し、同じ文字の部分を同時に置き、各マスの直下を床か既設ブロックで支える組立順を求める。

## API

`supported_letter_assembly(wall)`。同じ文字は一体として動く。入力が同色連結かは要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SupportedLetterAssembly.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(supported_letter_assembly({"AA","BA"})=="BA"); assert(!supported_letter_assembly({"AB","BA"}));
}
~~~
{% endraw %}

## 正当性

異色の上下隣接に対し、下の文字から上の文字への先行制約が必要で十分。同色内部の接触は同時配置されるので制約でない。入次数0の最小文字から選ぶトポロジカルソートで解を構成する。

## 計算量・制約

固定英大文字で時間 $O(HW)$、追加空間 $O(1)$。
