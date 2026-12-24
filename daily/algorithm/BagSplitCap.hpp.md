---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_01.cpp
    title: tests/sequence_operations_multiset_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BagSplitCap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSplitCap.hpp
  bundledCode: "#line 2 \"daily/algorithm/BagSplitCap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BagSplitCap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_split_peak_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_split_peak_detail\n\ninline std::uint32_t minimum_split_peak(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    using namespace minimum_split_peak_detail;\n\
    \    check(a.size()); if(a.empty()) return 0;\n    U hi=*std::max_element(a.begin(),a.end()),lo=0;\n\
    \    while(lo+1<hi) {\n        U mid=(hi+lo)/2, need=0;\n        for(U x:a) if(x)\
    \ { need+=(x-1)/mid; if(need>budget) break; }\n        if(need<=budget) hi=mid;\
    \ else lo=mid;\n    }\n    return static_cast<std::uint32_t>(hi);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSplitCap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BagSplitCap.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_split_peak_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_split_peak_detail\n\ninline std::uint32_t minimum_split_peak(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    using namespace minimum_split_peak_detail;\n\
    \    check(a.size()); if(a.empty()) return 0;\n    U hi=*std::max_element(a.begin(),a.end()),lo=0;\n\
    \    while(lo+1<hi) {\n        U mid=(hi+lo)/2, need=0;\n        for(U x:a) if(x)\
    \ { need+=(x-1)/mid; if(need>budget) break; }\n        if(need<=budget) hi=mid;\
    \ else lo=mid;\n    }\n    return static_cast<std::uint32_t>(hi);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BagSplitCap.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BagSplitCap.hpp
layout: document
title: "\u5206\u5272\u56DE\u6570\u3092\u5236\u9650\u3057\u3066\u6700\u5927\u306E\u5C71\
  \u3092\u5C0F\u3055\u304F\u3059\u308B"
---

非負整数の各山は、1 手で任意の正整数 2 山に分けられる。操作回数に上限 $B$ がある。 達成可能な最大山サイズの最小値を求める。

## API

名前空間は `eez::daily`。`minimum_split_peak(piles,budget)`。0 の山は無視する。正の山が一つもなければ 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BagSplitCap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_split_peak(A{9,1},2)==3);
}
~~~

## 正当性と計算量

上限 $h$ を固定するとサイズ $x>0$ には少なくとも $\lceil x/h\rceil$ 個の分割先が必要。$h$ 個ずつまとめてこの個数は達成でき、二分割の手数は分割先数から 1 を引いた値。他の山とは相互作用しないため総和を予算と比較し、単調性で二分探索する。

山数 $N$、最大値 $M$ として時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
