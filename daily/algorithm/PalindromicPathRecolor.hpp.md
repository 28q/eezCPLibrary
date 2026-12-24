---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicPathRecolor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicPathRecolor.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicPathRecolor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicPathRecolor.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ PathRecolorPlan {\n    std::uint64_t cost;\n    std::vector<Cell> flips;\n};\n\
    // Every top-left to bottom-right monotone (right/down) path must spell a palindrome.\n\
    inline PathRecolorPlan palindromic_path_recolor(const Bits &p,\n             \
    \                                   const std::vector<std::vector<std::uint32_t>>\
    \ &price = {}) {\n    auto [h, w] = detail::bits(p);\n    if (!price.empty() &&\
    \ detail::shape(price) != detail::Shape{h, w})\n        throw std::invalid_argument(\"\
    cell price shape\");\n    if (!h || !w)\n        return {0, {}};\n    int depth\
    \ = (h - 1) + (w - 1), half = (depth + 1) / 2;\n    std::vector<std::uint64_t>\
    \ to0(half), to1(half);\n    for (int i = 0; i < h; ++i)\n        for (int j =\
    \ 0; j < w; ++j) {\n            int d = std::min(i + j, depth - i - j);\n    \
    \        if (2LL * d == depth)\n                continue;\n            auto v\
    \ = price.empty() ? 1U : price[i][j];\n            (p[i][j] == '1' ? to0 : to1)[d]\
    \ += v;\n        }\n    PathRecolorPlan out{0, {}};\n    for (int i = 0; i < half;\
    \ ++i)\n        out.cost += std::min(to0[i], to1[i]);\n    for (int i = 0; i <\
    \ h; ++i)\n        for (int j = 0; j < w; ++j) {\n            int d = std::min(i\
    \ + j, depth - i - j);\n            if (2LL * d != depth && (p[i][j] == '1') !=\
    \ (to1[d] < to0[d]))\n                out.flips.push_back({i, j});\n        }\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PalindromicPathRecolor.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PalindromicPathRecolor.hpp
layout: document
title: "\u3059\u3079\u3066\u306E\u5358\u8ABF\u7D4C\u8DEF\u304C\u56DE\u6587\u306B\u306A\
  \u308B\u3088\u3046\u306B\u5857\u308B"
---

二値盤面とセル別反転費用に対し、左上から右下への右・下だけの**すべての経路**が回文を読むようにする最小費用を求める。

## API

`palindromic_path_recolor(p,price={})`（名前空間 `eez::daily::board`）

`PathRecolorPlan{cost,flips}` に最適費用と変更セル。同一セルを二度反転しない。費用省略時は単位費用。経路長が奇数のとき中央のセルは任意。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicPathRecolor.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=palindromic_path_recolor({"01","11"});
    assert(p.cost==1);
}
~~~
{% endraw %}

## 判定の根拠

深さ $d=i+j$ と反対側の深さ $L-d$ を対応させる。$d<L-d$ のとき、深さ $d$ 上で斜めに隣り合う二セルは共通の次のセルを持ち、そこから深さ $L-d$ まで進める。この二通りの経路がともに回文なら二セルの色は同じ。反対側も逆向きに同様で、深さの対全体が一色であれば十分でもある。対ごとに安い方の色を選ぶ。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
