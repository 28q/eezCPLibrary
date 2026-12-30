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
title: "\u5168\u6DFB\u5B57\u3067 A[p_i] > B_i \u3092\u6E80\u305F\u3059\u5168\u5358\
  \u5C04\u306E\u500B\u6570"
---

同長の整数列 $A,B$ に対し、すべての添字 $i$ で $A_{p_i}>B_i$ を満たす添字の順列 $p$ の個数を指定法で求める。同値の要素も元の添字で区別する。

関連する一般版: [全添字で厳密不等式を満たす割当の個数](ConstrainedArrangementGoals.hpp.html#count-reorders-winning-at-every-position)。

## API

`strict_winning_assignments(own,opponent,mod=1000000007)`。同値の要素も元の添字で区別。異なる長さは 0、空対空は 1 の剰余。法は正32ビット、列長は32ビット以内。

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

$B$ を降順に処理する。先に割り当てた $A$ の要素は、現在の $B$ の要素よりも必ず大きい。従って選択肢数は $A$ の要素のうち現在の $B$ の要素より大きい個数から使用済み個数を引いた値。各段階の選択肢数の積を求める。

時間 $O(N\log N)$、空間 $O(N)$。
