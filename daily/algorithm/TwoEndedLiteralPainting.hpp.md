---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedLiteralPainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedLiteralPainting.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoEndedLiteralPainting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedLiteralPainting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoEndedPaintStroke\
    \ {std::size_t left,right; int color;};\n// One operation paints a complete prefix\
    \ or a complete suffix in one literal color.\ninline std::optional<std::vector<TwoEndedPaintStroke>>\
    \ two_ended_literal_painting(\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    const auto\
    \ n=p.size();\n    std::vector<std::size_t> prefix(n+1),suffix(n+1);\n    for\
    \ (std::size_t i=0;i<n;++i) prefix[i+1]=prefix[i]+(!i || q[i]!=q[i-1]);\n    for\
    \ (std::size_t i=n;i--;) suffix[i]=suffix[i+1]+(i+1==n || q[i]!=q[i+1]);\n   \
    \ std::size_t L=n,R=n,best=prefix[n];\n    for (std::size_t i=0;i<n;) {\n    \
    \    if (p[i]!=q[i]) { ++i; continue; }\n        const auto l=i;\n        do {++i;}\
    \ while(i<n && p[i]==q[i]);\n        if (prefix[l]+suffix[i]<best) {best=prefix[l]+suffix[i];L=l;R=i;}\n\
    \    }\n    std::vector<TwoEndedPaintStroke> out;\n    for (std::size_t i=L;i;)\
    \ {\n        const auto r=i; const int c=q[--i];\n        while(i && q[i-1]==c)\
    \ --i;\n        out.push_back({0,r,c});\n    }\n    for (std::size_t i=R;i<n;)\
    \ {\n        const auto l=i; const int c=q[i++];\n        while(i<n && q[i]==c)\
    \ ++i;\n        out.push_back({l,n,c});\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedLiteralPainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedLiteralPainting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoEndedPaintStroke\
    \ {std::size_t left,right; int color;};\n// One operation paints a complete prefix\
    \ or a complete suffix in one literal color.\ninline std::optional<std::vector<TwoEndedPaintStroke>>\
    \ two_ended_literal_painting(\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    const auto\
    \ n=p.size();\n    std::vector<std::size_t> prefix(n+1),suffix(n+1);\n    for\
    \ (std::size_t i=0;i<n;++i) prefix[i+1]=prefix[i]+(!i || q[i]!=q[i-1]);\n    for\
    \ (std::size_t i=n;i--;) suffix[i]=suffix[i+1]+(i+1==n || q[i]!=q[i+1]);\n   \
    \ std::size_t L=n,R=n,best=prefix[n];\n    for (std::size_t i=0;i<n;) {\n    \
    \    if (p[i]!=q[i]) { ++i; continue; }\n        const auto l=i;\n        do {++i;}\
    \ while(i<n && p[i]==q[i]);\n        if (prefix[l]+suffix[i]<best) {best=prefix[l]+suffix[i];L=l;R=i;}\n\
    \    }\n    std::vector<TwoEndedPaintStroke> out;\n    for (std::size_t i=L;i;)\
    \ {\n        const auto r=i; const int c=q[--i];\n        while(i && q[i-1]==c)\
    \ --i;\n        out.push_back({0,r,c});\n    }\n    for (std::size_t i=R;i<n;)\
    \ {\n        const auto l=i; const int c=q[i++];\n        while(i<n && q[i]==c)\
    \ ++i;\n        out.push_back({l,n,c});\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoEndedLiteralPainting.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoEndedLiteralPainting.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u307E\u305F\u306F\u63A5\u5C3E\u8F9E\u306E\u4E00\u62EC\u4EE3\
  \u5165\u306B\u3088\u308B\u5217\u5909\u63DB"
---

色列 $P,Q$ に対し、任意の色で接頭辞または接尾辞を上書きして一致させる最小手順を求める。

## API

`eez::daily::two_ended_literal_painting(p,q)`

同じ長さなら常に到達可能。最短手順を (left,right,color) の順序付き列で返す。長さ違いは `std::nullopt`。色は負でもよい。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedLiteralPainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{9,2,3,9}, q{1,2,3,4};
    assert(two_ended_literal_painting(p,q)->size()==2);
}
~~~

## 成立する理由

一度も触らない位置は連続し、そこでは $P_i=Q_i$。各手で最終的に残る位置も区間であり、一つの目標色の連続区間しか担えない。よって触らない部分の前後にある色の連の数の和が下界。外側を順に短く塗り直せばこの回数を達成できる。触らない部分は一致する極大区間まで広げてよく、全体を塗る場合も含めて最小を選ぶ。
