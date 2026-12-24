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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeBalancedPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeBalancedPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonochromeBalancedPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeBalancedPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace balanced_monochrome_packs_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace balanced_monochrome_packs_detail\n\ninline std::uint64_t balanced_monochrome_packs(std::span<const\
    \ std::uint32_t> c) {\n    using namespace balanced_monochrome_packs_detail;\n\
    \    check(c.size()); U k=0;\n    for(U x:c) if (x && (!k || x<k)) k=x;\n    while(k)\
    \ {\n        U next=k,groups=0;\n        for(U x:c) if(x) {\n            U b=(x+k)/(k+1);\
    \ groups+=b;\n            next=std::min(next,x/b);\n        }\n        if(next==k)\
    \ return groups;\n        k=next;\n    }\n    return 0;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeBalancedPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeBalancedPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace balanced_monochrome_packs_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace balanced_monochrome_packs_detail\n\ninline std::uint64_t balanced_monochrome_packs(std::span<const\
    \ std::uint32_t> c) {\n    using namespace balanced_monochrome_packs_detail;\n\
    \    check(c.size()); U k=0;\n    for(U x:c) if (x && (!k || x<k)) k=x;\n    while(k)\
    \ {\n        U next=k,groups=0;\n        for(U x:c) if(x) {\n            U b=(x+k)/(k+1);\
    \ groups+=b;\n            next=std::min(next,x/b);\n        }\n        if(next==k)\
    \ return groups;\n        k=next;\n    }\n    return 0;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeBalancedPacking.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeBalancedPacking.hpp
layout: document
title: "\u540C\u8272\u3060\u3051\u3067\u3001\u5168\u888B\u306E\u500B\u6570\u5DEE\u3092\
  \ 1 \u4EE5\u4E0B\u306B\u3059\u308B"
---

色別個数を、各袋が一色のみで全袋の大きさの差が 1 以下となるように袋詰めする。 空袋を使わない最小袋数を求める。

## API

名前空間は `eez::daily`。`balanced_monochrome_packs(counts)` は最小袋数。入力が空またはすべて 0 なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MonochromeBalancedPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(balanced_monochrome_packs(A{3,5})==3);
}
~~~

## 正当性と計算量

袋サイズを $k,k+1$ に限ると、色ごとの必要最小袋数は $b=\lceil f/(k+1)\rceil$。$bk\le f$ なら各袋へ 1 個ずつ余りを足せて達成可能。下限 $k$ が大きいほど必要袋数は増えないので、最小正頻度から下げて最初に可能な値を使う。失敗した色については $k$ を下げても必要袋数は $b$ 以上なので、次の上限を $\lfloor f/b\rfloor$ まで下げられる。

色数 $D$、最小正頻度 $m$ として最悪時間 $O(Dm)$（全て 0 なら $O(D)$）、追加空間 $O(1)$。
