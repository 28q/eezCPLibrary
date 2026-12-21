---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_polynomial.cpp
    title: tests/daily_sparse_and_polynomial.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuotientIntervals.hpp
  bundledCode: "#line 2 \"daily/math/QuotientIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct QuotientInterval {\n    std::uint64_t first,\
    \ last, quotient; // Closed interval.\n};\n\ntemplate<class Visit>\nvoid for_each_quotient_interval(std::uint64_t\
    \ n, std::uint64_t first,\n                                 std::uint64_t last,\
    \ Visit visit, bool reverse=false) {\n    using U=std::uint64_t;\n    if (!first)\
    \ throw std::invalid_argument(\"quotient intervals need positive denominators\"\
    );\n    if (first>last) return;\n    if (reverse) {\n        for (U r=last;;)\
    \ {\n            const U q=n/r;\n            const U start = q == std::numeric_limits<U>::max()\
    \ ? 1 : n/(q+1)+1;\n            const U l=std::max(first,start);\n           \
    \ visit(QuotientInterval{l,r,q});\n            if (l==first) break;\n        \
    \    r=l-1;\n        }\n    } else {\n        for (U l=first;;) {\n          \
    \  const U q=n/l;\n            const U r=q ? std::min(last,n/q) : last;\n    \
    \        visit(QuotientInterval{l,r,q});\n            if (r==last) break;\n  \
    \          l=r+1;\n        }\n    }\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuotientIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct QuotientInterval {\n    std::uint64_t first,\
    \ last, quotient; // Closed interval.\n};\n\ntemplate<class Visit>\nvoid for_each_quotient_interval(std::uint64_t\
    \ n, std::uint64_t first,\n                                 std::uint64_t last,\
    \ Visit visit, bool reverse=false) {\n    using U=std::uint64_t;\n    if (!first)\
    \ throw std::invalid_argument(\"quotient intervals need positive denominators\"\
    );\n    if (first>last) return;\n    if (reverse) {\n        for (U r=last;;)\
    \ {\n            const U q=n/r;\n            const U start = q == std::numeric_limits<U>::max()\
    \ ? 1 : n/(q+1)+1;\n            const U l=std::max(first,start);\n           \
    \ visit(QuotientInterval{l,r,q});\n            if (l==first) break;\n        \
    \    r=l-1;\n        }\n    } else {\n        for (U l=first;;) {\n          \
    \  const U q=n/l;\n            const U r=q ? std::min(last,n/q) : last;\n    \
    \        visit(QuotientInterval{l,r,q});\n            if (r==last) break;\n  \
    \          l=r+1;\n        }\n    }\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/QuotientIntervals.hpp
  requiredBy:
  - tests/daily_sparse_and_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
documentation_of: daily/math/QuotientIntervals.hpp
layout: document
title: "\u6574\u6570\u9664\u7B97\u306E\u5546\u304C\u4E00\u5B9A\u306A\u533A\u9593"
---

非負整数 $N$ と正整数の区間 $[L,R]$ に対して、$\lfloor N/d\rfloor$ が一定となる $d$ の最大区間を列挙する。

## API

- `for_each_quotient_interval(n,l,r,visit,reverse=false)`：`visit` に `QuotientInterval{first,last,quotient}` を1区間ずつ渡し、結果配列は作らない。両端を含み、区間を与えた $[L,R]$ で切り詰める。コールバックの戻り値は使わない。
- 通常は小さい分母から、`reverse=true` は大きい分母から列挙する。後者は商の昇順。
- $L=0$ は `std::invalid_argument`。$L>R$ かつ $L>0$ では何も呼ばない。商が0の区間も含む。`n,l,r` は `std::uint64_t`。

## 計算量

出力区間数 $K$ に対し、列挙の処理は $O(K)$ 時間（各コールバックの費用は別）、$O(1)$ 追加領域。非空区間で $N\ge1$ なら $K=O(\sqrt N)$、$N=0$ なら商0の1区間。

~~~cpp
#include "daily/math/QuotientIntervals.hpp"
#include <cassert>
int main() {
    unsigned k=0;
    eez::daily::for_each_quotient_interval(7,1,12,[&](auto block) {
        if (block.quotient==0) assert(block.first==8 && block.last==12);
        ++k;
    });
    assert(k==5);
}
~~~
