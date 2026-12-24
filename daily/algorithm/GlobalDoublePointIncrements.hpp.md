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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalDoublePointIncrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalDoublePointIncrements.hpp
  bundledCode: "#line 2 \"daily/algorithm/GlobalDoublePointIncrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalDoublePointIncrements.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DoubleIncrementSchedule {\n\
    \    std::int64_t moves;\n    // At stage s, add counts[s][i] units to each i,\
    \ then double every entry\n    // unless this was the final (last) stage.\n  \
    \  std::vector<std::vector<std::uint32_t>> counts;\n};\ninline std::optional<DoubleIncrementSchedule>\
    \ global_double_point_increments(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    unsigned mx=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(p[i]<0 || q[i]<p[i])return std::nullopt;\n\
    \        mx=std::max(mx,unsigned(q[i]));\n    }\n    std::int64_t best=std::numeric_limits<std::int64_t>::max();unsigned\
    \ depth=0;\n    // A useful double must leave some positive unit doubled; otherwise\
    \ skip it.\n    for(unsigned d=0;d<std::max(1u,unsigned(std::bit_width(mx)));++d){\n\
    \        std::int64_t c=d;const unsigned mask=(1u<<d)-1;\n        bool ok=true;\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            const unsigned x=unsigned(q[i])>>d;\n\
    \            if(x<unsigned(p[i])){ok=false;break;}\n            c+=x-unsigned(p[i]);c+=std::popcount(unsigned(q[i])&mask);\n\
    \        }\n        if(ok && c<best){best=c;depth=d;}\n    }\n    DoubleIncrementSchedule\
    \ out{best,std::vector<std::vector<std::uint32_t>>(depth+1,std::vector<std::uint32_t>(p.size()))};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        out.counts[0][i]=(unsigned(q[i])>>depth)-unsigned(p[i]);\n\
    \        for(unsigned s=1;s<=depth;++s)out.counts[s][i]=(unsigned(q[i])>>(depth-s))&1u;\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalDoublePointIncrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalDoublePointIncrements.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DoubleIncrementSchedule {\n\
    \    std::int64_t moves;\n    // At stage s, add counts[s][i] units to each i,\
    \ then double every entry\n    // unless this was the final (last) stage.\n  \
    \  std::vector<std::vector<std::uint32_t>> counts;\n};\ninline std::optional<DoubleIncrementSchedule>\
    \ global_double_point_increments(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    unsigned mx=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(p[i]<0 || q[i]<p[i])return std::nullopt;\n\
    \        mx=std::max(mx,unsigned(q[i]));\n    }\n    std::int64_t best=std::numeric_limits<std::int64_t>::max();unsigned\
    \ depth=0;\n    // A useful double must leave some positive unit doubled; otherwise\
    \ skip it.\n    for(unsigned d=0;d<std::max(1u,unsigned(std::bit_width(mx)));++d){\n\
    \        std::int64_t c=d;const unsigned mask=(1u<<d)-1;\n        bool ok=true;\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            const unsigned x=unsigned(q[i])>>d;\n\
    \            if(x<unsigned(p[i])){ok=false;break;}\n            c+=x-unsigned(p[i]);c+=std::popcount(unsigned(q[i])&mask);\n\
    \        }\n        if(ok && c<best){best=c;depth=d;}\n    }\n    DoubleIncrementSchedule\
    \ out{best,std::vector<std::vector<std::uint32_t>>(depth+1,std::vector<std::uint32_t>(p.size()))};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        out.counts[0][i]=(unsigned(q[i])>>depth)-unsigned(p[i]);\n\
    \        for(unsigned s=1;s<=depth;++s)out.counts[s][i]=(unsigned(q[i])>>(depth-s))&1u;\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GlobalDoublePointIncrements.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GlobalDoublePointIncrements.hpp
layout: document
title: "\u5168\u5217\u3092\u500D\u306B\u3059\u308B\u64CD\u4F5C\u3068\u4E00\u70B9\u52A0\
  \u7B97\u3092\u7D44\u307F\u5408\u308F\u305B\u308B"
---

非負の初期列から、一点への 1 加算と全要素同時の 2 倍化で指定した高さ列を作る。 最短手数と段階別の圧縮加算回数。

## API

`eez::daily::global_double_point_increments(p,q)`

長さ違い・負数・目標の方が小さい位置は `std::nullopt`。counts[s][i] 回だけ位置 i を増やし、次の段階があれば全列を一回倍化する。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** 最大目標値のビット長を $B\ge1$ として $O(NB)$ 時間、出力を含め $O(NB)$ 空間。空列では定数。

## 使用例

~~~cpp
#include "daily/algorithm/GlobalDoublePointIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0}, q{1,5};
    auto a=global_double_point_increments(p,q);
    assert(a && a->moves==5);
}
~~~

## 成立する理由

全列の倍化回数 $d$ を固定する。倍化前に置いた単位は最終的に $2^d$ になるので、位置 $i$ の初段の加算数は $\lfloor Q_i/2^d\rfloor-P_i$。負なら不能。残差の下位 $d$ ビットは、それぞれ対応する段階で 1 回足すのが最少（同一段の 2 回加算は前段の 1 回にまとめられる）。何も正になっていない段の倍化は無用なので最終値のビット長まで調べれば十分。

**関連問題：** [LeetCode 1558](https://leetcode.com/problems/minimum-numbers-of-function-calls-to-make-target-array/)（初期列が全 0）
