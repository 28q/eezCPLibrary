---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedCutWithDiscount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedCutWithDiscount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BalancedCutWithDiscount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedCutWithDiscount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedCutWithDiscount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DiscountCut {\n  bool horizontal;\n  int boundary;\n  std::optional<Cell>\
    \ discount;\n};\ninline std::optional<DiscountCut> balanced_cut_with_discount(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  std::int64_t total = 0;\n\
    \  for (auto const &row : a) {\n    for (int x : row) {\n      if (x <= 0) {\n\
    \        throw std::invalid_argument(\"positive entries\");\n      }\n      total\
    \ += x;\n    }\n  }\n  for (int transpose = 0; transpose < 2; ++transpose) {\n\
    \    int H = transpose ? w : h, W = transpose ? h : w;\n    if (H < 2 || !W) {\n\
    \      continue;\n    }\n    auto pos = [&](int r, int c) { return transpose ?\
    \ Cell{c, r} : Cell{r, c}; };\n    auto val = [&](int r, int c) {\n      auto\
    \ p = pos(r, c);\n      return a[p.r][p.c];\n    };\n    std::map<std::int64_t,\
    \ std::pair<Cell, Cell>> bounds;\n    for (int r = 0; r < H; ++r) {\n      for\
    \ (int c = 0; c < W; ++c) {\n        auto p = Cell{r, c};\n        auto [it, added]\
    \ = bounds.try_emplace(val(r, c), p, p);\n        (void)added;\n        it->second.second\
    \ = p;\n      }\n    }\n    std::int64_t front = 0;\n    for (int cut = 1; cut\
    \ < H; ++cut) {\n      for (int c = 0; c < W; ++c) {\n        front += val(cut\
    \ - 1, c);\n      }\n      auto rest = total - front;\n      if (rest == front)\
    \ {\n        return DiscountCut{!transpose, cut, std::nullopt};\n      }\n   \
    \   bool upper = front > rest;\n      int low = upper ? 0 : cut, high = upper\
    \ ? cut : H;\n      auto diff = std::abs(front - rest);\n      if (std::int64_t(high\
    \ - low) * W <= 1) {\n        continue;\n      }\n      auto it = bounds.find(diff);\n\
    \      if (it == bounds.end()) {\n        continue;\n      }\n      if (high -\
    \ low == 1 || W == 1) {\n        for (auto q : {Cell{low, 0}, Cell{high - 1, W\
    \ - 1}}) {\n          if (val(q.r, q.c) == diff) {\n            return DiscountCut{!transpose,\
    \ cut, pos(q.r, q.c)};\n          }\n        }\n      } else {\n        auto q\
    \ = upper ? it->second.first : it->second.second;\n        if (q.r >= low && q.r\
    \ < high) {\n          return DiscountCut{!transpose, cut, pos(q.r, q.c)};\n \
    \       }\n      }\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedCutWithDiscount.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedCutWithDiscount.hpp
layout: document
title: "\u4E00\u7DDA\u3067\u5207\u3063\u305F2\u9818\u57DF\u3092\u9023\u7D50\u306E\u307E\
  \u307E\u9AD8\u30051\u30BB\u30EB\u3060\u3051\u5272\u308A\u5F15\u304D\u7B49\u548C\u306B\
  \u3059\u308B"
---

正整数盤を横または縦の直線1本で非空の二区画に分ける。合計が異なるとき、一方のセル1個を除外して残りを空にせず辺連結に保ちつつ等和にできるか判定する。

## API

`balanced_cut_with_discount(a)`。返却の horizontal は水平切断、boundary は後半最初の行／列の0始まり番号。値は正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BalancedCutWithDiscount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=balanced_cut_with_discount({{1,2},{3,4}});
    assert(v && v->discount.has_value());
}
~~~
{% endraw %}

## 正当性

差額に一致する値は重い側にしか求められない。縦横とも2以上の長方形は任意の1セル削除で連結を保つ。幅1の帯では両端だけが削除可能。各値の候補盤内位置を走査方向の先頭・末尾で保持すれば区画内の存在を判定できる。

## 計算量・制約

$S=HW$、異なる値数 $D$ として時間 $O(S\log(D+1))$、領域 $O(D)$。
