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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralPatchEnlargement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralPatchEnlargement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DihedralPatchEnlargement.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralPatchEnlargement.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralPatchEnlargement.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<Bits>\ndihedral_patch_enlargement(Bits\
    \ a, const std::vector<std::pair<Bits, Bits>> &rules, int steps,\n           \
    \                int cap = 4096) {\n  if (steps < 0 || cap < 1) {\n    throw std::invalid_argument(\"\
    patch steps\");\n  }\n  auto [h, w] = detail::bits(a);\n  if (!h || h != w) {\n\
    \    throw std::invalid_argument(\"seed\");\n  }\n  if (h > cap) {\n    throw\
    \ std::length_error(\"seed size\");\n  }\n  std::array<std::array<int, 512>, 2>\
    \ table;\n  for (auto &v : table) {\n    v.fill(-1);\n  }\n  for (std::size_t\
    \ j = 0; j < rules.size(); ++j) {\n    auto &[input, out] = rules[j];\n    auto\
    \ [n, m] = detail::bits(input);\n    if (n != m || (n != 2 && n != 3) || detail::bits(out)\
    \ != detail::Shape{n + 1, n + 1}) {\n      throw std::invalid_argument(\"patch\
    \ size\");\n    }\n    for (int f = 0; f < 2; ++f) {\n      for (int t = 0; t\
    \ < 4; ++t) {\n        int mask = 0;\n        for (int r = 0; r < n; ++r) {\n\
    \          for (int c = 0; c < n; ++c) {\n            int y = r, x = f ? n - 1\
    \ - c : c;\n            for (int k = 0; k < t; ++k) {\n              int old =\
    \ y;\n              y = x;\n              x = n - 1 - old;\n            }\n  \
    \          mask = 2 * mask + input[y][x] - '0';\n          }\n        }\n    \
    \    int &i = table[n - 2][mask];\n        if (i >= 0 && rules[i].second != out)\
    \ {\n          throw std::invalid_argument(\"inconsistent patch rules\");\n  \
    \      }\n        i = int(j);\n      }\n    }\n  }\n  while (steps--) {\n    int\
    \ n = h % 2 == 0 ? 2 : 3;\n    if (h % n) {\n      return {};\n    }\n    std::int64_t\
    \ side = std::int64_t(h / n) * (n + 1);\n    if (side > cap || side * side > INT32_MAX\
    \ - 1) {\n      throw std::length_error(\"enlarged size\");\n    }\n    Bits b(side,\
    \ std::string(side, '0'));\n    for (int r = 0; r < h; r += n) {\n      for (int\
    \ c = 0; c < h; c += n) {\n        int mask = 0;\n        for (int i = 0; i <\
    \ n; ++i) {\n          for (int k = 0; k < n; ++k) {\n            mask = 2 * mask\
    \ + a[r + i][c + k] - '0';\n          }\n        }\n        int id = table[n -\
    \ 2][mask];\n        if (id < 0) {\n          return {};\n        }\n        for\
    \ (int i = 0; i <= n; ++i) {\n          b[r / n * (n + 1) + i].replace(c / n *\
    \ (n + 1), n + 1, rules[id].second[i]);\n        }\n      }\n    }\n    a.swap(b);\n\
    \    h = side;\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DihedralPatchEnlargement.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DihedralPatchEnlargement.hpp
layout: document
title: "\u56DE\u8EE2\u30FB\u93E1\u6620\u3092\u540C\u4E00\u8996\u3059\u308B2\xD72\u30FB\
  3\xD73\u30BF\u30A4\u30EB\u7F6E\u63DB\u3067\u7D75\u3092\u62E1\u5927\u3059\u308B"
---

二値正方形を辺長が偶数なら2×2、そうでなければ3×3に分割する。各小片を回転・鏡映同値な書換表の対応する3×3・4×4絵柄に置き換え、指定回数後の盤を求める。出力タイルは回さずそのまま置く。

## API

`dihedral_patch_enlargement(seed,rules,steps,side_limit=4096)`。各規則は入力・出力の0/1盤の対。矛盾規則や寸法上限超過は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DihedralPatchEnlargement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits in{"00","01"}, tile{"110","100","000"}; auto p=dihedral_patch_enlargement(in,{{in,tile}},1); assert(p && *p==tile);
}
~~~
{% endraw %}

## 正当性

入力パターンを反転の有無と4回転で全8通りに展開し、各ビット符号へ同じ出力タイルを登録する。各段で区切ったタイルは交わらず、出力全体を過不足なく組み立てられる。

## 計算量・制約

規則数 $R$、各段の辺長 $S_t$ として時間 $O(R+\sum_t S_t^2)$、空間 $O(\max_t S_t^2+R)$。
