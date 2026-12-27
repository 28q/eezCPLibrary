---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AllLampSubsetIllumination.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllLampSubsetIllumination.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AllLampSubsetIllumination.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AllLampSubsetIllumination.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllLampSubsetIllumination.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t all_lamp_subset_illumination(const Bits &a, std::uint32_t\
    \ mod) {\n  auto [h, w] = detail::bits(a);\n  if (!mod) {\n    throw std::invalid_argument(\"\
    modulus\");\n  }\n  std::vector<int> vis(h * w);\n  int K = 0;\n  for (int r =\
    \ 0; r < h; ++r) {\n    for (int c = 0; c < w;) {\n      if (a[r][c] == '1') {\n\
    \        ++c;\n        continue;\n      }\n      int start = c;\n      while (c\
    \ < w && a[r][c] == '0') {\n        ++c;\n      }\n      K += c - start;\n   \
    \   for (int j = start; j < c; ++j) {\n        vis[r * w + j] = c - start;\n \
    \     }\n    }\n  }\n  for (int c = 0; c < w; ++c) {\n    for (int r = 0; r <\
    \ h;) {\n      if (a[r][c] == '1') {\n        ++r;\n        continue;\n      }\n\
    \      int start = r;\n      while (r < h && a[r][c] == '0') {\n        ++r;\n\
    \      }\n      for (int j = start; j < r; ++j) {\n        vis[j * w + c] += r\
    \ - start - 1;\n      }\n    }\n  }\n  using U = std::uint64_t;\n  std::vector<std::uint32_t>\
    \ pow(K + 1, 1 % mod);\n  for (int i = 1; i <= K; ++i) {\n    pow[i] = U(2) *\
    \ pow[i - 1] % mod;\n  }\n  U ans = 0;\n  for (int v : vis) {\n    if (v) {\n\
    \      ans = (ans + pow[K] + U(mod) - pow[K - v]) % mod;\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AllLampSubsetIllumination.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AllLampSubsetIllumination.hpp
layout: document
title: "\u30E9\u30F3\u30D7\u914D\u7F6E\u306E\u5168\u3066\u306E\u90E8\u5206\u96C6\u5408\
  \u306B\u3064\u3044\u3066\u7167\u3089\u3055\u308C\u308B\u5E8A\u6570\u3092\u5408\u8A08\
  \u3059\u308B"
---

壁に遮られるまで上下左右を照らすランプを、任意の床の部分集合に置く。全ての配置について照らされる床数の合計を指定法で求める。

## API

`all_lamp_subset_illumination(wall, mod)`。0は床、1は壁、法は正。空の配置も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllLampSubsetIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(all_lamp_subset_illumination({"00"},97)==6);
}
~~~
{% endraw %}

## 正当性

床 x を照らせる候補は、横の連続床と縦の連続床の和から x の重複を除いた V 個。全 K 床からの全配置のうち x を照らさないのはその V 個を一つも使わない配置だけなので、寄与は $2^K-2^{K-V}$。

## 計算量・制約

時間・空間 $O(HW)$。
