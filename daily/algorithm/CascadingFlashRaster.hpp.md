---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CascadingFlashRaster.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadingFlashRaster.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CascadingFlashRaster.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CascadingFlashRaster.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadingFlashRaster.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FlashHistory {\n  Matrix energy;\n  std::uint64_t total;\n  std::optional<int>\
    \ first_sync;\n};\ninline FlashHistory cascading_flash_raster(Matrix a, int rounds)\
    \ {\n  auto [h, w] = detail::shape(a);\n  if (rounds < 0) {\n    throw std::invalid_argument(\"\
    rounds\");\n  }\n  for (auto &r : a) {\n    for (auto v : r) {\n      if (v <\
    \ 0 || v > 9) {\n        throw std::invalid_argument(\"energy\");\n      }\n \
    \   }\n  }\n  FlashHistory result{std::move(a), 0, {}};\n  auto &b = result.energy;\n\
    \  if (!h || !w) {\n    return result;\n  }\n  std::vector<int> q;\n  q.reserve(h\
    \ * w);\n  for (int step = 0; step < rounds; ++step) {\n    q.clear();\n    for\
    \ (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        if (++b[r][c]\
    \ == 10) {\n          q.push_back(r * w + c);\n        }\n      }\n    }\n   \
    \ for (std::size_t i = 0; i < q.size(); ++i) {\n      int r = q[i] / w, c = q[i]\
    \ % w;\n      for (int y = std::max(0, r - 1); y <= std::min(h - 1, r + 1); ++y)\
    \ {\n        for (int x = std::max(0, c - 1); x <= std::min(w - 1, c + 1); ++x)\
    \ {\n          if ((y != r || x != c) && ++b[y][x] == 10) {\n            q.push_back(y\
    \ * w + x);\n          }\n        }\n      }\n    }\n    for (int pos : q) {\n\
    \      b[pos / w][pos % w] = 0;\n    }\n    result.total += q.size();\n    if\
    \ (!result.first_sync && int(q.size()) == h * w) {\n      result.first_sync =\
    \ step + 1;\n    }\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CascadingFlashRaster.hpp
  requiredBy:
  - tests/sequence_grid2_35.cpp
  - tests/sequence_grid2_35_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CascadingFlashRaster.hpp
layout: document
title: "\u516B\u8FD1\u508D\u3078\u306E\u9023\u9396\u52A0\u7B97\u30FB\u95BE\u5024\u30EA\
  \u30BB\u30C3\u30C8\u306E\u53CD\u5FA9\u56DE\u6570\u3068\u5168\u70B9\u540C\u671F\u6642\
  \u523B"
---

各セルに0〜9の値を与える。各反復で全セルを1増やし、9を超えたセルはその反復で一度だけ八近傍を1増やす。その反復で閾値を超えたセルを最後に0にする。 指定回数後の盤面・総リセット数・全セルが同時リセットする最初の反復番号（存在しなければ nullopt）。

## API

`cascading_flash_raster(energy,rounds)`。入力は0〜9。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CascadingFlashRaster.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto q=cascading_flash_raster({{9,9},{9,9}},1); assert(q.total==4 && q.first_sync==1 && q.energy[0][0]==0);
}
~~~
{% endraw %}

## 正当性

値が初めて10に達した瞬間だけキューへ入れる。各ラウンド中の値は非減少なので全ての発光セルが一度ずつ伝播し、処理順には依存しない。最後に10以上を0へ戻す。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
