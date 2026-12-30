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
title: "\u6B63\u5024\u306E\u6E1B\u7B97\u3068\u65B9\u5411\u53CD\u8EE2\u3067\u5168\u5024\
  0\u306B\u3059\u308B\u958B\u59CB\u4F4D\u7F6E\u3068\u65B9\u5411"
---

非負整数列の値0の位置から左右いずれかに進む。正の値の位置に到達するとその値を1減らして移動方向を反転する。列外へ出たときに全要素を0にできる開始条件を求める。 成功する開始位置と向きの全組。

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
