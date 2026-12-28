---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictWinningAssignments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictWinningAssignments.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictWinningAssignments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictWinningAssignments.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint32_t strict_winning_assignments(std::span<const\
    \ std::int32_t> own,std::span<const std::int32_t> opponent,std::uint32_t mod=1000000007){\n\
    \    if(!mod)throw std::invalid_argument(\"positive modulus\");\n    if(own.size()!=opponent.size())return\
    \ 0;\n    if(own.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    deck size\");\n    std::vector<std::int32_t> a(own.begin(),own.end()),b(opponent.begin(),opponent.end());std::sort(a.rbegin(),a.rend());std::sort(b.rbegin(),b.rend());\n\
    \    std::uint64_t ways=1%mod;std::size_t strong=0;for(std::size_t used=0;used<b.size();++used){\n\
    \        while(strong<a.size() && a[strong]>b[used])++strong;\n        if(strong<=used)return\
    \ 0;\n        ways=ways*(strong-used)%mod;\n    }\n    return std::uint32_t(ways);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictWinningAssignments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictWinningAssignments.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint32_t strict_winning_assignments(std::span<const\
    \ std::int32_t> own,std::span<const std::int32_t> opponent,std::uint32_t mod=1000000007){\n\
    \    if(!mod)throw std::invalid_argument(\"positive modulus\");\n    if(own.size()!=opponent.size())return\
    \ 0;\n    if(own.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    deck size\");\n    std::vector<std::int32_t> a(own.begin(),own.end()),b(opponent.begin(),opponent.end());std::sort(a.rbegin(),a.rend());std::sort(b.rbegin(),b.rend());\n\
    \    std::uint64_t ways=1%mod;std::size_t strong=0;for(std::size_t used=0;used<b.size();++used){\n\
    \        while(strong<a.size() && a[strong]>b[used])++strong;\n        if(strong<=used)return\
    \ 0;\n        ways=ways*(strong-used)%mod;\n    }\n    return std::uint32_t(ways);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictWinningAssignments.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictWinningAssignments.hpp
layout: document
title: "\u5168\u30E9\u30A6\u30F3\u30C9\u3067\u76F8\u624B\u3088\u308A\u5F37\u3044\u672D\
  \u3092\u51FA\u3059\u5168\u5272\u5F53\u3092\u6570\u3048\u308B"
---

二つの同じ長さの袋がある。自分の各札を一度ずつ使い、相手の各札にそれより厳密に強い自分の札を一枚割り当てる。 全ラウンドに勝つ添字全単射の個数を指定法で求める。

カタログでは同じ契約を二度数えず、[全位置で相手を上回る割当数](ConstrainedArrangementGoals.hpp.html#count-reorders-winning-at-every-position) に統合している。このページと既存APIは今まで通り利用できる。

## API

`strict_winning_assignments(own,opponent,mod=1000000007)`。同値札でも元添字は区別。異なる長さは 0、空対空は 1 の剰余。法は正32ビット、札数は32ビット以内。

~~~cpp
#include "daily/algorithm/StrictWinningAssignments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,4,5},b{1,2,4}; assert(strict_winning_assignments(a,b)==2);
}
~~~

## 正当性と計算量

強い相手から順に処理する。より強い相手に勝った使用済みの札は、今の相手にも必ず勝てる。したがって各段階の選択肢数は「今の相手を超す全札数」から既に使った枚数を引いたもの。具体的にどの札を使ったかに依存せず、これらの個数を掛ければよい。

時間 $O(N\log N)$、空間 $O(N)$。
