---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroBounceClearStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroBounceClearStarts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ZeroBounceClearStarts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroBounceClearStarts.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ZeroBounceStart {\n    std::size_t index;\n    int direction;\n};\n\
    // Start on 0. Move over 0, and on a positive cell decrement once and reverse\
    \ before moving.\ninline std::optional<std::vector<ZeroBounceStart>>\nzero_bounce_clear_starts(std::span<const\
    \ int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounce length\");\n    std::int64_t l = 0,\
    \ r = 0;\n    for (int x : p) {\n        if (x < 0)\n            return std::nullopt;\n\
    \        r += x;\n    }\n    std::vector<ZeroBounceStart> out;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i) {\n        r -= p[i];\n        if (!p[i]) {\n    \
    \        if (l == r || l == r + 1)\n                out.push_back({i, -1});\n\
    \            if (l == r || r == l + 1)\n                out.push_back({i, 1});\n\
    \        }\n        l += p[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroBounceClearStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroBounceClearStarts.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ZeroBounceStart {\n    std::size_t index;\n    int direction;\n};\n\
    // Start on 0. Move over 0, and on a positive cell decrement once and reverse\
    \ before moving.\ninline std::optional<std::vector<ZeroBounceStart>>\nzero_bounce_clear_starts(std::span<const\
    \ int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounce length\");\n    std::int64_t l = 0,\
    \ r = 0;\n    for (int x : p) {\n        if (x < 0)\n            return std::nullopt;\n\
    \        r += x;\n    }\n    std::vector<ZeroBounceStart> out;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i) {\n        r -= p[i];\n        if (!p[i]) {\n    \
    \        if (l == r || l == r + 1)\n                out.push_back({i, -1});\n\
    \            if (l == r || r == l + 1)\n                out.push_back({i, 1});\n\
    \        }\n        l += p[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ZeroBounceClearStarts.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroBounceClearStarts.hpp
layout: document
title: "\u5C71\u3092\u4E00\u500B\u6E1B\u3089\u3057\u3066\u53CD\u5C04\u3059\u308B\u6B69\
  \u884C\u3067\u5217\u3092\u7A7A\u306B\u3059\u308B"
---

非負列 P の値 0 の地点から左右どちらかへ歩く。正の値に当たれば 1 減らして向きを反転し、列外へ出るまでに全て 0 にする。 成功する開始位置と向きの全組。

## API

`eez::daily::zero_bounce_clear_starts(p)`

direction は −1 または +1。負値は std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroBounceClearStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,2};
    auto a=zero_bounce_clear_starts(p);
    assert(a && a->size()==1 && a->front().direction==1);
}
~~~

## 成立する理由

開始地点の左右にはそれぞれ残っている石の総量 L,R がある。一回反射するごとに選ばれた側が一個減り、次は反対側に当たる。正の山を越えるには先にその山を空にするため、同じ側の途中で石を飛ばして退出することはない。左右の総量が同じなら両向き、1 違うなら多い方へ向く場合だけ成功する。
