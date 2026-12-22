---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_and_sequence_optimization.cpp
    title: tests/daily_geometric_and_sequence_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSumRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSumRectangle.hpp
  bundledCode: "#line 2 \"daily/optimization/MaximumSumRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSumRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SumRectangle {\n    std::int64_t sum;\n   \
    \ std::size_t top, left, bottom, right; // half-open\n};\n\ninline std::optional<SumRectangle>\
    \ maximum_sum_rectangle(\n    const std::vector<std::vector<std::int64_t>>& a)\
    \ {\n    if (a.empty()) return std::nullopt;\n    const auto h=a.size(), w=a.front().size();\n\
    \    for (const auto& row:a)\n        if (row.size()!=w) throw std::invalid_argument(\"\
    ragged sum rectangle grid\");\n    if (!w) return std::nullopt;\n    const bool\
    \ flipped=h>w;\n    const auto short_axis=std::min(h,w), long_axis=std::max(h,w);\n\
    \    using I = std::int64_t;\n    const auto add=[](I x,I y) {\n        if ((y>0\
    \ && x>std::numeric_limits<I>::max()-y) ||\n            (y<0 && x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"rectangle sum\");\n        return x+y;\n\
    \    };\n    std::vector<I> line(long_axis);\n    std::optional<SumRectangle>\
    \ best;\n    const auto tie=[](const SumRectangle& b) { return std::tie(b.top,b.left,b.bottom,b.right);\
    \ };\n    for (std::size_t l=0;l<short_axis;++l) {\n        std::fill(line.begin(),line.end(),0);\n\
    \        for (std::size_t r=l;r<short_axis;++r) {\n            I sum=0;\n    \
    \        std::size_t from=0;\n            for (std::size_t i=0;i<long_axis;++i)\
    \ {\n                line[i]=add(line[i],flipped?a[i][r]:a[r][i]);\n         \
    \       if (sum<0) { from=i;sum=0; }\n                sum=add(sum,line[i]);\n\
    \                const auto c=flipped?SumRectangle{sum,from,l,i+1,r+1}\n     \
    \                               :SumRectangle{sum,l,from,r+1,i+1};\n         \
    \       if (!best || best->sum<sum || (best->sum==sum && tie(c)<tie(*best))) best=c;\n\
    \            }\n        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSumRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSumRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SumRectangle {\n    std::int64_t sum;\n   \
    \ std::size_t top, left, bottom, right; // half-open\n};\n\ninline std::optional<SumRectangle>\
    \ maximum_sum_rectangle(\n    const std::vector<std::vector<std::int64_t>>& a)\
    \ {\n    if (a.empty()) return std::nullopt;\n    const auto h=a.size(), w=a.front().size();\n\
    \    for (const auto& row:a)\n        if (row.size()!=w) throw std::invalid_argument(\"\
    ragged sum rectangle grid\");\n    if (!w) return std::nullopt;\n    const bool\
    \ flipped=h>w;\n    const auto short_axis=std::min(h,w), long_axis=std::max(h,w);\n\
    \    using I = std::int64_t;\n    const auto add=[](I x,I y) {\n        if ((y>0\
    \ && x>std::numeric_limits<I>::max()-y) ||\n            (y<0 && x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"rectangle sum\");\n        return x+y;\n\
    \    };\n    std::vector<I> line(long_axis);\n    std::optional<SumRectangle>\
    \ best;\n    const auto tie=[](const SumRectangle& b) { return std::tie(b.top,b.left,b.bottom,b.right);\
    \ };\n    for (std::size_t l=0;l<short_axis;++l) {\n        std::fill(line.begin(),line.end(),0);\n\
    \        for (std::size_t r=l;r<short_axis;++r) {\n            I sum=0;\n    \
    \        std::size_t from=0;\n            for (std::size_t i=0;i<long_axis;++i)\
    \ {\n                line[i]=add(line[i],flipped?a[i][r]:a[r][i]);\n         \
    \       if (sum<0) { from=i;sum=0; }\n                sum=add(sum,line[i]);\n\
    \                const auto c=flipped?SumRectangle{sum,from,l,i+1,r+1}\n     \
    \                               :SumRectangle{sum,l,from,r+1,i+1};\n         \
    \       if (!best || best->sum<sum || (best->sum==sum && tie(c)<tie(*best))) best=c;\n\
    \            }\n        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MaximumSumRectangle.hpp
  requiredBy:
  - tests/daily_geometric_and_sequence_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MaximumSumRectangle.hpp
layout: document
title: "\u6700\u5927\u548C\u306E\u975E\u7A7A\u9577\u65B9\u5F62"
---

## 問題

符号付き整数の行列に対して、含まれる要素の和が最大となる非空の連続長方形を求める。

## API

- `maximum_sum_rectangle(a)`：`sum` と、行の半開区間 `[top,bottom)`、列の半開区間 `[left,right)` を返す。行がない、またはすべての行の幅が0なら `std::nullopt`。負の数だけの行列でも、空でない最適解を返す。
- 最適解が複数ある場合は `(top,left,bottom,right)` が辞書順最小のものを返す。座標は 0-indexed。行の長さが揃わなければ、先頭行が空でも `std::invalid_argument`。

## 使用例

右列の2要素を選ぶと和は6。返る行・列の終端は区間に含まれない。

~~~cpp
#include "daily/optimization/MaximumSumRectangle.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = maximum_sum_rectangle({ {-5,4}, {-1,2}});
    assert(r && r->sum == 6);
    assert(r->top == 0 && r->bottom == 2 && r->left == 1 && r->right == 2);
}
~~~

## 制約（適用条件）

- 符号付き64ビットで部分長方形の和を計算する。走査で計算する候補の和が範囲を超えると `std::overflow_error`。最適値が表現できても、途中の和で例外になり得る。
- 高さを $H$、幅を $W$ とすると、時間 $O(\min(H,W)^2\max(H,W))$（$H,W>0$）、追加領域 $O(\max(H,W))$。幅0では時間 $O(H)$ で行幅を検査するだけで、追加領域は定数。
