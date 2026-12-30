---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCounterTransferPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCounterTransferPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeCounterTransferPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCounterTransferPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::vector<std::uint8_t>> three_counter_transfers(std::array<std::uint32_t,3>\
    \ initial,std::span<const std::pair<std::uint8_t,std::uint8_t>> pairs){\n    if(pairs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"step count\");\n    for(auto [a,b]:pairs)if(a>=3||b>=3||a==b)throw\
    \ std::invalid_argument(\"distinct pair in 0..2\");\n    std::array<std::uint64_t,3>\
    \ c{initial[0],initial[1],initial[2]};std::vector<std::uint8_t> answer;answer.reserve(pairs.size());\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];if(!c[a]&&!c[b])return\
    \ std::nullopt;\n        if(c[a]>c[b] || (c[a]==c[b]&&i+1<pairs.size()&&pairs[i+1].first!=a&&pairs[i+1].second!=a))std::swap(a,b);\n\
    \        ++c[a];--c[b];answer.push_back(a);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCounterTransferPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCounterTransferPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::vector<std::uint8_t>> three_counter_transfers(std::array<std::uint32_t,3>\
    \ initial,std::span<const std::pair<std::uint8_t,std::uint8_t>> pairs){\n    if(pairs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"step count\");\n    for(auto [a,b]:pairs)if(a>=3||b>=3||a==b)throw\
    \ std::invalid_argument(\"distinct pair in 0..2\");\n    std::array<std::uint64_t,3>\
    \ c{initial[0],initial[1],initial[2]};std::vector<std::uint8_t> answer;answer.reserve(pairs.size());\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];if(!c[a]&&!c[b])return\
    \ std::nullopt;\n        if(c[a]>c[b] || (c[a]==c[b]&&i+1<pairs.size()&&pairs[i+1].first!=a&&pairs[i+1].second!=a))std::swap(a,b);\n\
    \        ++c[a];--c[b];answer.push_back(a);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCounterTransferPlan.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCounterTransferPlan.hpp
layout: document
title: "\u4E09\u5909\u6570\u3067\u6307\u5B9A\u3057\u305F\u4E8C\u5909\u6570\u9593\u3092\
  \u5358\u4F4D\u79FB\u9001\u3059\u308B\u975E\u8CA0\u6027\u5224\u5B9A"
---

非負の在庫 $A,B,C$ がある。各手で二つの異なる種類が指定され、どちらかからもう一方へちょうど1個を移す。 どの途中在庫も負にならずに全手を行えるか判定し、各手の受取側を返す。

## API

`three_counter_transfers(initial,pairs)`。各指定は0..2の異なる2種類。空の手順も可。失敗は `nullopt`。初期在庫・手数は32ビット内、内部は64ビット。

~~~cpp
#include "daily/algorithm/ThreeCounterTransferPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint8_t,std::uint8_t>> p{ {0,1},{1,2} }; auto v=three_counter_transfers({1,1,0},p); assert(v && (*v)[0]==1 && (*v)[1]==2);
}
~~~

## 正当性と計算量

片方が0なら方向は強制。総量が1以下では選択の余地がない。総量が2で両方が正なら (1,1,0) で、今回増やす種類だけが残るため、可能なら次の指定にも現れる方を残す。総量が3以上では二種類以上が正の状態から、少ない方を増やすことで二種類以上が正のままになる（両者が1なら第三の種類が正）。一種類だけが正の初期状態でも、初手が可能なら同じ状態に入れる。

時間 $O(Q)$、出力を除く空間 $O(1)$。
