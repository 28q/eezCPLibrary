---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactPatchClassGrid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactPatchClassGrid.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactPatchClassGrid.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactPatchClassGrid.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactPatchClassGrid.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, Matrix> exact_patch_class_grid(const Bits &a, int ph,\
    \ int pw) {\n  auto [h, w] = detail::shape(a);\n  if (ph < 1 || pw < 1) {\n  \
    \  throw std::invalid_argument(\"window\");\n  }\n  if (ph > h || pw > w) {\n\
    \    return {0, {}};\n  }\n  Matrix id(h, std::vector<std::int32_t>(w));\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      id[r][c]\
    \ = static_cast<unsigned char>(a[r][c]);\n    }\n  }\n  auto combine = [&](bool\
    \ vertical, int gap) {\n    int H = id.size() - (vertical ? gap : 0), W = id[0].size()\
    \ - (vertical ? 0 : gap);\n    Matrix next(H, std::vector<std::int32_t>(W));\n\
    \    std::map<std::pair<int, int>, int> classes;\n    for (int r = 0; r < H; ++r)\
    \ {\n      for (int c = 0; c < W; ++c) {\n        auto p = std::pair{id[r][c],\
    \ id[r + (vertical ? gap : 0)][c + (vertical ? 0 : gap)]};\n        auto [it,\
    \ ins] = classes.try_emplace(p, static_cast<int>(classes.size()));\n        (void)ins;\n\
    \        next[r][c] = it->second;\n      }\n    }\n    id.swap(next);\n  };\n\
    \  for (bool vertical : {false, true}) {\n    int size = vertical ? ph : pw, step\
    \ = 1;\n    while (step <= size / 2) {\n      combine(vertical, step);\n     \
    \ step *= 2;\n    }\n    if (step < size) {\n      combine(vertical, size - step);\n\
    \    }\n  }\n  std::map<int, int> final;\n  for (auto &row : id) {\n    for (auto\
    \ &i : row) {\n      auto [it, ok] = final.try_emplace(i, static_cast<int>(final.size()));\n\
    \      (void)ok;\n      i = it->second;\n    }\n  }\n  return {int(final.size()),\
    \ std::move(id)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactPatchClassGrid.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactPatchClassGrid.hpp
layout: document
title: "\u540C\u3058\u5927\u304D\u3055\u306E\u5168\u3066\u306E\u7A93\u3092\u5B8C\u5168\
  \u4E00\u81F4\u3067\u5206\u985E\u3059\u308B"
---

文字盤上の固定サイズの長方形窓を全て切り出し、内容が等しい窓だけに同じ番号を付ける。異なるパターン数と窓の位置別番号を求める。

## API

`exact_patch_class_grid(board,ph,pw)`。窓は正の大きさ、置けなければ0と空盤。一つの指定パターンの検索ではなく、全ての窓を同時に分類する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactPatchClassGrid.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [k,id]=exact_patch_class_grid({"aba","aba"},2,1); assert(k==2 && id[0][0]==id[0][2]);
}
~~~
{% endraw %}

## 正当性

短いブロックでの完全一致番号の二つ組を新しい番号にして長さを倍増する。2の冪でない長さは両端の最大2冪長ブロックの和集合が窓全体を覆う。横で完成した番号を縦方向に同様に処理すれば、乱択ハッシュを使わず完全一致を決定できる。

## 計算量・制約

$S=HW$ として時間 $O(S\log(S+2)(1+\log(p_h p_w)))$、空間 $O(S)$。
