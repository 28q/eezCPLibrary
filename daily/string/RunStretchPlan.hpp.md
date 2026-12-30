---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_01.cpp
    title: tests/fixed_string_operations_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RunStretchPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunStretchPlan.hpp
  bundledCode: "#line 2 \"daily/string/RunStretchPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunStretchPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RunStretch { std::size_t\
    \ original_index, copies; };\n// Duplicate a byte of a run only when its current\
    \ length is at least threshold.\n// Indices refer to P, not to the expanding word.\
    \ A threshold of zero is valid.\ninline std::optional<std::vector<RunStretch>>\
    \ run_stretch_plan(\n        std::string_view p, std::string_view q, std::size_t\
    \ threshold = 2) {\n    std::vector<RunStretch> out;\n    std::size_t i = 0, j\
    \ = 0;\n    while (i < p.size() && j < q.size()) {\n        if (p[i] != q[j])\
    \ return std::nullopt;\n        auto a = i, b = j;\n        while (i < p.size()\
    \ && p[i] == p[a]) ++i;\n        while (j < q.size() && q[j] == q[b]) ++j;\n \
    \       const auto n = i-a, m = j-b;\n        if (m < n || (m > n && n < threshold))\
    \ return std::nullopt;\n        if (m > n) out.push_back({a, m-n});\n    }\n \
    \   if (i != p.size() || j != q.size()) return std::nullopt;\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunStretchPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RunStretchPlan.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <optional>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RunStretch { std::size_t\
    \ original_index, copies; };\n// Duplicate a byte of a run only when its current\
    \ length is at least threshold.\n// Indices refer to P, not to the expanding word.\
    \ A threshold of zero is valid.\ninline std::optional<std::vector<RunStretch>>\
    \ run_stretch_plan(\n        std::string_view p, std::string_view q, std::size_t\
    \ threshold = 2) {\n    std::vector<RunStretch> out;\n    std::size_t i = 0, j\
    \ = 0;\n    while (i < p.size() && j < q.size()) {\n        if (p[i] != q[j])\
    \ return std::nullopt;\n        auto a = i, b = j;\n        while (i < p.size()\
    \ && p[i] == p[a]) ++i;\n        while (j < q.size() && q[j] == q[b]) ++j;\n \
    \       const auto n = i-a, m = j-b;\n        if (m < n || (m > n && n < threshold))\
    \ return std::nullopt;\n        if (m > n) out.push_back({a, m-n});\n    }\n \
    \   if (i != p.size() || j != q.size()) return std::nullopt;\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/RunStretchPlan.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RunStretchPlan.hpp
layout: document
title: "\u6700\u5C0F\u540C\u5B57\u9023\u7D9A\u9577\u5236\u7D04\u4ED8\u304D\u6587\u5B57\
  \u8907\u88FD\u306B\u3088\u308B\u5217\u5909\u63DB"
---

## 問題

同じ文字が連続する部分の長さが $T$ 以上なら、その中の 1 文字を隣にもう 1 個複製できる。文字列 $P$ を $Q$ に変えられるかを判定する。

## API

`run_stretch_plan(P,Q,T=2)`（名前空間 `eez::daily`）。`RunStretch{original_index,copies}` の列。同じラン内のどの文字を複製してもよく、添字は操作前の $P$ 上の位置。$T=0,1$ も許す。

## 判定と計算量

操作はランの文字・順序を変えない。対応する元の長さ $a$ と目標 $b$ について、$a=b$ または $T\le a<b$ が各ランで必要十分。一回で長さは 1 しか増えないので、複製数の合計はそのまま最少手数になる。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、出力を除く補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/RunStretchPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::run_stretch_plan("abb","abbbb");
    assert(w && w->size()==1 && w->at(0).copies==2);
}
~~~
