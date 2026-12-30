---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalanceSockSides.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalanceSockSides.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalanceSockSides.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalanceSockSides.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_sock_side_edits(std::span<const\
    \ std::uint32_t> left,std::span<const std::uint32_t> right){\n    if(left.size()>std::numeric_limits<std::uint32_t>::max()\
    \ || right.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error(\"\
    too many socks\");\n    if((left.size()^right.size())&1U) return std::nullopt;\n\
    \    std::map<std::uint32_t,std::int64_t> diff;\n    for(auto x:left) ++diff[x];\n\
    \    for(auto x:right) --diff[x];\n    const bool left_heavier=left.size()>=right.size();\n\
    \    std::uint64_t heavy=0,light=0,pairs=0;\n    for(auto [x,balance]:diff){\n\
    \        (void)x; auto d=left_heavier?balance:-balance;\n        if(d>0){heavy+=d;\
    \ pairs+=d/2;} else light-=d;\n    }\n    const auto moves=(heavy-light)/2;\n\
    \    return moves+(heavy+light)/2-std::min(moves,pairs);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalanceSockSides.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalanceSockSides.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_sock_side_edits(std::span<const\
    \ std::uint32_t> left,std::span<const std::uint32_t> right){\n    if(left.size()>std::numeric_limits<std::uint32_t>::max()\
    \ || right.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error(\"\
    too many socks\");\n    if((left.size()^right.size())&1U) return std::nullopt;\n\
    \    std::map<std::uint32_t,std::int64_t> diff;\n    for(auto x:left) ++diff[x];\n\
    \    for(auto x:right) --diff[x];\n    const bool left_heavier=left.size()>=right.size();\n\
    \    std::uint64_t heavy=0,light=0,pairs=0;\n    for(auto [x,balance]:diff){\n\
    \        (void)x; auto d=left_heavier?balance:-balance;\n        if(d>0){heavy+=d;\
    \ pairs+=d/2;} else light-=d;\n    }\n    const auto moves=(heavy-light)/2;\n\
    \    return moves+(heavy+light)/2-std::min(moves,pairs);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalanceSockSides.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalanceSockSides.hpp
layout: document
title: "\u4E8C\u3064\u306E\u591A\u91CD\u96C6\u5408\u3092\u8981\u7D20\u79FB\u52D5\u30FB\
  \u7F6E\u63DB\u3067\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
---

二つのラベルの多重集合に対し、一要素を他方へ移すか一要素のラベルを任意の値に変更する操作を行う。 二集合を一致させる最小操作回数を求める。

## API

`minimum_sock_side_edits(left,right)` は最小手数か、合計が奇数なら `nullopt`。元の色は32ビットの任意のラベル。各側の個数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/BalanceSockSides.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> l{1,1,2,2},r;
    assert(minimum_sock_side_edits(l,r)==2);
}
~~~

## 正当性と計算量

初めから合う同色ペアは取り除ける。残った多い側から少ない側へ $d$ 足移動する必要がある。多い側の同色二足の片方を移せば、ペアができ染色を一回省ける。この節約は $d$ と同色二足組数の小さい方まで可能。それ以外の不一致ペアには、一手の染色を一回ずつ行う。余分な往復は二手を要し、節約できる染色も高々二回なので改善しない。

合計個数 $N$、色数 $D$ として時間 $O(N\log(D+2))$、追加空間 $O(D)$。
