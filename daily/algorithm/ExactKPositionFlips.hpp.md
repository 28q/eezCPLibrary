---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactKPositionFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactKPositionFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactKPositionFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactKPositionFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// One move complements exactly k distinct positions; no free permutation.\n\
    inline std::optional<std::int64_t> exact_k_position_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::size_t k) {\n    if(p.size()!=q.size() ||\
    \ k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t d=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return\
    \ std::nullopt;\n        d+=p[i]!=q[i];\n    }\n    if(!d)return 0;\n    const\
    \ auto n=std::int64_t(p.size()),w=std::int64_t(k);\n    if(!w)return std::nullopt;\n\
    \    if(w==n)return d==n?std::optional<std::int64_t>{1}:std::nullopt;\n    std::optional<std::int64_t>\
    \ best;\n    for(int odd:{0,1}){\n        if(((odd*w-d)%2)!=0)continue;\n    \
    \    const auto h=odd?n-d:d;\n        auto m=std::max((d+w-1)/w,(h+n-w-1)/(n-w));\n\
    \        if(m%2!=odd)++m;\n        if(!best || m<*best)best=m;\n    }\n    return\
    \ best;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactKPositionFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactKPositionFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// One move complements exactly k distinct positions; no free permutation.\n\
    inline std::optional<std::int64_t> exact_k_position_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::size_t k) {\n    if(p.size()!=q.size() ||\
    \ k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t d=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return\
    \ std::nullopt;\n        d+=p[i]!=q[i];\n    }\n    if(!d)return 0;\n    const\
    \ auto n=std::int64_t(p.size()),w=std::int64_t(k);\n    if(!w)return std::nullopt;\n\
    \    if(w==n)return d==n?std::optional<std::int64_t>{1}:std::nullopt;\n    std::optional<std::int64_t>\
    \ best;\n    for(int odd:{0,1}){\n        if(((odd*w-d)%2)!=0)continue;\n    \
    \    const auto h=odd?n-d:d;\n        auto m=std::max((d+w-1)/w,(h+n-w-1)/(n-w));\n\
    \        if(m%2!=odd)++m;\n        if(!best || m<*best)best=m;\n    }\n    return\
    \ best;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactKPositionFlips.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactKPositionFlips.hpp
layout: document
title: "\u7570\u306A\u308B\u3061\u3087\u3046\u3069 K \u6DFB\u5B57\u306E\u540C\u6642\
  \u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
---

各操作で異なるちょうど K 個の添字を選び、そのビットを反転して目標二値列に一致させる。 最小操作回数。固定長の連続区間ではない。

## API

`eez::daily::exact_k_position_flip_distance(p,q,k)`

選ぶ位置は隣接しなくてよい。範囲外の K・非二値・長さ違い・到達不能は `std::nullopt`。K=0 は一致する場合だけ可能。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ExactKPositionFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(5), q{1,0,0,0,0};
    assert(exact_k_position_flip_distance(p,q,3)==3);
    assert(!exact_k_position_flip_distance(p,q,2));
}
~~~

## 成立する理由

不一致数を $D$、手数を $m$ とする。各位置の反転数は $0$ 以上 $m$ 以下、不一致なら奇数、一致なら偶数。よって総数 $mK$ は $D$ と同じ偶奇で、最小 $D$、最大 $mN-H$ の間にある必要がある。ここで $H=D$（$m$ 偶数）、$H=N-D$（$m$ 奇数）。これで十分：各位置の反転数を 2 ずつ増やせばこの範囲の同じ偶奇の総数を全て作れる。各位置の反転を円形に並べた $m$ 個の手番へ順に割り振ると、各手番はちょうど $K$ 個、同じ位置は同じ手番に重ならない。二つの偶奇について下界から最小候補を直接計算する。
