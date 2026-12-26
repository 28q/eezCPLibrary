---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MitmGridXorPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MitmGridXorPaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MitmGridXorPaths.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MitmGridXorPaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MitmGridXorPaths.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\ninline std::uint64_t mitm_grid_xor_paths(const\
    \ Matrix &a, std::uint32_t target) {\n  auto [h, w] = detail::shape(a);\n  if\
    \ (h < 1 || w < 1 || h > 20 || w > 20) {\n    throw std::invalid_argument(\"size\
    \ 1..20\");\n  }\n  int mid = (h + w - 2) / 2;\n  std::vector<std::unordered_map<std::uint32_t,\
    \ std::uint64_t>> occ(h);\n  auto front = [&](auto &&self, int r, int c, std::uint32_t\
    \ val) -> void {\n    val ^= static_cast<std::uint32_t>(a[r][c]);\n    if (r +\
    \ c == mid) {\n      ++occ[r][val];\n      return;\n    }\n    if (r + 1 < h)\
    \ {\n      self(self, r + 1, c, val);\n    }\n    if (c + 1 < w) {\n      self(self,\
    \ r, c + 1, val);\n    }\n  };\n  front(front, 0, 0, 0);\n  std::uint64_t ans\
    \ = 0;\n  auto back = [&](auto &&self, int r, int c, std::uint32_t val) -> void\
    \ {\n    if (r + c == mid) {\n      auto it = occ[r].find(val ^ target);\n   \
    \   if (it != occ[r].end()) {\n        ans += it->second;\n      }\n      return;\n\
    \    }\n    val ^= static_cast<std::uint32_t>(a[r][c]);\n    if (r) {\n      self(self,\
    \ r - 1, c, val);\n    }\n    if (c) {\n      self(self, r, c - 1, val);\n   \
    \ }\n  };\n  back(back, h - 1, w - 1, 0);\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MitmGridXorPaths.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MitmGridXorPaths.hpp
layout: document
title: "\u7D4C\u8DEF\u5168\u4F53\u306EXOR\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\
  \u53F3\u4E0B\u6B69\u884C\u3092\u534A\u5206\u305A\u3064\u6570\u3048\u308B"
---

20×20以下の整数盤で左上から右下へ右または下に移動する。通った全セルの32bit XORが指定値に等しい経路の総数を求める。

## API

`mitm_grid_xor_paths(a,target)`。セル値のビット表現を uint32 として扱う。開始と終了を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MitmGridXorPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(mitm_grid_xor_paths({{1,2},{3,4}},7)==1);
}
~~~
{% endraw %}

## 正当性

総歩数の中点の反対角線で経路を分ける。前半は中点を含むXORで分類し、後半の照会では中点を含めない。中点が同じで前半XOR＝target XOR 後半XORとなる前半の個数を加えれば各完全経路が一意に数えられる。

## 計算量・制約

$L=H+W-2$ としてハッシュの期待時間 $O(2^{\lceil L/2\rceil})$、領域 $O(2^{\lfloor L/2\rfloor}+L)$。
