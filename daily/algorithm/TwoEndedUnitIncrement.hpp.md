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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedUnitIncrement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedUnitIncrement.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoEndedUnitIncrement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedUnitIncrement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoEndedIncrementBatch { std::size_t left,right;\
    \ std::int64_t times; };\nstruct TwoEndedIncrementAnswer { std::int64_t moves;\
    \ std::vector<TwoEndedIncrementBatch> batches; };\n// Every move increments one\
    \ nonempty prefix or suffix by 1.\ninline std::optional<TwoEndedIncrementAnswer>\
    \ two_ended_unit_increment(\n        std::span<const int> p, std::span<const int>\
    \ q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    const auto n=p.size();\n\
    \    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    TwoEndedIncrementAnswer a{0,{}};\n    if (!n) return\
    \ a;\n    auto prev=std::int64_t(q[0])-p[0],available=prev;\n    if (prev<0) return\
    \ std::nullopt;\n    for (std::size_t i=1;i<n;++i) {\n        const auto cur=std::int64_t(q[i])-p[i],\
    \ delta=cur-prev;\n        if (delta<0) {\n            if (-delta>available) return\
    \ std::nullopt;\n            available+=delta; a.batches.push_back({0,i,-delta});\
    \ a.moves-=delta;\n        } else if (delta>0) {\n            a.batches.push_back({i,n,delta});\
    \ a.moves+=delta;\n        }\n        prev=cur;\n    }\n    if (available) {a.batches.push_back({0,n,available});a.moves+=available;}\n\
    \    return a;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedUnitIncrement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedUnitIncrement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoEndedIncrementBatch { std::size_t left,right;\
    \ std::int64_t times; };\nstruct TwoEndedIncrementAnswer { std::int64_t moves;\
    \ std::vector<TwoEndedIncrementBatch> batches; };\n// Every move increments one\
    \ nonempty prefix or suffix by 1.\ninline std::optional<TwoEndedIncrementAnswer>\
    \ two_ended_unit_increment(\n        std::span<const int> p, std::span<const int>\
    \ q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    const auto n=p.size();\n\
    \    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    TwoEndedIncrementAnswer a{0,{}};\n    if (!n) return\
    \ a;\n    auto prev=std::int64_t(q[0])-p[0],available=prev;\n    if (prev<0) return\
    \ std::nullopt;\n    for (std::size_t i=1;i<n;++i) {\n        const auto cur=std::int64_t(q[i])-p[i],\
    \ delta=cur-prev;\n        if (delta<0) {\n            if (-delta>available) return\
    \ std::nullopt;\n            available+=delta; a.batches.push_back({0,i,-delta});\
    \ a.moves-=delta;\n        } else if (delta>0) {\n            a.batches.push_back({i,n,delta});\
    \ a.moves+=delta;\n        }\n        prev=cur;\n    }\n    if (available) {a.batches.push_back({0,n,available});a.moves+=available;}\n\
    \    return a;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoEndedUnitIncrement.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoEndedUnitIncrement.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u307E\u305F\u306F\u63A5\u5C3E\u8F9E\u306B 1 \u52A0\u7B97\
  \u3059\u308B"
---

整数列 $P,Q$ に対し、一手ごとに非空な接頭辞または接尾辞を選んで 1 加算し、目標列へ至る最小回数を求める。

## API

`eez::daily::two_ended_unit_increment(p,q)`

到達不能・長さ違いは `std::nullopt`。batches の各項は (left,right,times)。常に left=0 または right=N。全区間を一操作と数える。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedUnitIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,1,3};
    assert(two_ended_unit_increment(p,q)->moves==4);
    assert(!two_ended_unit_increment(p,std::vector<int>{0,1,0}));
}
~~~

## 成立する理由

必要量 $d_i=Q_i-P_i$ の隣接差が正ならその境界からの suffix 開始が、負ならその境界での prefix 終了が少なくとも絶対値だけ必要。prefix 終了の合計が $d_0$ を超えれば不可能。そうでなければ各必須境界分を使い、残りを全区間で足す。内部の境界で余分に prefix 終了・suffix 開始を対にすると全区間一手の仕事が二手になり、改善はない。
